# Hardware

KiCad 10 project. The schematic is complete as a first draft (`rgbww.kicad_sch` with the sheets `power_in`,
`supply`, `mcu`, `usb`, `outputs`); the PCB is not started yet. Symbols have no wires: pins are joined by net labels
and power symbols, parts are only roughly arranged. See [../docs/schematic-plan.md](../docs/schematic-plan.md).

`lib/` holds the project symbol and footprint library (`rgbww`), registered by `sym-lib-table` and `fp-lib-table`.

License: [CERN-OHL-P-2.0](LICENSE)
