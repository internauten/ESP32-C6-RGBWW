# Contributing

## Documentation

- Documentation is written in **English**.
- Any change to hardware or firmware must update `docs/` (and `docs/changelog.md`) in the same pull request.

## Licensing

- Firmware, scripts and documentation: MIT (`LICENSE`).
- Hardware (`hardware/`): CERN-OHL-P-2.0 (`hardware/LICENSE`).

### SPDX headers

Every new source file starts with an SPDX header.

Firmware (C/C++, `firmware/`):

```c
/*
 * SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
 * SPDX-License-Identifier: MIT
 */
```

Scripts and CMake files (`#` comments):

```python
# SPDX-FileCopyrightText: 2026 die.internauten.ch GmbH
# SPDX-License-Identifier: MIT
```

Markdown documentation does not need a header; it is covered by `LICENSE`.

KiCad files (schematic, PCB, libraries) and other generated files cannot carry
comment headers. Hardware design files are covered by `hardware/LICENSE`
(CERN-OHL-P-2.0). Put the license and copyright in the schematic and PCB title
block, e.g. `Copyright 2026 die.internauten.ch GmbH. CERN-OHL-P-2.0`.

### REUSE compliance

The repository follows the [REUSE specification](https://reuse.software/).
License texts are in `LICENSES/`, and files without a header (e.g. KiCad files)
are annotated in `REUSE.toml`. Check compliance with:

```sh
pip install reuse
reuse lint
```

When adding a new top-level file or directory, add it to `REUSE.toml`.

## Hardware

- Schematic and PCB are made with KiCad. ERC and DRC must pass before merging.

## Firmware

- Built with ESP-IDF targeting `esp32c6`.
