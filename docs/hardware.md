# Hardware design

Starting point for the KiCad schematic. All part numbers are **candidates**: every
value below still has to be checked against the current datasheet before it is
placed in the schematic.

## Decisions

| Topic | Decision |
|-------|----------|
| Module | ESP32-C6-MINI-1, 4 MB flash (`-N4`), on-board antenna |
| LED connection | Common anode, 5 low-side N-channel MOSFETs |
| Input connector | Screw terminal, 2 poles (VIN, GND), 5.08 mm pitch, rated for 6 A or more |
| Output connector | Screw terminals, 6 poles: common `+V` and channels 1 to 5 |
| DIP switch | 6 positions, 5 used (2 protocol, 3 mode), 1 spare |
| Programming | USB-C on the board (data only), BOOT and RESET buttons |
| Status | One status LED on a GPIO |
| USB power | USB is data only. VBUS does not power the board, so flashing needs VIN. |

Not decided yet: board size and enclosure.

## Block diagram

```text
VIN 12 V / 24 V --[fuse]--[reverse-polarity P-FET]--+-- TVS
                                                |
                                +---------------+---------------+
                                |                               |
                          buck 3.3 V                    +V terminal (to strips)
                                |
                          ESP32-C6-MINI-1 --GPIO--> 5 x gate driver network --> 5 x N-FET --> CH1..CH5 terminals
                                |
              DIP switch, BOOT/RESET, status LED, USB-C (D+/D-)
```

## Power input

- **Supply voltage:** 12 V or 24 V nominal (about 10.8 V to 26.4 V including tolerance). 5 V is not
  supported, see the undervoltage lockout below.
- **Current budget:** 6 A total, so 72 W at 12 V and 144 W at 24 V.
- **Fuse:** a fuse rated for 24 V DC or more, with a rating above 6 A so that normal
  operation does not stress it (about 8 A, slow-blow). Check the DC voltage rating
  and the hold current at the board's operating temperature. With no current
  measurement, the fuse is the only protection against a short circuit.
- **Reverse polarity:** P-channel MOSFET in the positive rail, gate pulled to GND
  through a resistor and limited by a Zener diode (gate-source voltage must stay
  inside the FET's limit at 24 V). Requirements: Vds of 40 V or more, Rds(on)
  of about 15 mOhm or less at Vgs = -10 V. At 6 A that is around 0.5 W. A Schottky
  diode is not suitable: at 6 A it would dissipate roughly 3 W.
- **TVS diode:** unidirectional, standoff voltage at least 28 V (e.g. SMBJ28A class).
  Its clamping voltage is about 45 V, so every part behind it must withstand that.
  This drives the choice of the buck converter below.
- **Bulk capacitance:** low-ESR electrolytic or polymer plus ceramics at the input,
  rated for at least 63 V (the TVS clamps at up to 45.4 V).

## 3.3 V supply

- Load: ESP32-C6 with radio. Plan for 500 mA peak (module, LEDs, USB circuitry).
- The buck converter must accept the TVS clamping voltage (about 45 V) at its input
  without damage. A part limited to 28 V is **not** sufficient.
- Candidates to check: TI LMR36006 (60 V, 600 mA) or a similar 60 V part. Verify
  minimum input voltage (must work from about 10 V), output current and the inductor and
  capacitor values from the datasheet.
- Add a small bulk capacitor near the module (22 uF or more) for Wi-Fi transmit bursts.

## Undervoltage lockout

The board must stay off if the supply is too low (for example someone connects 5 V). With a
gate voltage below about 8 V the output FETs are only partly on and can overheat at 6 A.

- Resistor divider from VIN to the enable pin of the buck converter, switching on at about 9 V
  (with hysteresis if the part provides it). Below that the 3.3 V rail, and with it the ESP32
  and the gate drivers, stay off.
- The UVLO of the gate driver is a second barrier, not the first.

## Output stage (5 channels)

Each channel: GPIO -> gate driver input (pull-down at the input, about 10 kOhm, so the output
stays off while the ESP32 boots) -> series resistor (about 10 Ohm) -> gate of the low-side N-FET;
drain to the channel terminal.

N-FET requirements:

- Vds of at least 60 V: the TVS clamps up to 45.4 V, and a 40 V part would be exceeded (see
  [components.md](components.md)). Strip wiring spikes add to that.
- Rds(on) of 30 mOhm or less (chosen part: DMTH6005LK3-13, at most 7.2 mOhm at 6 V and 5.6 mOhm at 10 V; the gate sees about 8.5 V). The gate is driven by a
  driver stage from a regulated gate rail `VG` (about 8.5 V), not directly from the ESP32,
  because no suitable 40 V power FET with 3.3 V specification exists (see [components.md](components.md)).
- Power package with a thermal pad (DPAK, PowerPAK or similar), not SOT-23.
- Loss at 6 A with 20 mOhm is I^2 R = 0.72 W for one channel. Since the total is
  limited to 6 A, the worst case for the whole board stays near that value.

PWM: 4 kHz and 12 bit as a starting point (see `firmware/components/rgbww_core/Kconfig`).
Check flicker and audible noise against the chosen strip.

Optional per channel: a small TVS or clamp at the terminal for inductive spikes.
Decide after a first prototype.

## PCB hints

- 6 A on an outer 1 oz layer needs about 3.6 mm trace width for a 10 K rise
  (IPC-2221 estimate). Use copper pours, and consider 2 oz copper.
- Keep the high-current loops (VIN, FETs, terminals) short and away from the antenna.
- Keep the area around the module antenna free of copper, as required by the module
  datasheet.
- Screw terminal pitch 5.08 mm. Check clearance and creepage for 24 V (not critical,
  but keep generous spacing).

## DIP switch, buttons, status LED, USB

- DIP: switches to GND, internal pull-ups in the ESP32 (closed = 1). Coding is
  described in `firmware/README.md`.
- BOOT button on GPIO9 (strapping pin) and RESET button on EN with an RC network.
- USB-C receptacle with 5.1 kOhm resistors on both CC pins and an ESD protection
  device on D+/D- (e.g. USBLC6-2SC6 class). D+/D- go to GPIO13/GPIO12 (USB serial/JTAG).
- Status LED: yellow (Wurth WL-SMCW 0603, Vf about 2 V), series resistor of about 470 Ohm on GPIO23.
  Green and blue do not work: 3.3 V is too low for them.

## Proposed GPIO assignment

Checked against the ESP32-C6-MINI-1 datasheet v1.5 (pin table, section 3). GPIO4, 5, 8, 9 and 15 are
strapping pins and are avoided for the DIP switch. GPIO10 and GPIO11 are **not** exposed on the
module, so they cannot be used.

| Function | GPIO |
|----------|------|
| PWM channel 1..5 (R, G, B, W, C) | 0, 1, 2, 3, 14 |
| DIP1..DIP5 | 18, 19, 20, 21, 22 |
| Status LED | 23 |
| BOOT button | 9 |
| USB D- / D+ | 12 / 13 |

The firmware defaults in `rgbww_core/Kconfig` follow this table. Update both when
the schematic changes.

## Open points

- Undervoltage lockout threshold (about 9 V) and divider values, see below.
- Gate rail `VG`: component values of the regulator (Zener plus NPN follower or small LDO),
  see [components.md](components.md).
- Final choice of every part (check datasheets, availability, price). Research results
  are in [components.md](components.md).
- Board size and enclosure.
- Per-channel output clamp: needed or not.
- Software power limit: without current measurement the firmware can only enforce
  a configured limit, it cannot measure the real strip current.
