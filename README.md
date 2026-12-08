# ESP32-C6 RGBWW PWM Controller

A module for driving RGB, RGBW, RGB+CCT, single-colour and CCT LED strips.

## Features

- 5 channels
- Input voltage 12 V or 24 V (nominal), no 5 V operation
- Max. total current 6 A
- Max. single-channel current 6 A
- Max. connected power: 72 W @ 12 V DC, 144 W @ 24 V DC
- Common-Anode (+)
- Control via Wi-Fi (Matter), Zigbee and Thread (selectable via DIP switch)
- Mode (RGB, etc.) selectable via radio protocol or DIP switch
- Based on the ESP32-C6
- No current measurement

## Repository layout

| Path        | Content                                   | License          |
|-------------|-------------------------------------------|------------------|
| `hardware/` | KiCad schematic and PCB                   | CERN-OHL-P-2.0   |
| `firmware/` | ESP-IDF firmware                          | MIT              |
| `docs/`     | Documentation (English)                   | MIT              |

## Repository requirements

- Documentation must be kept up to date with every change (see [CONTRIBUTING.md](CONTRIBUTING.md)).
- Documentation is written in English.
- Schematic and PCB are designed with KiCad Version 10.
- Software license: [MIT](LICENSE)
- Hardware license: [CERN Open Hardware Licence Version 2 - Permissive](hardware/LICENSE)

## Status

Early planning stage. See [docs/index.md](docs/index.md) for the current design notes.
