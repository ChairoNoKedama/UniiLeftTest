/* SPDX-License-Identifier: MIT */
#define DT_DRV_COMPAT unii_behavior_ano_tab

#include <zephyr/drivers/adc.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/init.h>
#include <zephyr/input/input.h>
#include <zephyr/logging/log.h>
#include <zephyr/kernel.h>
#include <drivers/behavior.h>
#include <dt-bindings/zmk/keys.h>
#include <zmk/endpoints.h>
#include <zmk/events/keycode_state_changed.h>
#include <zmk/events/usb_conn_state_changed.h>
#include <zmk/keymap.h>
#include <zmk/usb.h>
#include <zmk/usb_hid.h>
#include <stdlib.h>

LOG_MODULE_REGISTER(unii_standalone, LOG_LEVEL_INF);

enum ano_command { ANO_SWITCH_ONCE, ANO_SWITCH_REPEAT, ANO_SCROLL_DOWN, ANO_SCROLL_UP };

enum {
    SAMPLE_MS = 20, CAL_SAMPLES = 32,
    ADC_CENTER = 2048, ADC_MAX = 4095, ADC_RAIL_MARGIN = 64, ADC_CAL_SPAN = 128,
    PRESS = 420, RELEASE = 250, DEEP = 900,
    REPEAT_DELAY = 320, REPEAT_INTERVAL = 85,
    ALT_DELAY = 400, ALT_INTERVAL = 250,
    SWAP_XY = 0, INVERT_X = 0, INVERT_Y = 1,
};

#define AJS DT_NODELABEL(ajs)
static const struct adc_dt_spec channels[] = {
    ADC_DT_SPEC_GET_BY_IDX(AJS, 0), ADC_DT_SPEC_GET_BY_IDX(AJS, 1),
};
static const struct gpio_dt_spec power = GPIO_DT_SPEC_GET(AJS, power_gpios);
static const uint32_t arrows[2][2] = {{LEFT, RIGHT}, {UP, DOWN}};

struct axis {
    int8_t direction;
    bool deep;
    int64_t due;
};

static struct axis axes[2];
static int center[2];
static int64_t next_sample_log;
static int sums[2], lows[2], highs[2], filtered[2], samples;
static bool powered, calibrated, filter_valid, armed, scroll_mode;
static bool navigation_sent;
static int selected_axis = -1;
static int64_t scroll_due;
static bool alt_active, keyboard_resync;
static int64_t alt_due;
static K_MUTEX_DEFINE(alt_lock);
static struct k_work_delayable sample_work;
static struct k_work_delayable alt_work;

static bool usb_ready(void) {
    return zmk_usb_is_hid_ready() && zmk_usb_get_status() != USB_DC_SUSPEND;
}

static void key(uint32_t code, bool down) {
    raise_zmk_keycode_state_changed_from_encoded(code, down, k_uptime_get());
}

static void tap(uint32_t code) {
    key(code, true);
    key(code, false);
}

static void scroll(int amount) {
    int err = input_report_rel(DEVICE_DT_GET(DT_NODELABEL(ano_action)),
                               INPUT_REL_WHEEL, amount, true, K_NO_WAIT);
    if (err) {
        LOG_WRN("Wheel input queue: %d", err);
    }
}

static void reset_calibration_window(void) {
    samples = 0;
    sums[0] = sums[1] = 0;
}

static void reset_stick(void) {
    for (size_t i = 0; i < ARRAY_SIZE(axes); i++) {
        axes[i] = (struct axis){0};
    }
    selected_axis = -1;
    filter_valid = false;
    armed = false;
    navigation_sent = false;
    scroll_due = 0;
    if (!calibrated) {
        reset_calibration_window();
    }
}

static void calibrate(const int16_t values[2]) {
    for (size_t i = 0; i < ARRAY_SIZE(center); i++) {
        lows[i] = samples ? MIN(lows[i], values[i]) : values[i];
        highs[i] = samples ? MAX(highs[i], values[i]) : values[i];
        sums[i] += values[i];
    }
    if (++samples != CAL_SAMPLES) {
        return;
    }
    for (size_t i = 0; i < ARRAY_SIZE(center); i++) {
        if (abs(sums[i] / CAL_SAMPLES - ADC_CENTER) > 350 || highs[i] - lows[i] > ADC_CAL_SPAN || lows[i] < ADC_RAIL_MARGIN ||
            highs[i] > ADC_MAX - ADC_RAIL_MARGIN) {
            LOG_INF("AJS retry: X=%d..%d Y=%d..%d", lows[0], highs[0], lows[1], highs[1]);
            reset_calibration_window();
            return;
        }
    }
    for (size_t i = 0; i < ARRAY_SIZE(center); i++) {
        center[i] = sums[i] / CAL_SAMPLES;
    }
    calibrated = true;
    LOG_INF("AJS center X=%d Y=%d", center[0], center[1]);
}

static int direction(int delta, int previous) {
    if (delta >= PRESS) {
        return 1;
    }
    if (delta <= -PRESS) {
        return -1;
    }
    return previous * delta > RELEASE ? previous : 0;
}

static void arrow_sample(int index, int delta, int64_t now) {
    struct axis *axis = &axes[index];
    const int next = direction(delta, axis->direction);
    const bool deep = next != 0 && abs(delta) >= (axis->deep ? DEEP - 170 : DEEP);
    if (next && next != axis->direction) {
        tap(arrows[index][next > 0]);
    }
    if (deep && (!axis->deep || next != axis->direction)) {
        axis->due = now + REPEAT_DELAY;
    } else if (deep && now >= axis->due) {
        tap(arrows[index][next > 0]);
        axis->due = now + REPEAT_INTERVAL;
    }
    axis->direction = next;
    axis->deep = deep;
}

static void scroll_sample(int x, int y, int64_t now) {
    axes[0].direction = direction(x, axes[0].direction);
    const int previous_y = axes[1].direction;
    axes[1].direction = direction(y, previous_y);
    if (abs(x) <= RELEASE && abs(y) <= RELEASE) {
        navigation_sent = false;
    }
    if (axes[0].direction && !navigation_sent) {
        tap(axes[0].direction > 0 ? C_AC_FORWARD : C_AC_BACK);
        navigation_sent = true;
    }

    const int vertical = axes[1].direction;
    if (!vertical || (now < scroll_due && previous_y == vertical)) {
        return;
    }
    const int magnitude = CLAMP(abs(y), PRESS, ADC_CENTER);
    const int interval = 150 - 115 * (MIN(magnitude, 1400) - PRESS) / (1400 - PRESS);
    scroll(-vertical);
    scroll_due = now + interval;
}

static void process_sample(const int16_t values[2]) {
    if (!calibrated) {
        calibrate(values);
        return;
    }
    for (size_t i = 0; i < ARRAY_SIZE(filtered); i++) {
        filtered[i] = filter_valid ? (3 * filtered[i] + values[i]) / 4 : values[i];
    }
    filter_valid = true;

    const int px = SWAP_XY ? 1 : 0;
    const int py = 1 - px;
    const int x = (filtered[px] - center[px]) * (INVERT_X ? -1 : 1);
    const int y = (filtered[py] - center[py]) * (INVERT_Y ? -1 : 1);
    const bool mode = zmk_keymap_layer_active(1);
    if (mode != scroll_mode) {
        reset_stick();
        scroll_mode = mode;
    }
    if (!armed) {
        armed = abs(x) <= RELEASE && abs(y) <= RELEASE;
        return;
    }
    const int64_t now = k_uptime_get();
    const int mag = MAX(abs(x), abs(y));
    if (mag <= RELEASE) {
        selected_axis = -1;
    } else if (selected_axis == -1 && mag >= PRESS) {
        selected_axis = abs(x) > abs(y) ? 0 : 1;
    }
    const int sx = selected_axis == 0 ? x : 0;
    const int sy = selected_axis == 1 ? y : 0;
    if (scroll_mode) {
        scroll_sample(sx, sy, now);
    } else {
        arrow_sample(0, sx, now);
        arrow_sample(1, sy, now);
    }
}

static void report_ajs_error(const char *operation, int err) {
    if (k_uptime_get() >= next_sample_log) {
        LOG_WRN("AJS %s: %d", operation, err);
        next_sample_log = k_uptime_get() + 1000;
    }
}

static void sample(struct k_work *work) {
    ARG_UNUSED(work);
    if (!usb_ready()) {
        gpio_pin_set_dt(&power, 0);
        powered = false;
        reset_stick();
        k_work_reschedule(&sample_work, K_MSEC(SAMPLE_MS));
        return;
    }
    if (!powered) {
        const int err = gpio_pin_set_dt(&power, 1);
        if (err) {
            report_ajs_error("power GPIO", err);
        }
        powered = err == 0;
        k_work_reschedule(&sample_work, K_MSEC(SAMPLE_MS));
        return;
    }

    int16_t values[2];
    const struct adc_sequence sequence = {
        .channels = BIT(0) | BIT(1), .buffer = values,
        .buffer_size = sizeof(values), .resolution = 12,
    };
    const int err = adc_read(channels[0].dev, &sequence);
    if (err) {
        report_ajs_error("ADC read", err);
        reset_stick();
    } else if (usb_ready()) {
        if (k_uptime_get() >= next_sample_log) {
            LOG_INF("AJS raw X=%d Y=%d calibrated=%d", values[0], values[1], calibrated);
            next_sample_log = k_uptime_get() + 200;
        }
        if (values[0] >= 0 && values[0] <= ADC_MAX && values[1] >= 0 && values[1] <= ADC_MAX) {
            process_sample(values);
        } else {
            reset_stick();
        }
    }
    k_work_reschedule(&sample_work, K_MSEC(SAMPLE_MS));
}

static void stop_alt(void) {
    if (alt_active) {
        alt_active = false;
        if (usb_ready()) {
            key(LALT, false);
        } else {
            zmk_hid_release(LALT);
            keyboard_resync = true;
        }
    }
    k_work_cancel_delayable(&alt_work);
}

static void repeat_alt(struct k_work *work) {
    ARG_UNUSED(work);
    k_mutex_lock(&alt_lock, K_FOREVER);
    if (!usb_ready()) {
        stop_alt();
    } else if (alt_active) {
        const int64_t time_left = alt_due - k_uptime_get();
        if (time_left <= 0) {
            tap(TAB);
            alt_due = k_uptime_get() + ALT_INTERVAL;
        }
        k_work_reschedule(&alt_work, K_MSEC(MAX(1, alt_due - k_uptime_get())));
    }
    k_mutex_unlock(&alt_lock);
}

static int ano_press(struct zmk_behavior_binding *binding, struct zmk_behavior_binding_event event) {
    ARG_UNUSED(event);
    if (binding->param1 == ANO_SCROLL_DOWN || binding->param1 == ANO_SCROLL_UP) {
        if (usb_ready()) {
            scroll(binding->param1 == ANO_SCROLL_UP ? 1 : -1);
        }
        return ZMK_BEHAVIOR_OPAQUE;
    }

    k_mutex_lock(&alt_lock, K_FOREVER);
    if (usb_ready()) {
        if (binding->param1 == ANO_SWITCH_REPEAT) {
            if (!alt_active) {
                alt_active = true;
                key(LALT, true);
                tap(TAB);
                alt_due = k_uptime_get() + ALT_DELAY;
                k_work_reschedule(&alt_work, K_MSEC(ALT_DELAY));
            }
        } else {
            key(LALT, true);
            tap(TAB);
            key(LALT, false);
        }
    }
    k_mutex_unlock(&alt_lock);
    return ZMK_BEHAVIOR_OPAQUE;
}

static int ano_release(struct zmk_behavior_binding *binding, struct zmk_behavior_binding_event event) {
    ARG_UNUSED(event);
    if (binding->param1 == ANO_SWITCH_REPEAT) {
        k_mutex_lock(&alt_lock, K_FOREVER);
        stop_alt();
        k_mutex_unlock(&alt_lock);
    }
    return ZMK_BEHAVIOR_OPAQUE;
}

static int usb_changed(const zmk_event_t *event) {
    ARG_UNUSED(event);
    if (!usb_ready()) {
        k_mutex_lock(&alt_lock, K_FOREVER);
        stop_alt();
        k_mutex_unlock(&alt_lock);
        reset_stick();
        if (powered) {
            gpio_pin_set_dt(&power, 0);
            powered = false;
        }
    } else {
        k_mutex_lock(&alt_lock, K_FOREVER);
        if (keyboard_resync && zmk_usb_hid_send_keyboard_report() == 0) {
            keyboard_resync = false;
        }
        k_mutex_unlock(&alt_lock);
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(unii_usb, usb_changed);
ZMK_SUBSCRIPTION(unii_usb, zmk_usb_conn_state_changed);

static const struct behavior_driver_api ano_api = {
    .binding_pressed = ano_press,
    .binding_released = ano_release,
};

BEHAVIOR_DT_INST_DEFINE(0, NULL, NULL, NULL, NULL, POST_KERNEL,
                        CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &ano_api);

static int standalone_init(void) {
    k_work_init_delayable(&alt_work, repeat_alt);
    if (!gpio_is_ready_dt(&power)) {
        LOG_ERR("AJS power GPIO unavailable");
        return -ENODEV;
    }
    int err = gpio_pin_configure_dt(&power, GPIO_OUTPUT_INACTIVE);
    if (err) {
        LOG_ERR("AJS power GPIO setup: %d", err);
        return err;
    }
    for (size_t i = 0; i < ARRAY_SIZE(channels); i++) {
        if (!adc_is_ready_dt(&channels[i])) {
            LOG_ERR("AJS ADC unavailable");
            return -ENODEV;
        }
        err = adc_channel_setup_dt(&channels[i]);
        if (err) {
            LOG_ERR("AJS ADC channel %u setup: %d", (unsigned int)i, err);
            return err;
        }
    }
    k_work_init_delayable(&sample_work, sample);
    k_work_schedule(&sample_work, K_MSEC(SAMPLE_MS));
    return 0;
}

SYS_INIT(standalone_init, APPLICATION, 80);
