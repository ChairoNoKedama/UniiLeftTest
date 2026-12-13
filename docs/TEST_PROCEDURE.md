# Windows / Unii left standalone test procedure

## Firmware

1. Open [Actions](https://github.com/ChairoNoKedama/UniiLeftTest/actions/workflows/build.yml).
2. Choose a workflow run with a **green checkmark** and open `unii-left-standalone-debug` under **Artifacts**.
3. Unzip the downloaded ZIP. Confirm `unii_left_standalone_debug.uf2` is present (not a `.zip` renamed to `.uf2`).
4. **Remove the CR2450 battery** before USB power; leave the right half disconnected.

## Flash

1. Plug the left XIAO Plus into Windows over a USB data cable. Enter the nRF52840 bootloader with a **double reset** on the XIAO's reset pads/button as supported by its installed bootloader.
2. A removable UF2 volume should appear (usually `XIAO-SENSE` or similar, depending on bootloader). Copy `unii_left_standalone_debug.uf2` into this volume.
3. Let the device reboot; bootloader volume disappearing is expected. The firmware is now USB HID, not split-peripheral.

## USB check

- In Windows Device Manager, inspect **Keyboards > HID Keyboard Device** and **Human Interface Devices**, not only the device name. This test firmware may show a different USB product string. A previous Code 28 entry does not by itself prove matrix failure.
- Run `Win+R → notepad` and set input language to English (US) to make HID key labels easy to interpret.
- If no keyboard device enumerates, first check cable, firmware image, USB enumeration, and bootloader. Reflash is possible via double reset.

## Press-test sequence

Press and release **one switch at a time**. The expected output is `ABCDEFGHIJKLMNOPQRSTUVW` for the 23 K switches, `XYZ12` for LY1..5, `3` for TACT, and `4567` for ANO2..5. See `HARDWARE_MAPPING.md` for exact physical/matrix correspondence.
- All characters appear once per tap (assuming no OS repeat): all tested scan contacts and USB HID path work.
- One or a few contacts fail: check those physical switches, soldering, associated diode polarity/continuity, and shared row/col lines.
- Entire row or column fails: shared GPIO/trace/pull configuration and solder joints become primary suspects.
- No keys work but USB HID enumerates: check **matrix wiring AND polarity against the actual PCB first**; do not conclude a split BLE issue.
- Text typing works but ordinary split build fails: investigate BLE pairing, central/peripheral roles, split config, and version mismatch.

## Limits

No USB CDC logging is enabled, avoiding USB composite enumeration confounds. D6 ANO center, D10 analog SW, analog axes, and encoder rotation are **not tested** in this minimal image. A successful GitHub build cannot establish PCB pinout, diode polarity, device behavior, or hardware integrity.
