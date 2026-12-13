# Left USB firmware test on Windows

1. Remove the coin cell and disconnect the right half. Double-press XIAO RESET,
   copy the UF2 to the bootloader drive and let it reboot. Select the Japanese
   106/109-key hardware layout in Windows. Keep the analog stick centered at boot.
2. In a text editor, verify L01–L23 against the base keymap, including 変換 and
   半角／全角. Check LY up/right/down/left/center for 1/2/3/4/5.
3. Check TACT left click and drag. Check ANO rotation in both directions and
   confirm ANO center sends Print Screen.
4. With multiple windows and browser tabs open, check ANO up for Win+Tab,
   left for Ctrl+Tab, right for one Alt+Tab even when held, and down for Alt+Tab
   followed by repeated Tab while held. Release down and check that Alt is up.
5. Check AJS four directions. A shallow tilt taps once; a deep tilt repeats;
   neutral stops it. Push center and verify slow/fast vertical scroll plus one
   Back/Forward per sideways gesture. Press L23 while this mode is active to
   verify it remains active on Layer 2 and after L23 is released.
6. Tap L23 for Space. Hold it for !, ", #, $, % and F1–F10. Press L11 and L12
   within 30 ms for [ on every layer, with no individual D/F or F3/F4.
7. Test Windows USB suspend/reconnect with ANO down held. After reconnect and
   release, type normally and check that neither Alt nor Tab remains held.
