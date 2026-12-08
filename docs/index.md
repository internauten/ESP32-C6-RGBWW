# Documentation

Design notes for the ESP32-C6 RGBWW PWM controller.

## Design decisions

- **LED connection:** common anode (+). Channels are switched on the low side.
- **Radio protocol:** Wi-Fi (Matter), Zigbee or Thread is selected via DIP switch. Only one protocol is active at a time, which avoids sharing the single 802.15.4 radio between Thread and Zigbee.
- **Firmware structure:** two application images plus a small loader.
  - *Matter image* (`esp-matter`): Wi-Fi or Thread, chosen at boot from the DIP switch.
  - *Zigbee image* (`esp-zigbee-sdk`): Zigbee only.
  - *Loader*: reads the DIP switch at boot, sets the boot partition to the matching image and starts it. Changing the protocol requires a restart.
  - Shared code (PWM driver, colour model, mode manager) is a common component used by both images.
- **LED mode:** RGB, RGBW, RGB+CCT, single-colour or CCT, selectable via radio protocol or DIP switch.
- **Current measurement:** none. The input is protected by a fuse, and the firmware limits the output power in software.

## Open design questions

- Loader design: custom second-stage bootloader hook or a minimal factory app that switches the OTA partition? Partition table layout and flash size (Matter needs a large image).
- OTA updates: how are the two images updated independently?
- DIP-switch coding: the firmware assumes 5 positions (2 for protocol, 3 for mode), see `firmware/README.md`. Confirm for the PCB.
- Should the loader run on every boot (bootloader hook) instead of each image checking the DIP switch itself?
- Target board size / form factor? (see also open points in [hardware.md](hardware.md))

## Pages

- [Hardware design](hardware.md): decisions, power stage, supply, GPIO assignment
- [Component research](components.md): candidate parts and open issues
- [Schematic plan](schematic-plan.md): sheets, nets, reference designators and values

## Planned sections

- Hardware: power stage, power supply, radio, DIP-switch coding
- Firmware: architecture, modes, protocols
- Build and flash instructions
