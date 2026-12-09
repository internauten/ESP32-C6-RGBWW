# Schematic plan

Block-by-block plan for the KiCad schematic (KiCad 10). It fixes the nets, reference
designators and component values before anything is drawn. Parts and ratings are in
[components.md](components.md), decisions in [hardware.md](hardware.md).

Values below are calculated from datasheet figures. They are a starting point and must
be checked on the first prototype.

## Sheet structure

One hierarchical sheet per block, so each block fits on one page:

| Sheet | Content | Reference range |
|-------|---------|-----------------|
| `power_in` | input terminal, fuse, reverse-polarity P-FET, TVS | `J1`, `F1`, `Q1`, `D1..D2`, `R1..R2` |
| `supply` | 3.3 V buck, undervoltage lockout, gate rail `VG` | `U1`, `L1`, `C1..C12`, `R3..R12`, `Q2`, `D3` |
| `mcu` | ESP32-C6-MINI-1, reset, boot, status LED, DIP switch | `U5`, `SW1..SW3`, `D5`, `R30..R40` |
| `usb` | USB-C receptacle, ESD protection, CC resistors | `J3`, `U6`, `R41..R42` |
| `outputs` | 3 gate drivers, 5 FETs, output terminal | `U2..U4`, `Q3..Q7`, `J2`, `C14..C23`, `R13..R22` |

## Nets

| Net | Meaning |
|-----|---------|
| `VIN_TERM` | input terminal, before the fuse |
| `VIN_RAW` | after the fuse, before the P-FET |
| `VIN` | protected input (after the P-FET and the TVS), 10.7 V to 26.4 V |
| `GND` | ground |
| `+3V3` | 3.3 V rail |
| `VG` | gate drive rail, about 8.4 V |
| `EN_BUCK` | enable divider output |
| `GATE_Q1` | gate of the P-FET `Q1` (with `R1` and `D2`) |
| `CH1..CH5` | output channels (drain of the output FETs) |
| `PWM1..PWM5` | PWM signals from the ESP32 (GPIO0, 1, 2, 3, 14) |
| `GATE1..GATE5` | gate drive after the series resistors |
| `DIP1..DIP5` | DIP switch lines (GPIO18 to 22) |
| `USB_DP`, `USB_DN` | USB data (GPIO13, GPIO12) |
| `VBUS` | USB bus voltage (only to the ESD device) |

## `power_in`

Order along the supply path: terminal (`VIN_TERM`), fuse, P-FET (`VIN_RAW`), TVS. The TVS sits **behind** the P-FET.
With reversed polarity the P-FET blocks, so the TVS (which is forward-biased in reverse) does
not pull current through the fuse.

| Ref | Part | Value | Notes |
|-----|------|-------|-------|
| `J1` | screw terminal, 5.08 mm, 2 pole | VIN, GND | Phoenix MKDS-1,5-2-5.08 footprint in KiCad |
| `F1` | fuse, 1206 | 8 A slow-blow, 63 V DC | Schurter 3413.0327 class, see [components.md](components.md) |
| `Q1` | DMP4013LFG (P-FET) | 40 V, 13 mOhm at -10 V | source towards `VIN`, drain towards `VIN_RAW`. Footprint `Diodes_PowerDI3333-8`: pads 1 to 3 source, 4 gate, 5 drain (large pad), checked. The symbol is `DMP3013SFV`, only the pin layout is used |
| `R1` | resistor | 47 kOhm | gate to GND |
| `D2` | Zener diode | 12 V | from gate (anode) to source (cathode): limits Vgs to -12 V |
| `D1` | TVS SMBJ28A | 28 V standoff | `VIN` to GND, after `Q1` |
| `C1` | capacitor | 4.7 uF, 100 V, X7R | at `VIN`, near the buck converter |
| `C2` | Panasonic EEE-FK1J101P | 100 uF, 63 V, electrolytic | bulk, at `VIN`, ripple current needs a decision, see [components.md](components.md) |

Check: Zener current at 24 V is (24 - 12) / 47 kOhm = 0.26 mA. At 10.7 V input the Zener is
off and Vgs = -10.7 V, which is inside the 13 mOhm specification.

`PWR_FLAG` on `VIN_RAW` and `GND` for the electrical rules check.

## `supply`

### 3.3 V buck (LMR36006, 1 MHz, 3.3 V)

Component values from the datasheet table "Typical external component values", 3.3 V at 1 MHz.

| Ref | Part | Value | Notes |
|-----|------|-------|-------|
| `U1` | LMR36006BRNXR | VQFN-HR 12 | symbol `rgbww:LMR36006`, footprint `rgbww:VQFN-HR-12_2x3mm_P0.5mm_TI-RNX0012B` (project library `hardware/lib/`) |
| `L1` | inductor, Bourns SRN4018-6R8M | 6.8 uH, Isat at least 1.2 A | footprint `Inductor_SMD:L_Bourns-SRN4018`, check Isat in the datasheet |
| `C3` | capacitor | 4.7 uF, 100 V, X7R | input, close to `VIN` pins 2 and 10 |
| `C4`, `C5` | capacitor | 220 nF, 100 V, X7R | input high-frequency, one at each `VIN` pin |
| `C6` | capacitor | 100 nF | `BOOT` to `SW` |
| `C7` | capacitor | 1 uF | `VCC` to GND |
| `C8`, `C9` | capacitor | 22 uF, 10 V, X7R, 1206 | output, check DC bias, see [components.md](components.md) |
| `R3` | resistor | 100 kOhm | feedback, top (`+3V3` to `FB`) |
| `R4` | resistor | 43.2 kOhm | feedback, bottom (`FB` to GND) |
| `C10` | capacitor | 20 pF | feed-forward across `R3` |
| `R5` | resistor | 160 kOhm | enable divider, top (`VIN` to `EN_BUCK`) |
| `R6` | resistor | 24.9 kOhm | enable divider, bottom (`EN_BUCK` to GND) |

Pin connections of `U1` (datasheet, RNX package): 1 and 11 `PGND`, 2 and 10 `VIN`, 3 `NC` tied to `SW`,
4 `BOOT`, 5 `VCC`, 6 `AGND`, 7 `FB`, 8 `PG` (unconnected), 9 `EN`, 12 `SW`.

Checks:

- Output voltage: 1 V x (1 + 100 / 43.2) = 3.31 V.
- Enable: on at 1.231 V x (1 + 160 / 24.9) = 9.14 V typical (8.6 V to 9.7 V over the tolerance),
  hysteresis 110 mV x 7.43 = 0.8 V. At the maximum supply, `EN_BUCK` is 26.4 V x 24.9 / 184.9 = 3.6 V.
- `PG` stays unconnected. It can drive a GPIO later.

### Output capacitors on the 3.3 V rail

`C11`: 22 uF and `C12`: 100 nF at the module, as a local reservoir for Wi-Fi transmit bursts.

### Gate rail `VG`

| Ref | Part | Value | Notes |
|-----|------|-------|-------|
| `D3` | Zener diode | 9.1 V | base reference |
| `R7` | resistor | 2.7 kOhm, 0805 | `VIN` to the base of `Q2` and the Zener |
| `Q2` | BC846B (SOT-23, Vceo 65 V) | emitter follower | collector `VIN`, base to `D3`, emitter `VG` |
| `C13` | capacitor | 10 uF, 16 V | `VG` to GND |

Checks:

- `VG` = 9.1 V - 0.65 V (Vbe) = about 8.4 V.
- Bias: at 10.7 V input, (10.7 - 9.1) / 2.7 kOhm = 0.59 mA, enough for the Zener and the base current
  (2.5 mA load / hFE).
- At 24 V input: (24 - 9.1) / 2.7 kOhm = 5.5 mA, Zener loss 50 mW, resistor loss 82 mW. Use an 0805 (0.25 W).
- Transistor loss at 24 V: (24 - 8.4) V x 2.5 mA = 39 mW.
- Vceo of `Q2` is 65 V (BC846B instead of BC847B, 45 V), so the clamp voltage of the TVS `D1` (about 45 V at peak pulse current) stays inside the rating.
- Add a small series resistor (about 10 Ohm) in the base if the follower oscillates with the 10 uF load. No footprint is reserved for it yet, add one when the PCB is laid out.

## `mcu`

| Ref | Part | Value | Notes |
|-----|------|-------|-------|
| `U5` | ESP32-C6-MINI-1-N4 | | KiCad symbol and footprint `RF_Module:ESP32-C6-MINI-1` exist |
| `R30` | resistor | 10 kOhm | `EN` pull-up to `+3V3` |
| `C20` | capacitor | 1 uF | `EN` to GND (reset delay) |
| `SW1` | tactile switch, 4.5 x 4.5 mm | RESET | `EN` to GND |
| `SW2` | tactile switch, 4.5 x 4.5 mm | BOOT | `GPIO9` to GND |
| `SW3` | DIP switch CTS 218-6LPSRF | 6 positions | symbol `Switch:SW_DIP_x06`, footprint `rgbww:SW_DIP_SPSTx06_...`; pins 7 to 12 to GND, pins 1 to 5 (via the facing pins) to `DIP1..DIP5`, DIP6 unconnected |
| `R31` | resistor | 470 Ohm | GPIO23 to the LED |
| `D5` | LED, yellow, 0603 | Wurth WL-SMCW 150060YS75000 | anode towards the resistor, cathode to GND |

Module pins (datasheet pin table): `3V3` pin 3, `GND` pins 1, 2, 11, 14, 36 to 53, `EN` pin 8, `IO0` pin 12,
`IO1` pin 13, `IO2` pin 5, `IO3` pin 6, `IO14` pin 19, `IO12` pin 17, `IO13` pin 18, `IO9` pin 23,
`IO18` to `IO22` pins 24 to 28, `IO23` pin 29. Pin numbers in KiCad come from the symbol.

GPIO assignment (see [hardware.md](hardware.md)):

| GPIO | Net |
|------|-----|
| 0, 1, 2, 3, 14 | `PWM1..PWM5` |
| 18, 19, 20, 21, 22 | `DIP1..DIP5` |
| 23 | status LED |
| 9 | BOOT button |
| 12, 13 | `USB_DN`, `USB_DP` |

LED current: (3.3 V - 2.0 V) / 470 Ohm = 2.8 mA.

## `usb`

| Ref | Part | Value | Notes |
|-----|------|-------|-------|
| `J3` | GCT USB4105-GF-A | | symbol `Connector:USB_C_Receptacle_USB2.0_16P`, footprint `Connector_USB:USB_C_Receptacle_GCT_USB4105-xx-A_16P_TopMnt_Horizontal` |
| `U6` | USBLC6-2SC6 | | `USB_DP`, `USB_DN` and `VBUS` |
| `R41`, `R42` | resistor | 5.1 kOhm | `CC1` and `CC2` to GND |

Connections: `A6` and `B6` to `USB_DP`, `A7` and `B7` to `USB_DN`, `A5` through `R41` and `B5` through `R42`
to GND, `A1`, `A12`, `B1`, `B12` and `SH` to GND, `A4`, `A9`, `B4`, `B9` to `VBUS`, `A8` and `B8` unconnected.
`VBUS` goes only to the ESD device. It does not power the board (decision).

## `outputs`

Three UCC27524D drivers (SOIC-8) give six outputs, five are used.

| Driver | Channel A | Channel B |
|--------|-----------|-----------|
| `U2` | `PWM1` to `GATE1` (CH1, R) | `PWM2` to `GATE2` (CH2, G) |
| `U3` | `PWM3` to `GATE3` (CH3, B) | `PWM4` to `GATE4` (CH4, W) |
| `U4` | `PWM5` to `GATE5` (CH5, C) | `INB` tied to GND, `OUTB` unconnected |

UCC27524D pins: 1 `ENA`, 2 `INA`, 3 `GND`, 4 `INB`, 5 `OUTB`, 6 `VDD`, 7 `OUTA`, 8 `ENB`. `ENA` and `ENB` stay
unconnected (internal pull-up). `VDD` is `VG`.

| Ref | Part | Value | Notes |
|-----|------|-------|-------|
| `C14..C16` | capacitor | 100 nF | `VG` to GND, directly at each driver |
| `C17..C19` | capacitor | 1 uF | `VG` to GND, next to each driver |
| `R13..R17` | resistor | 10 kOhm | `PWM1..PWM5` to GND (pull-down at the driver input) |
| `R18..R22` | resistor | 10 Ohm | gate series resistor, `OUTx` to `GATEx` |
| `Q3..Q7` | DMTH6005LK3-13 | 60 V, 5.6 mOhm at 10 V | gate `GATEx`, drain `CHx`, source GND |
| `J2` | screw terminal, 5.08 mm, 6 pole | `+V`, `CH1..CH5` | `+V` is `VIN` |
| `C21..C23` | capacitor | 4.7 uF, 100 V, X7R, 1210 | `VIN` to GND, next to `J2` and the FETs; they take the fast PWM current edges so that the bulk capacitor `C2` sees less ripple |

Footprint of `Q3..Q7`: `Package_TO_SOT_SMD:TO-252-2` (gate pad 1, drain tab, source pad 3), check against the
Diodes drawing. A copper pour under the drain tab (with thermal vias) carries the heat, see the thermal figures
in [components.md](components.md).

Unused driver: `INB` of `U4` to GND, `OUTB` open.

## Library items that are missing

| Item | Needed | Action |
|------|--------|--------|
| `LMR36006` symbol and footprint | VQFN-HR 12, 2 x 3 mm, RNX0012B | **done**, in the project library `hardware/lib/` (see below) |
| NMOS with pin order G, D, S | TO-252 pin numbers | use `Device:Q_NMOS` and set the pin mapping by hand, or draw a variant |
| DIP switch footprint, half pitch, 6 positions | CTS 218, 1.27 mm pitch | **done**, `rgbww:SW_DIP_SPSTx06_Slide_CTS-218-6LP_GullWing_P1.27mm` (see below) |
| Inductor 6.8 uH footprint | depends on the chosen inductor | choose the inductor first |

## Project library

`hardware/lib/rgbww.kicad_sym` and `hardware/lib/rgbww.pretty/` hold the parts that KiCad does not ship.
The library tables `hardware/sym-lib-table` and `hardware/fp-lib-table` register them as `rgbww`
(they take effect once the KiCad project file sits next to them in `hardware/`).

- **`LMR36006` symbol:** 12 pins, grouped as inputs on the left (`VIN` pins 2 and 10, `EN`, `PG`), switching and
  feedback on the right (`SW`, `BOOT`, `NC`, `FB`, `VCC`) and grounds at the bottom (`PGND` 1 and 11, `AGND`).
  `NC` (pin 3) must be wired to `SW` on the board, as the TI datasheet asks.
- **`VQFN-HR-12_2x3mm_P0.5mm_TI-RNX0012B` footprint:** pad positions and sizes follow the "Example board
  layout" for package RNX0012B in the TI datasheet. They were compared with the Ultra Librarian download
  (`ul_LMR36006BRNXR`, KiCad v6 format): all 12 pads match. Pad 12 is the long `SW` pad in the middle.
- **Origin:** the files in the repository are written from the TI land pattern, not copied from the download.
  The Ultra Librarian terms of use were not checked for redistribution, so the original download stays outside
  the repository.
- Both files were loaded with `kicad-cli` (KiCad 10) without errors. The footprint still needs a visual check
  in the KiCad footprint editor and a 3D model if you want one.

- **DIP switch footprint:** `SW_DIP_SPSTx06_Slide_CTS-218-6LP_GullWing_P1.27mm`, written from the land pattern in the
  CTS datasheet (pad 0.51 x 0.76 mm, 1.27 mm pitch, 8.89 mm from outer pad edge to outer pad edge). Use it with the
  KiCad symbol `Switch:SW_DIP_x06`, whose pins 1 to 6 face pins 12 to 7. Loaded with `kicad-cli` without errors.
  The pin numbering of the real part is to be confirmed on the first board.

## Next steps

1. Check the SRN4018-6R8M datasheet (Isat) and the ceramic capacitors' DC bias; decide the ripple strategy for `C2`.
2. **Done:** KiCad project and all five sheets generated, ERC without messages.
3. **Done:** sheets tidied, content checked (ERC clean, nets compared with this plan, `Q1` pad mapping checked). Start the PCB.
4. Prototype: measure the ripple on `VIN` and the temperature of `C2` at full current.
5. Update the GPIO tables if the schematic changes them (`firmware/components/rgbww_core/Kconfig`).
