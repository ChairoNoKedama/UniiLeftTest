# Left PCB mapping

Board references are from the supplied left revision 7 KiCad files. The XIAO
footprint nets and auxiliary part nets were cross-checked against the shield
overlay. The implemented diode direction is column to row. The circuit can
place the diode before or after a switch along that path.

| Signal | XIAO Plus | nRF52840 |
| --- | --- | --- |
| AJS X, Y, power | D0, D1, D2 | P0.02, P0.03, P0.28 |
| AJS center | D10 | P1.15 |
| ANO center, A, B | D6, D7, D8 | P1.11, P1.12, P1.13 |
| Rows 0–5 | D3, D4, D5, D11, D12, D13 | P0.29, P0.04, P0.05, P0.15, P0.19, P1.01 |
| Columns 0–5 | D9, D14, D15, D17, D18, D19 | P1.14, P0.09, P0.10, P1.03, P1.05, P1.07 |
| Unused | D16 | P0.31 |

| Matrix row | COL0 | COL1 | COL2 | COL3 | COL4 | COL5 |
| --- | --- | --- | --- | --- | --- | --- |
| 0 | LY Left | LY Center | LY Up | LY Right | LY Down | |
| 1 | ANO Down | ANO Right | ANO Up | ANO Left | TACT | |
| 2 | L01 | L02 | L03 | L04 | L05 | L06 |
| 3 | L08 | L10 | L11 | L12 | L13 | L07 |
| 4 | L15 | L09 | L18 | L19 | L20 | L14 |
| 5 | L21 | L16 | L17 | L23 | L22 | |

LY directions follow schematic pins 2=left, 3=center, 4=up, 5=right, 6=down,
traced through diode pads to the columns. ANO pins S2=down, S3=right,
S4=up and S5=left connect through D2, D3, D4 and D33. The two center inputs
use active-low GPIOs with pull-ups. D14/D15 are reclaimed from NFC.
