# XIAO nRF52840 AJS USB bench test
USB only. Connect X to D0, Y to D1, active-low push to D3, ground to GND.
Use 3V3 only for a compatible stick with verified pin order. Leave D2, D4 and VBUS unconnected.
Keep the stick centered for two seconds at USB startup. Push sends A.
X low/high maps to left/right, Y low/high to up/down. Dominant axis wins.
USB serial logs show raw 12-bit X/Y, center, ready, key (0 released, 1 left, 2 right, 3 up, 4 down).
Replug USB to recalibrate. Build ajs_test.uf2 via Actions.
