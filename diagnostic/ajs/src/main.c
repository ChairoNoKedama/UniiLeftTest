/* SPDX-License-Identifier: MIT */
#include <errno.h>
#include <stdbool.h>
#include <stdint.h>
#include <zephyr/device.h>
#include <zephyr/drivers/adc.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/usb/usb_device.h>

#define PINS DT_PATH(zephyr_user)

static const struct gpio_dt_spec supply = GPIO_DT_SPEC_GET(PINS, ajs_power_gpios);
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(PINS, ajs_switch_gpios);
static const struct device *const console = DEVICE_DT_GET(DT_CHOSEN(zephyr_console));
static const struct adc_dt_spec channels[] = {
    ADC_DT_SPEC_GET_BY_IDX(PINS, 0),
    ADC_DT_SPEC_GET_BY_IDX(PINS, 1),
    ADC_DT_SPEC_GET_BY_IDX(PINS, 2),
};

static int init_channel(const struct adc_dt_spec *channel)
{
    if (!adc_is_ready_dt(channel)) {
        return -ENODEV;
    }
    return adc_channel_setup_dt(channel);
}

static void print_channel(const char *name, const struct adc_dt_spec *channel, int setup_status)
{
    int16_t raw;
    struct adc_sequence seq = { .buffer = &raw, .buffer_size = sizeof(raw) };

    int err = setup_status;
    if (!err) {
        err = adc_sequence_init_dt(channel, &seq);
    }
    if (!err) {
        err = adc_read_dt(channel, &seq);
    }
    if (err) {
        printk(" %s=ERR(%d)", name, err);
        return;
    }

    int32_t mv = raw;
    if (adc_raw_to_millivolts_dt(channel, &mv) == 0) {
        printk(" %s=%d/%dmV", name, raw, (int)mv);
    } else {
        printk(" %s=%d", name, raw);
    }
}

int main(void)
{
    if (!device_is_ready(console) || usb_enable(NULL) != 0) {
        return 0;
    }

    const int supply_status = gpio_is_ready_dt(&supply)
        ? gpio_pin_configure_dt(&supply, GPIO_DISCONNECTED) : -ENODEV;
    const int button_status = gpio_is_ready_dt(&button)
        ? gpio_pin_configure_dt(&button, GPIO_INPUT) : -ENODEV;
    int adc_status[ARRAY_SIZE(channels)];
    for (size_t i = 0; i < ARRAY_SIZE(channels); i++) {
        adc_status[i] = init_channel(&channels[i]);
    }

    bool was_open = false;
    bool powered = false;
    int power_error = supply_status;
    int64_t next_sample = 0;

    while (true) {
        uint32_t dtr = 0;
        if (uart_line_ctrl_get(console, UART_LINE_CTRL_DTR, &dtr) != 0 || !dtr) {
            if (was_open && powered) {
                power_error = gpio_pin_configure_dt(&supply, GPIO_DISCONNECTED);
                powered = power_error != 0;
            }
            was_open = false;
            k_sleep(K_MSEC(50));
            continue;
        }
        if (!was_open) {
            printk("\nUnii AJS diagnostic v2 | 1=power on, 0=high impedance | markers n/u/d/r/l/p | raw/mV\n");
            was_open = true;
        }

        unsigned char command;
        while (uart_poll_in(console, &command) == 0) {
            if (command == '1' || command == '0') {
                const bool enable = command == '1';
                power_error = supply_status ? supply_status : gpio_pin_configure_dt(
                    &supply, enable ? GPIO_OUTPUT_ACTIVE : GPIO_DISCONNECTED);
                if (!power_error) {
                    powered = enable;
                    next_sample = k_uptime_get() + 50;
                }
                printk("D2 %s result=%d\n", enable ? "ON" : "Hi-Z", power_error);
            } else if (command == 'n' || command == 'u' || command == 'd' ||
                       command == 'r' || command == 'l' || command == 'p') {
                printk("MARK %c\n", command);
            }
        }

        if (k_uptime_get() >= next_sample) {
            printk("D2=%s", powered ? "ON" : "Hi-Z");
            if (power_error) {
                printk(" gpio_err=%d", power_error);
            }
            print_channel("VCC_D2", &channels[2], adc_status[2]);
            print_channel("X", &channels[0], adc_status[0]);
            print_channel("Y", &channels[1], adc_status[1]);
            const int sw = button_status ? button_status : gpio_pin_get_dt(&button);
            if (sw < 0) {
                printk(" SW=ERR(%d)\n", sw);
            } else {
                printk(" SW=%s\n", sw ? "PRESSED" : "UP");
            }
            next_sample = k_uptime_get() + 200;
        }
        k_sleep(K_MSEC(10));
    }
}
