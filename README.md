# Unii left standalone hardware test (ZMK)

Standalone **USB HID** firmware for the Unii left PCB, independent of right half and BLE split. Source reference: `ChairoNoKedama/kbd_v1/05_FIRMWARE/20261117_unii`, not the missing final KiCad PCB.

## Build
- GitHub Actions: **Build Unii left standalone** > latest successful run > Artifacts > `unii-left-standalone-debug`.
- Extract `unii_left_standalone_debug.uf2` from the merged ZIP.
- Firmware: ZMK pinned to commit `4de313367288aad5aeaa1243890e40dc813f7008` (same as source project); board `xiao_ble/nrf52840/zmk`. This target is used for XIAO nRF52840 and Plus, pending physical validation.
- Requires the existing Adafruit/nRF52840 UF2 bootloader. See `docs/TEST_PROCEDURE.md`.

## Scope
- Standard GPIO matrix, 6 rows × 6 columns; 33 populated contacts (23 keyboard switches, 5-way switch 5 contacts, encoder directional contacts 4, tact 1).
- Two independent button inputs (analog stick SW and encoder center), as additional ZMK keyscan, are **not enabled** in this initial minimal build; the first objective is isolating the 33 matrix contacts. No analog axes and no encoder rotation.
- No BLE, split, CDC logging, custom drivers, battery read, or PMW3610.
- **Crucial caveat:** actual manufactured left `.kicad_pcb`/`.kicad_sch` unavailable through the consulted repositories; matrix GPIO mapping and diode `col2row` are **source-specification assumptions**, not PCB-net verification. Diode direction mixing has NOT been excluded. See `docs/HARDWARE_MAPPING.md`.

## Why this build differs from the shipping firmware
The normal left configuration explicitly has `CONFIG_ZMK_USB=n`, and the shared `Kconfig.defconfig` sets `ZMK_SPLIT=y`. The standalone shield does not inherit either setting.

## Source
Only this test repository is written. The source files read from `Unii`, `kbd_v1`, and ZMK are not modified.
