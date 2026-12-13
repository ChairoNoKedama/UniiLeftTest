# Unii left standalone USB firmware

This ZMK build runs the Unii left PCB from USB power and exposes keyboard,
consumer and mouse HID reports to Windows. Use a data-capable USB cable and
remove the coin cell for this test. The right half is unnecessary.

## Build and flash

GitHub Actions → Build Unii left standalone → latest successful run → firmware
artifact. Extract the UF2 and copy it to the XIAO bootloader drive after
double-pressing RESET. The board target is `xiao_ble/nrf52840/zmk` and ZMK is
pinned in `config/west.yml`. The verify job checks the UF2 format and device family.
See [test procedure](docs/TEST_PROCEDURE.md) and [board mapping](docs/HARDWARE_MAPPING.md).

## Standalone behavior

The product specification is [version 0.13](docs/SPECIFICATION.md).
This variant uses USB only. L23 taps Space and holds Layer 2. Layer 3 is omitted.
AJS center toggles Layer 1 independently of Layer 2. The normal keys and
combo target the Windows 106/109-key Japanese layout. JIS HID usages:
変換 0x8A, 半角／全角 0x35, left bracket 0x30.
The full ordered bindings are in the shield keymap.

The AJS starts sampling when USB HID is ready. Leave it centered for the first
16 samples. See the settings at the top of `src/standalone.c`: ADC 12 bits,
20 ms period, 2 ms settle, 600/400 press/release thresholds, 1200 deep threshold,
300 ms delay and 80 ms repeat. Axis swap and inversion are adjustable there.
Layer 1 emits scroll steps at intervals from 180 to 40 ms, and sends Back or
Forward once before returning to neutral. Each arrow report is a complete tap.
The ANO encoder uses 48 steps and 24 triggers per turn. Reverse the sensor
bindings to correct rotation if necessary. ANO selection repeats after 400 ms
and every 250 ms thereafter. ANO right sends a single Alt+Tab.

Physical orientation, ADC ranges and Windows behavior require bench testing.
