# Arduino LCD Keypad Shield Diagnostics

Lightweight C++ diagnostic sketch for Arduino Uno/Mega equipped with a standard 16x2 LCD Keypad Shield (HD44780 + 5-button analog resistor ladder). Useful for quick bench testing of analog sensors, 5V rail stability, and serial telemetry without a connected PC.

## Features
- Real-time 5V supply rail voltage estimation via internal 1.1V bandgap reference
- Analog pin (A1–A5) live millivolt monitoring
- Hardware button threshold detection (Right, Up, Down, Left, Select)
- Non-blocking serial telemetry output at 115200 baud

## Pinout (Standard LCD Keypad Shield)
- LCD RS: D8, Enable: D9, D4: D4, D5: D5, D6: D6, D7: D7
- Backlight control: D10
- Keypad analog input: A0

## Usage
Open `lcd_diagnostics.ino` in Arduino IDE or PlatformIO, select your board (e.g., Arduino Uno), and upload.

## License
MIT
