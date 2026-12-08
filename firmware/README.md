# Firmware

ESP-IDF firmware for the ESP32-C6 (target `esp32c6`, 4 MB flash).

License: MIT (see `../LICENSE`)

## Structure

Three separate ESP-IDF projects share one partition table and one component.

```text
firmware/
  partitions.csv             shared partition table
  components/rgbww_core/     shared code: PWM driver, colour model, DIP switch,
                             mode manager, image selection
  loader/                    factory partition: picks the image from the DIP switch
  matter_app/                ota_0: Matter over Wi-Fi / Thread   (esp-matter)
  zigbee_app/                ota_1: Zigbee                       (esp-zigbee-sdk)
```

| Partition | Content     | Offset     | Size       |
|-----------|-------------|------------|------------|
| factory   | loader      | `0x20000`  | `0x20000`  |
| ota_0     | matter_app  | `0x40000`  | `0x1A0000` |
| ota_1     | zigbee_app  | `0x1E0000` | `0x100000` |

Sizes are placeholders. See `partitions.csv`.

## How the image selection works

1. On first boot `otadata` is empty and the bootloader starts the loader.
2. The loader reads the DIP switch, sets the boot partition to `ota_0` (Matter)
   or `ota_1` (Zigbee) and restarts.
3. From then on the bootloader starts that image directly. Each image checks the
   DIP switch at startup and, if the protocol changed, switches the boot
   partition and restarts (`boot_select_ensure()`).

## DIP switch

Switch closed = 1. DIP1 and DIP3 are the least significant bits.

| DIP1..2 | Protocol           | DIP3..5 | Mode                    |
|---------|--------------------|---------|-------------------------|
| `00`    | Matter over Wi-Fi  | `000`   | software (radio / NVS)  |
| `01`    | Matter over Thread | `001`   | RGB                     |
| `10`    | Zigbee             | `010`   | RGBW                    |
| `11`    | reserved           | `011`   | RGB+CCT                 |
|         |                    | `100`   | single colour           |
|         |                    | `101`   | CCT                     |
|         |                    | `110`, `111` | reserved           |

GPIO numbers for PWM outputs and DIP switch are placeholders (`menuconfig`,
"RGBWW core") until the schematic is final.

## Build

Requires ESP-IDF (version to be pinned). Build each project separately:

```sh
cd loader        # or matter_app / zigbee_app
idf.py set-target esp32c6
idf.py build
```

Flash all three images to their partitions (offsets from `partitions.csv`).

## Status

Scaffold only. The `matter_app` and `zigbee_app` projects do not contain the
protocol stacks yet (`esp-matter` / `esp-zigbee-sdk` are not added). The code
has not been compiled yet.
