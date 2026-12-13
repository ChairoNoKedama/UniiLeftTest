# Hardware mapping — verification status

**Source**: `ChairoNoKedama/kbd_v1/05_FIRMWARE/20261117_unii/config/hardware.json`, `config/boards/shields/unii/unii_left.overlay` and `SPECIFICATION.md`.
**NOT verified** against the manufactured `20261101_Left(6).kicad_pcb` and `.kicad_sch`, which were not available in the readable repository. Treat all nets below as **assumed** until KiCad confirmation.

## MCU mapping and matrix nets

| Matrix | XIAO Plus D | Nordic GPIO | PCB net (specification only) | Driver role |
|---|---|---|---|---|
| ROW0 | D3 | P0.29 | ROW0 | input/pulldown |
| ROW1 | D4 | P0.04 | ROW1 | input/pulldown |
| ROW2 | D5 | P0.05 | ROW2 | input/pulldown |
| ROW3 | D11 | P0.15 | ROW3 | input/pulldown |
| ROW4 | D12 | P0.19 | ROW4 | input/pulldown |
| ROW5 | D13 | P1.01 | ROW5 | input/pulldown |
| COL0 | D9 | P1.14 | COL0 | output |
| COL1 | D14 | P0.09 | COL1 | output, NFC remapped |
| COL2 | D15 | P0.10 | COL2 | output, NFC remapped |
| COL3 | D17 | P1.03 | COL3 | output |
| COL4 | D18 | P1.05 | COL4 | output |
| COL5 | D19 | P1.07 | COL5 | output |

Remaining GPIOs according to spec: D0/P0.02 analog X; D1/P0.03 analog Y; D2/P0.28 analog power; D6/P1.11 ANO center; D7/P1.12 encoder A; D8/P1.13 encoder B; D10/P1.15 analog SW; D16/P0.31 unused. None are driven by this first test image.

## Diodes — unresolved manufacturing-level risk

The firmware specification says **all matrix diodes are col2row**: anode on COL, cathode on ROW; the standalone driver implements this. The reported possibility of mixed real-PCB polarity is **not resolved**. The standard ZMK matrix KSCAN supports one direction per matrix instance; it cannot selectively configure one diode per contact. Incorrect polarity can make keys undetectable despite perfect soldering. Inspect actual PCB nets and diode footprints (pads 1/2) and compare to populated cathode stripe before using a failure result to condemn hardware. The LY/ANO switch COM pins may lack individual diodes depending on PCB implementation; validate these paths too.

## Matrix contacts and HID outputs (US keyboard layout)

Rows/columns are zero-based. Keymap is ordered physically: K1..K23, LY1..LY5, TACT, ANO2..ANO5.

| Contact | Matrix row,col | USB key |
|---|---|---|
| K1 | 2,0 | A |
| K2 | 2,1 | B |
| K3 | 2,2 | C |
| K4 | 2,3 | D |
| K5 | 2,4 | E |
| K6 | 2,5 | F |
| K7 | 3,5 | G |
| K8 | 3,0 | H |
| K9 | 4,1 | I |
| K10 | 3,1 | J |
| K11 | 3,2 | K |
| K12 | 3,3 | L |
| K13 | 3,4 | M |
| K14 | 4,5 | N |
| K15 | 4,0 | O |
| K16 | 5,1 | P |
| K17 | 5,2 | Q |
| K18 | 4,2 | R |
| K19 | 4,3 | S |
| K20 | 4,4 | T |
| K21 | 5,0 | U |
| K22 | 5,4 | V |
| K23 | 5,3 | W |
| LY1 | 0,0 | X |
| LY2 | 0,1 | Y |
| LY3 | 0,2 | Z |
| LY4 | 0,3 | 1 |
| LY5 | 0,4 | 2 |
| TACT | 1,4 | 3 |
| ANO2 | 1,0 | 4 |
| ANO3 | 1,1 | 5 |
| ANO4 | 1,2 | 6 |
| ANO5 | 1,3 | 7 |

**Not in v1 test**: D6 ANO-center, D10 analog SW; D7/D8 rotary encoder; D0/D1/D2 analog axes/power. These should be verified after the 33 contacts pass.

## Other concerns

- XIAO **Plus** variant's additional D11–D19 pads and mappings follow the original specification and ZMK source assumptions; not physically validated against final PCB.
- XIAO Plus/regular XIAO nRF52840 share Nordic nRF52840 but differ in accessible pads; the board selected is the existing project's `xiao_ble/nrf52840/zmk`.
- If all matrix contacts fail, examine USB enumeration/HID status first, then ROW/COL continuity and diode polarity. Only then consider a split BLE fault.
