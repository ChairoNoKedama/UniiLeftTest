# Unii left AJS circuit diagnostic

USB CDC only. No keyboard or pointing reports. Open the COM port at
115200, 8N1, with DTR enabled and hardware flow control disabled. Type
`1` to power the joystick from D2, or `0` to return D2 to high impedance.
D2 is high impedance at boot. Send `n/u/d/r/l/p` to mark neutral, up, down, right, left or push in the log. D2 readback uses SAADC AIN4 (P0.28). Use USB power with the coin cell removed.

| Field | Signal | XIAO Plus pin | nRF52840 pin | AJS connector J2 |
| --- | --- | --- | --- | --- |
| VCC_D2 | Power, voltage at MCU pad | D2 | P0.28 | 1 |
| Y | ADC | D1 | P0.03 | 2 |
| SW | Active low with pull-up | D10 | P1.15 | 3 |
| Ground | Common ground | GND | GND | 4 |
| X | ADC | D0 | P0.02 | 5 |

Voltage readings are approximate and refer to MCU pads. Check J2 pins 1
and 4 directly if D2 reads near 3.3 V but both axes are flat. Move one axis
at a time and verify that the corresponding ADC value changes. Push the
stick and verify UP → PRESSED → UP. Flat or swapped readings are visible
without calibration or a dead zone.
