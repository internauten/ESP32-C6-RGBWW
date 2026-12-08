# Changelog

## Unreleased

- Added KiCad project (`hardware/rgbww.kicad_pro`), root sheet and the sheets `power_in`, `supply`, `mcu`, `usb`, `outputs` (ERC clean, nets checked against the schematic plan).
- Initial repository scaffold: README, licenses, directory layout.
- Documented SPDX header convention in CONTRIBUTING.md.
- Recorded design decisions (common anode, DIP-switch protocol selection, no current measurement).
- Decided on two firmware images (Matter, Zigbee) selected by a DIP-switch loader.
- Added ESP-IDF firmware scaffold: `loader`, `matter_app`, `zigbee_app`, shared `rgbww_core` component and partition table.
- Restricted supply voltage to 12 V and 24 V (no 5 V), added undervoltage lockout.
- Decided ripple strategy for the input bulk capacitor: electrolytic `C2` plus three ceramic capacitors at the output stage.
- Added DIP switch footprint (CTS 218-6LPSRF) to the project library.
- Researched buck inductor and capacitors (Bourns SRN4018-6R8M, Panasonic EEE-FK1J101P, ceramics).
- Added project library with the LMR36006 symbol and VQFN-HR-12 footprint (`hardware/lib/`).
- Added schematic plan (`docs/schematic-plan.md`), chose a yellow status LED, raised the bulk capacitor rating to 63 V.
- Chose USB-C receptacle GCT USB4105-GF-A (DigiKey 2073-USB4105-GF-ACT-ND), specification checked.
- Chose DIP switch CTS 218-6LPSRF (DigiKey 119-218-6LPSRFCT-ND), datasheet checked.
- Researched DIP switch, tactile switches, status LED and USB-C connector (`docs/components.md`).
- Chose 60 V output FET: DMTH6005LK3-13 (available at digikey.ch; DMTH6010LK3 is not available). Datasheet checked: Rds(on), gate charge and thermal figures added.
- Researched input side (TVS, USB ESD and connector, LMR36006 component values, module pin table). GPIO10 is not exposed on the module, PWM channel 5 moved to GPIO14.
- Added `hardware/datasheets/` for local manufacturer datasheets (ignored by Git).
- Checked gate driver (UCC27524A) against its datasheet. Gate rail changed from a plain Zener clamp to a regulated 8.5 V rail.
- Chose a gate driver stage for the output FETs (no 3.3 V-specified 40 V FET found).
- Added component research (`docs/components.md`).
- Added hardware design notes (`docs/hardware.md`) and moved the default DIP switch GPIOs away from strapping pins (18 to 22).
- Added GitHub Actions workflows: REUSE lint, firmware build, KiCad ERC/DRC, documentation check.
- Added `REUSE.toml` and `LICENSES/` for REUSE compliance.
