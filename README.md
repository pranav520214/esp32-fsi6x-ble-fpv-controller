# FS-i6X BLE FPV Controller

An experimental ESP32 bridge that converts FlySky FS-i6X trainer-port PPM input into a Bluetooth LE gamepad for FPV simulators.

## How it works

The firmware captures PPM pulses using a rising-edge interrupt and maps four radio channels to gamepad axes:

| RC channel | Control | BLE axis |
|---|---|---|
| CH1 | Roll | X |
| CH2 | Pitch, inverted | Y |
| CH3 | Throttle | RX |
| CH4 | Yaw | Z |

Centered controls include a small deadband. When no valid PPM frame arrives for more than 250 ms, the firmware reports centered roll, pitch and yaw with throttle at minimum.

## Source and hardware

- [main.cpp](main.cpp) — ESP32 firmware using the Arduino framework and a library providing `BleGamepad.h`.
- [Hardware image](image.png).
- [Demo video](WhatsApp%20Video%202026-05-27%20at%202.26.52%20PM.mp4).

The source assigns PPM input to **GPIO 4**. Confirm trainer-port pinout, signal voltage compatibility and a common ground before wiring; a complete wiring schematic is not included.

## Development

Use an ESP32 Arduino development environment with a compatible BLE Gamepad library. The repository contains the source file but does not include a PlatformIO configuration or a ready-made Arduino sketch folder.

After building and uploading in your configured environment:

1. Enable PPM trainer output on the transmitter.
2. Pair with **FS-i6X FPV Controller** over Bluetooth.
3. Map and calibrate the axes in your simulator.
4. Verify channel direction, throttle range and signal-loss behavior before use.

Serial output uses **115200 baud**. This project is a simulator input device; no aircraft-control interface is implemented.

## License

[MIT](LICENSE).
