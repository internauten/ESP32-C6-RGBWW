# Changelog

## Unreleased

- Initial repository scaffold: README, licenses, directory layout.
- Documented SPDX header convention in CONTRIBUTING.md.
- Recorded design decisions (common anode, DIP-switch protocol selection, no current measurement).
- Decided on two firmware images (Matter, Zigbee) selected by a DIP-switch loader.
- Added ESP-IDF firmware scaffold: `loader`, `matter_app`, `zigbee_app`, shared `rgbww_core` component and partition table.
- Added GitHub Actions workflows: REUSE lint, firmware build, KiCad ERC/DRC, documentation check.
- Added `REUSE.toml` and `LICENSES/` for REUSE compliance.
