# ESP32 BLE Gamepad (2 sticks, 2 buttons)

A wireless gamepad built with an ESP32 DevKit.

- Works as an Xbox Series X controller. Tested on a Mac mini M4 and on Google TV.
- Sticks are calibrated at startup and limited to a circle (0.1% average circularity error in testing).

## Parts

- ESP32 DevKit (not ESP32-S2, which has no Bluetooth)
- 2 x KY-023 joystick modules
- 2 x push buttons
- Breadboard, jumper wires, USB data cable

## Wiring (original ESP32)

| Part | Pin |
|---|---|
| Left stick VRx / VRy / SW (Start) | D34 / D35 / D27 |
| Right stick VRx / VRy / SW (Select) | D32 / D33 / D14 |
| Button A | D25 to GND |
| Button B | D26 to GND |
| Joystick +5V pin | **3V3** (not 5V) |
| Joystick GND | GND |

For 4-leg buttons, use two diagonally opposite legs.

## Software

1. Install Arduino IDE and the **esp32 by Espressif** board package.
2. Install **NimBLE-Arduino** from Library Manager.
3. Install [ESP32-BLE-Gamepad v0.8.0](https://github.com/lemmingDev/ESP32-BLE-Gamepad/releases/tag/v0.8.0) from its ZIP file.
4. Open `mac_gamepad/mac_gamepad.ino`, select **ESP32 Dev Module** and upload.

## Use

Do not touch the sticks while the board starts. Pair it in your device's Bluetooth settings.

If a device paired with it before you changed the firmware, forget the controller and pair again.

## Troubleshooting

- Open Serial Monitor at 115200 to see the connection, buttons (1 = pressed) and raw stick values.
- A direction is reversed: change its `INVERT` value to `true`.
- A stick drifts: increase `DEADZONE`.
- macOS may show a firmware update notice on this controller. It still worked in testing.

## Credits

Built with [ESP32-BLE-Gamepad](https://github.com/lemmingDev/ESP32-BLE-Gamepad) by lemmingDev and [NimBLE-Arduino](https://github.com/h2zero/NimBLE-Arduino) by h2zero.
