# Component research

Candidate parts for the schematic. The figures come from web search results
(manufacturer pages and distributor listings, no full datasheet read-through).
**Check every value against the current manufacturer datasheet before using a part.**

Status: `found` = figures seen in a listing, `open` = no suitable part found yet.

## Summary

| Function | Candidate | Status |
|----------|-----------|--------|
| 3.3 V buck | TI LMR36006 | found |
| Reverse-polarity P-FET | Diodes DMP4013LFG (or the `Q` automotive variant) | found, check datasheet revision |
| Output N-FET | Diodes DMTH4007LK3 with gate driver (e.g. UCC27524 class) | found, driver not yet checked |
| Fuse | Schurter 3413.0327 (8 A, 1206, slow-blow) or Littelfuse 0458008 | found, check time-lag class |
| Screw terminals | Molex 39544 (5.08 mm) or Phoenix Contact MKKDSNH 1.5 | found |
| TVS diode | SMBJ28A class | not researched |
| USB ESD | USBLC6-2SC6 class | not researched |
| Module | ESP32-C6-MINI-1-N4 | pin table not checked |

## 3.3 V buck: TI LMR36006

- Input range 4.2 V to 60 V (recommended operating), transients up to 66 V, output current up to 0.6 A,
  output 1 V to 57 V ([TI product page](https://www.ti.com/product/lmr36006),
  [datasheet SNVSB48C](https://ti.com/lit/pdf/snvsb48)).
- Input range covers the 12 V / 24 V supply (about 10.8 V to 26.4 V) and survives the TVS clamping voltage (about 45 V).
  Use the enable pin with a divider as undervoltage lockout (on at about 9 V).
- The standard part uses an adjustable output with a 1 V feedback reference
  ([electrical characteristics](https://ti.com/document-viewer/lit/html/SNVSB48C/electrical-characteristics-a-1474342139-electchar)),
  so 3.3 V needs a resistor divider. The automotive `-Q1` variant lists a fixed 3.3 V option
  ([LMR36006-Q1](https://www.ti.com/lit/gpn/lmr36006-q1)). A fixed-3.3 V ordering code for the non-Q part was not confirmed.
- 600 mA is close to the 500 mA budget. Look at a higher-current member of the same family if
  the real measured peak (Wi-Fi transmit) is high.

## Reverse-polarity P-FET: Diodes DMP4013LFG

- 40 V P-channel, gate-source limit +-20 V, 13 mOhm max at Vgs = -10 V, 18 mOhm max at Vgs = -4.5 V,
  -10.3 A at Ta = 25 C, PowerDI3333-8
  ([Diodes product page](https://diodes.com/part/view/DMP4013LFGQ)).
- Loss at 6 A: about 0.47 W at 13 mOhm (gate clamped to about -10 V, the same at 12 V and 24 V).
  The PowerDI3333 needs a generous copper area for the drain.
- The gate must be clamped (Zener, about 10 to 12 V), because 24 V exceeds the +-20 V limit.
- One copy of the datasheet is marked "Advance Information": use the current revision from Diodes.
- Alternative with lower resistance: DMP4006SPSW (5.2 mOhm at 10 V, package not checked).

## Output N-FET: use a gate driver stage

Requirement from [hardware.md](hardware.md): 40 V, low Rds(on) at 6 A, power package.

**Result of the search:** no 40 V power-package N-FET with Rds(on) specified at 2.5 V or 3.3 V was found.

- Vishay's 2.5 V-rated PowerPAK part SiR5234DP is only a 23 V device
  ([datasheet](https://www.vishay.com/docs/61889/sir5234dp.pdf)).
- Vishay's 40 V parts are specified at 10 V and 4.5 V. The newest 40 V Gen IV family is aimed at
  the opposite goal: a minimum threshold above 2.5 V against false triggering
  ([Power Electronics News](https://www.powerelectronicsnews.com/vishay-launches-40-v-trenchfet-gen-iv-mosfets/)).
- Nexperia 40 V logic-level parts (e.g. BUK9M3R3-40H, BUK9Y6R5-40H, PSMN3R2-40YLD) are optimised
  for 4.5 V gate drive, not 3.3 V ([Nexperia](https://www.nexperia.com/pip/BUK9M3R3-40H)).
- Diodes DMTH4007LK3 (TO-252): 7.3 mOhm at 10 V, 9.8 mOhm at 4.5 V, but maximum gate threshold 3 V.
  Not guaranteed on at 3.3 V ([Diodes](https://www.diodes.com/part/view/DMTH4007LK3)).

**Decision: do not drive the FET gates directly from the ESP32.** Drive them with a gate-driver
stage from a gate rail `VG` derived from VIN.

- `VG` is a regulated gate rail of about 8.5 V, derived from VIN (after the reverse-polarity FET).
  VIN is at least about 10.7 V (12 V minus 10 % minus the FET drop) and up to 26.4 V.
  A plain resistor plus Zener from VIN is **not** a good choice: at 24 V it would burn much more power
  than the load needs, because it has to be sized for the 10.7 V case. Use a Zener-referenced NPN
  emitter follower (for example 9.1 V Zener, `VG` about 8.4 V) or a small high-voltage LDO.
  Load on `VG`: about 2.5 mA (see the driver check below).
- With 8.4 V at the gate, FETs specified at 4.5 V and 10 V work: DMTH4007LK3 guarantees at most
  9.8 mOhm (4.5 V value), typically close to 7.3 mOhm. Loss at 6 A: at most 0.35 W.
- Driver options (the 3.3 V GPIO must be a valid input):
  1. **Gate driver IC** with logic inputs that accept 3.3 V and a supply range covering about 10 V,
     for example the TI UCC27524A (dual). Three dual devices cover five channels (one output unused).
     Non-inverting, no firmware change. Checked against the datasheet, see below.
  2. **Discrete inverter per channel**: small logic-level N-FET pulls the gate low, a pull-up
     resistor (about 4.7 kOhm) to `VG` pulls it high. This inverts the signal, so the LEDC
     output must be inverted in firmware (`output_invert`), and a pull-up current flows while the
     channel is off. Cheaper, slower.
- Recommendation: option 1.

### Gate driver check: TI UCC27524A

Source: TI datasheet SLUSBP4C (June 2024), read from the PDF (stored locally in `hardware/datasheets/`, not in the repository)
([TI product page](https://www.ti.com/product/ucc27524a)).

| Item | Value | Verdict |
|------|-------|---------|
| Type | dual low-side driver, 5 A source / 5 A sink, non-inverting inputs | fine |
| Supply VDD | 4.5 V to 18 V (recommended operating conditions) | 8.4 V rail fits |
| Input high threshold | 1.8 / 2.0 / 2.3 V min/typ/max (DGN package) | 3.3 V always reads as high |
| Input low threshold | 0.8 / 1.0 / 1.2 V (DGN package) | 0 V always reads as low |
| Input range | -2 V to 18 V | 3.3 V is fine |
| `INx` floating | output held low, internal pull-down about 120 kOhm | safe at power-up, keep the external 10 kOhm anyway |
| `ENx` floating | channel enabled, internal pull-up about 200 kOhm | leave `ENx` open or tie high |
| VDD UVLO | rising 3.8 / 4.1 / 4.4 V, falling 3.5 / 3.8 / 4.1 V (DGN) | does **not** replace the undervoltage lockout of the board |
| Rise / fall time | 10 ns / 14 ns max at 1.8 nF load (DGN) | far faster than needed at 4 kHz |
| Propagation delay | 17 ns typ, 27 ns max | irrelevant for PWM at 4 kHz |
| Packages | DGN (HVSSOP-8 with thermal pad), D (SOIC-8) | use SOIC-8 (`D`): easy to solder and inspect |

Pinout (both packages): 1 `ENA`, 2 `INA`, 3 `GND`, 4 `INB`, 5 `OUTB`, 6 `VDD`, 7 `OUTA`, 8 `ENB`.

Open points from the earlier list, now answered:

- **Pull-up/pull-down:** `INx` has an internal pull-down (outputs low when floating), `ENx` an
  internal pull-up (enabled when floating). `ENx` stays unconnected.
- **Non-A part:** not needed. The design uses the UCC27524A, whose range (4.5 V to 18 V) is confirmed.
- **Gate resistor and timing:** with 10 Ohm in series, the peak gate current is about 0.8 A, so the
  gate edge takes tens of nanoseconds. That is negligible at 4 kHz. A larger resistor (22 Ohm) slows
  the edges and reduces ringing and EMI. Start with 10 Ohm and tune on the prototype.
- **Driver power:** gate-charge loss per channel is Qg x VDD x f = 29 nC x 8.4 V x 4 kHz, about 1 mW.
  The quiescent current is below 0.6 mA per device. Total load on `VG`: about 2.5 mA.
- **Decoupling:** per the datasheet, a 0.1 uF ceramic as close as possible to VDD/GND of each driver,
  plus a low-ESR capacitor of about 1 uF in parallel close by.

Alternative named by TI: UCC27624 (up to 30 V VDD). Not needed with an 8.4 V rail.

## Fuse

- Schurter 3413.0327 series: 8 A, 1206, 32 V AC / 63 V DC, slow-blow according to distributor listings
  ([RS listing](https://uk.rs-online.com/web/p/non-resettable-fuses/7032776)).
- Littelfuse 0458008.DR: 8 A, 1206, 32 V AC / 63 V DC; response class unclear in the listing
  ([DigiKey](https://www.digikey.ca/en/products/detail/littelfuse-inc/0458008-DR/1963350)).
- Littelfuse 0469008 (Slo-Blo) is only rated 24 V DC and does not fit a 24 V supply.
- 6 A continuous through an 8 A fuse is 75 % of the rating, which leaves little margin at high
  temperature. Consider a 10 A fuse if one with a 32 V DC or higher rating exists. The traces
  (about 3.6 mm wide) and the terminals handle that current.

## Terminals

- Molex 39544, 5.08 mm, 6 positions, listed as 15 A / 300 V
  ([DigiKey](https://www.digikey.ca/en/products/detail/molex/0395443006/1280708)).
- Phoenix Contact MKKDSNH 1.5/6-5.08, 13.5 A / 630 V
  ([RS listing](https://uk.rs-online.com/web/p/pcb-terminal-blocks/8551212)).
- Both exceed 6 A. Check the wire cross section: 6 A needs at least 0.75 mm2 (AWG 18), 1 mm2 is better.
- The input terminal (2 poles) can be the same family so that the pitch is the same.

## ESP32-C6-MINI-1

- Espressif names MTMS, MTDI, GPIO8, GPIO9 and GPIO15 as strapping pins
  ([DevKitM-1 documentation](https://documentation.espressif.com/esp-dev-kits/en/latest/esp32c6/esp32-c6-devkitm-1/index.html)).
  MTMS and MTDI are GPIO4 and GPIO5. The DIP switch GPIOs (18 to 22) avoid them.
- The pin table of the module was **not** retrieved. Check which of GPIO 0 to 3, 10, 12, 13 and 18 to 23
  are exposed on the module in the
  [ESP32-C6-MINI-1 datasheet](https://documentation.espressif.com/esp32-c6-mini-1_mini-1u_datasheet_en.html), section "Pin Definitions".

## Still to research

- TVS diode (SMBJ28A class): clamping voltage and package.
- USB-C receptacle and ESD device.
- Inductor and capacitors for the LMR36006 (from the datasheet design procedure).
- Status LED, DIP switch (6 positions, SMD or through hole), tactile buttons.
