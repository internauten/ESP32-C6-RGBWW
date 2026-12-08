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
| Output N-FET | none yet | **open**, see below |
| Fuse | Schurter 3413.0327 (8 A, 1206, slow-blow) or Littelfuse 0458008 | found, check time-lag class |
| Screw terminals | Molex 39544 (5.08 mm) or Phoenix Contact MKKDSNH 1.5 | found |
| TVS diode | SMBJ28A class | not researched |
| USB ESD | USBLC6-2SC6 class | not researched |
| Module | ESP32-C6-MINI-1-N4 | pin table not checked |

## 3.3 V buck: TI LMR36006

- Input range 4.2 V to 60 V (recommended operating), transients up to 66 V, output current up to 0.6 A,
  output 1 V to 57 V ([TI product page](https://www.ti.com/product/lmr36006),
  [datasheet SNVSB48C](https://ti.com/lit/pdf/snvsb48)).
- Works from 5 V input (minus the drop of the reverse-polarity FET) and survives the TVS clamping voltage (about 45 V).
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
- Loss at 6 A: about 0.47 W at 13 mOhm (24 V input, gate clamped to about -10 V) and about 0.65 W at 18 mOhm
  (5 V input). The PowerDI3333 needs a generous copper area for the drain.
- The gate must be clamped (Zener, about 10 to 12 V), because 24 V exceeds the +-20 V limit.
- One copy of the datasheet is marked "Advance Information": use the current revision from Diodes.
- Alternative with lower resistance: DMP4006SPSW (5.2 mOhm at 10 V, package not checked).

## Output N-FET: no suitable part found yet

Requirement from [hardware.md](hardware.md): 40 V, fully on at 3.3 V gate drive, power package.

- **Diodes DMTH4007LK3 (TO-252) does not fit as a direct 3.3 V drive.** It has 7.3 mOhm at 10 V and
  9.8 mOhm at 4.5 V, but the maximum gate threshold is 3 V
  ([Diodes product page](https://www.diodes.com/part/view/DMTH4007LK3)). At 3.3 V it is not guaranteed to be on.
- Most 40 V logic-level parts are only specified at 4.5 V or 10 V. Parts specified at 2.5 V are
  rare in this voltage class. The search found no 40 V power-package part with Rds(on) at 2.5 V.
- Other results (not checked in detail): onsemi FDD9407L-F085 (logic level, listed as obsolete),
  Diodes DMN4030LK3 (30 mOhm at 10 V only).

Options:

1. **Find a FET with Rds(on) specified at 2.5 V or 3.3 V.** Filter the parametric tables of
   Vishay, Nexperia, Infineon and onsemi: Vds 40 V, Vgs(th) max 1.5 V or lower, Rds(on) at 2.5 V, DPAK or PowerPAK.
2. **Add a gate driver stage** (about 5 V gate drive, e.g. a buffer or a small driver per channel),
   then use any 4.5 V-specified 40 V FET such as the DMTH4007LK3. A 5 V rail is a problem when VIN
   is 5 V: a buck converter cannot make 5 V from 5 V. Gate drive would need a boost or charge pump.
3. **Use a lower Vds** (30 V class, more common at 2.5 V) and add a clamp. Only acceptable if the
   supply never exceeds about 24 V plus margin. This is not recommended because of spikes.

Recommendation: try option 1 first. This is the main open item for the schematic.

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
