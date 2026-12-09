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
| Output N-FET | **Diodes DMTH6005LK3-13** (60 V, TO-252), available at digikey.ch, with gate driver UCC27524A | chosen, datasheet DS38211 Rev. 3-2 checked |
| Fuse | Schurter 3413.0327 (8 A, 1206, slow-blow) or Littelfuse 0458008 | found, check time-lag class |
| Screw terminals | Molex 39544 (5.08 mm) or Phoenix Contact MKKDSNH 1.5 | found |
| TVS diode | SMBJ28A (600 W, DO-214AA) | found, check manufacturer datasheet |
| USB ESD | ST USBLC6-2SC6 | found |
| USB-C receptacle | **GCT USB4105-GF-A** (DigiKey 2073-USB4105-GF-ACT-ND, cut tape) | chosen, specification Rev. A3 checked, KiCad footprint exists |
| DIP switch | **CTS 218-6LPSRF** (DigiKey 119-218-6LPSRFCT-ND), 6 position, SMD, 1.27 mm | chosen, datasheet 218 Rev. F checked |
| Tactile switch | Wurth WS-TASV 4.5 x 4.5 mm or E-Switch TL3305 | found |
| Status LED | **yellow** 0603, Wurth WL-SMCW 150060YS75000 | chosen |
| Gate rail `VG` | NPN follower + 9.1 V Zener, or small LDO | generic parts, not researched |
| Module | ESP32-C6-MINI-1-N4 | pin table checked |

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

Datasheet details (SNVSB48C, read from the PDF):

- **Variants:** the 1 MHz part is LMR36006B, the 2.1 MHz part is LMR36006C, both adjustable output,
  PFM mode. Suffix `RNXR` = 3000 pieces, `RNXT` = 250 pieces (tape and reel). The datasheet lists no fixed
  3.3 V ordering code for the non-automotive part, so use the adjustable output with a divider.
- **Package:** VQFN-HR 2 mm x 3 mm, 12 pins, leadless (HotRod). **It cannot be hand-soldered.** It needs
  reflow or a PCB assembly service. This matters for prototypes.
- **Design 1 in the datasheet** is a 12 V to 24 V input, 3.3 V, 0 A to 0.6 A converter with
  the LMR36006B: RFBT = 100 kOhm, RFBB = 43.2 kOhm (the table in section 9 lists 43.3 kOhm for the
  detailed example), 10 uH inductor (45 mOhm), 1 x 15 uF output capacitor.
- **Typical component table, 3.3 V, 1 MHz:** L = 6.8 uH, output capacitor 2 x 15 uF (minimum 1 x 15 uF),
  input 4.7 uF + 2 x 220 nF (the 220 nF at 100 V rating, X7R), CFF = 20 pF.
- **Inductor saturation current:** at least the high-side current limit, typically 1 A (0.8 to 1.2 A), so
  choose 1.2 A or more.
- **Enable divider (undervoltage lockout):** the enable pin turns the output on at 1.157 V min / 1.231 V typ /
  1.3 V max (rising) with 110 mV hysteresis, and may be connected directly to VIN (do not float).
  For about 9 V: RENtop = 160 kOhm, RENbottom = 24.9 kOhm gives 9.1 V typical (8.6 V to 9.7 V over the
  tolerance), switching off about 0.8 V lower. This is below the minimum supply of 10.7 V.
- **Power-good pin** exists. It can drive an ESP32 input for monitoring, optional.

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
- With 8.4 V at the gate, FETs specified at 4.5 V and 10 V work. The 60 V choice is described in
  the next section (DMTH6010LK3: at most 12 mOhm at 4.5 V, loss at 6 A at most 0.43 W).
- Driver options (the 3.3 V GPIO must be a valid input):
  1. **Gate driver IC** with logic inputs that accept 3.3 V and a supply range covering about 10 V,
     for example the TI UCC27524A (dual). Three dual devices cover five channels (one output unused).
     Non-inverting, no firmware change. Checked against the datasheet, see below.
  2. **Discrete inverter per channel**: small logic-level N-FET pulls the gate low, a pull-up
     resistor (about 4.7 kOhm) to `VG` pulls it high. This inverts the signal, so the LEDC
     output must be inverted in firmware (`output_invert`), and a pull-up current flows while the
     channel is off. Cheaper, slower.
- Recommendation: option 1.

### 60 V output FET

The TVS clamp (45.4 V) rules out 40 V parts, see the TVS section. Candidates found by search
(figures from listings, check the datasheets):

| Part | Vds | Rds(on) max | Package | Notes |
|------|-----|-------------|---------|-------|
| Diodes DMTH6010LK3 | 60 V | 8 mOhm at 10 V, 12 mOhm at 4.5 V | TO-252 | Id 70 A (Tc), max Vgs(th) 3 V. DigiKey: out of stock, lead time about 40 weeks ([DigiKey](https://www.digikey.ca/en/products/detail/diodes-incorporated/DMTH6010LK3-13/5699732), [Diodes](https://www.diodes.com/part/view/DMTH6010LK3)) |
| Diodes DMTH6005LK3Q | 60 V | 5.6 mOhm at 10 V, 10 mOhm at 4.5 V | TO-252 | AEC-Q101 automotive variant, 90 A ([Diodes](https://www.diodes.com/part/view/DMTH6005LK3Q)) |
| Nexperia PSMN4R1-60YL | 60 V | 4.1 mOhm (test voltage not checked) | LFPAK56 | logic level ([Nexperia](https://www.nexperia.com/product/PSMN4R1-60YL)) |

- **Availability (DigiKey listings, cached pages, check live):**
  - DMTH6010LK3-13: out of stock, lead time about 40 weeks.
  - DMTH6005LK3Q-13 (automotive): out of stock in the Canadian listing, 40 weeks in the Australian one,
    2,002 pieces in the Japanese one ([DigiKey CA](https://www.digikey.ca/en/products/detail/diodes-incorporated/DMTH6005LK3Q-13/6187360)).
  - **DMTH6005LK3-13** (same part without the automotive qualification, 60 V, 90 A, TO-252-3): DigiKey Canada
    suggests it as the in-stock substitute, with about 19,600 pieces listed
    ([DigiKey](https://www.digikey.ca/en/products/detail/diodes-incorporated/DMTH6005LK3-13/6010153)).
  - Nexperia PSMN4R1-60YL and PSMN5R6-60YL (LFPAK56) are listed as in production. No stock figures found.
- **Choice (decided):** **Diodes DMTH6005LK3-13** (non-Q), confirmed available at digikey.ch.
  Datasheet DS38211 Rev. 3-2 (read from the PDF, stored locally in `hardware/datasheets/`):

  | Item | Value |
  |------|-------|
  | Vds / Vgs max | 60 V / +-20 V |
  | Id | 90 A (Tc = 25 C), limited by the package |
  | Rds(on) | 4.5 mOhm typ, 5.6 mOhm max at Vgs = 10 V (50 A); 5.6 / 7.2 mOhm at 6 V (20 A); 7.9 / 10 mOhm at 4.5 V (12.5 A) |
  | Vgs(th) | 1 V min, 3 V max (250 uA): not suitable for direct 3.3 V drive, as expected |
  | Gate charge Qg | 47.1 nC at 10 V, 23.1 nC at 4.5 V (Qgs 10.2 nC, Qgd 12.5 nC at 10 V) |
  | Ciss / Coss / Crss | 2962 pF / 965 pF / 60 pF |
  | Internal gate resistance | 0.66 Ohm |
  | Thermal | RthJA 38 K/W (1 in2, 2 oz copper pad), RthJC 1.5 K/W, Tj max 175 C |
  | Ordering | DMTH6005LK3-13, 2,500 pieces, tape and reel |

- **At 8.4 V gate drive:** Rds(on) is at most 7.2 mOhm (the 6 V value, so a conservative bound). Loss at 6 A:
  at most 6 A squared x 7.2 mOhm = 0.26 W. Temperature rise on a 1 in2 pad: about 10 K. With less copper,
  plan for a larger pad and thermal vias under the drain tab.
- **Earlier assumptions corrected:** the 10 mOhm at 4.5 V figure of the `Q` variant is confirmed for the
  non-Q part. The Qg is 47 nC at 10 V and 23 nC at 4.5 V (interpolated at 8.4 V: about 40 nC), not 29 nC.
- **Fallback:** Nexperia PSMN5R6-60YL (LFPAK56, different footprint). Not needed unless stock disappears.
- **Pinout (TO-252, top view):** gate pin 1, drain pin 2 and the tab, source pin 3. Check the footprint
  against the datasheet drawing.
- With 8.4 V gate drive the parts above are fully specified (their 4.5 V and 10 V values bracket it).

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
- **Driver power:** gate-charge loss per channel is Qg x VDD x f = 40 nC x 8.4 V x 4 kHz, about 1.3 mW
  (DMTH6005LK3: Qg about 40 nC at 8.4 V, see the 60 V section). The five channels draw about
  5 x 40 nC x 4 kHz = 0.8 mA from `VG`, plus the driver quiescent current. Total still about 2 to 3 mA.
  The quiescent current is below 0.6 mA per device. Total load on `VG`: about 2.5 mA.
- **Decoupling:** per the datasheet, a 0.1 uF ceramic as close as possible to VDD/GND of each driver,
  plus a low-ESR capacitor of about 1 uF in parallel close by.

Alternative named by TI: UCC27624 (up to 30 V VDD). Not needed with an 8.4 V rail.

## Inductor and capacitors of the buck converter

Requirements come from the LMR36006 datasheet (see the buck section): 6.8 uH, saturation current at least the
high-side current limit (1.2 A max), input 4.7 uF + 2 x 220 nF at 100 V, output 2 x 15 uF.

### Inductor L1 (6.8 uH, Isat at least 1.2 A)

| Part | Size | Rating in the listing | Notes |
|------|------|-----------------------|-------|
| **Bourns SRN4018-6R8M** | 4 x 4 x 1.8 mm | 6.8 uH, 1.5 A, 118 mOhm max | [DigiKey](https://www.digikey.com.mx/en/products/detail/bourns-inc/SRN4018-6R8M/3821521). KiCad footprint `Inductor_SMD:L_Bourns-SRN4018` exists. Listing does not say whether 1.5 A is Isat or Irms. |
| Eaton SDCL1V4018-6R8M-R | 4018 | 6.8 uH, 1.5 A, 126 mOhm max, Isat 1.6 A | [DigiKey](https://www.digikey.com.br/en/products/detail/eaton-electronics-division/SDCL1V4018-6R8M-R/14564380). Lead time about 27 weeks. |
| Wurth 744042006 | 1919 | 6.8 uH, Irms 1.5 A, Isat 1.2 A, 100 mOhm max | [DigiKey](https://www.digikey.ca/en/products/detail/würth-elektronik/744042006/1638427). Isat equals the current limit, too little margin. |

- **Choice:** Bourns SRN4018-6R8M (footprint available, common). **Check the datasheet:** the saturation current
  (Isat, 30 % drop) must be at least 1.2 A. If it is lower, take the Eaton part.
- Loss: at 0.6 A load, 0.6 A squared x 0.118 Ohm = 42 mW. Negligible.

### Input capacitors C3, C4, C5 (ceramic, 100 V)

- 4.7 uF, 100 V, X7R, 1210: KEMET C1210C475M1R2C7186 (+-20 %), KYOCERA AVX 12101C475K4Z2A (+-10 %, AEC-Q200)
  ([RS](https://uk.rs-online.com/web/p/mlccs-multilayer-ceramic-capacitors/7696904P)).
- The TDK C3225X7S2A475K200AE has X7S dielectric, not X7R. It works, but its temperature range is smaller.
- 220 nF, 100 V, X7R, 0603 or 0805: any common part. KiCad footprints `C_0603_1608Metric` / `C_0805_2012Metric` exist.
- **Open:** DC bias derating at 24 V. No figures found in the search. Look at the manufacturer's DC bias tool
  and keep at least 2 uF effective.

### Output capacitors C8, C9 (15 uF, 10 V)

- No search result for 15 uF / 10 V. The datasheet table shows 2 x 15 uF as the nominal value and 1 x 15 uF as the minimum.
- **Plan:** two X7R capacitors of 22 uF, 10 V, 1206 (`C_1206_3216Metric`), so that the effective capacitance at
  3.3 V stays above 15 uF in total. **Open:** check the DC bias curve of the chosen part (X7R in this size
  loses a lot at 3.3 V).

### Bulk capacitor C2 (100 uF, 63 V)

- **Panasonic EEE-FK1J101P:** aluminium electrolytic, 100 uF, 63 V, 10 x 10.2 mm SMD, -55 to +105 C, 2000 h life,
  AEC-Q200, ESR about 0.35 Ohm (one listing, the other has a unit error), ripple current about 400 mA at 100 kHz
  ([Panasonic](https://na.industrial.panasonic.com/products/capacitors/lineup/aluminum-electrolytic-capacitors/series/88994/model/89414),
  [element14](https://my.element14.com/panasonic/eeefk1j101p/cap-100-f-63v-radial-smd/dp/9696040)).
  It is an electrolytic, not a polymer part. KiCad footprint `Capacitor_SMD:CP_Elec_10x10` (check the 10.2 mm
  height against `CP_Elec_10x10.5`).
- **Ripple current needs a decision.** The LED current is switched at 4 kHz. If the supply cable is inductive,
  the bulk capacitor carries the pulsed LED current: for a 6 A square wave at 50 % duty the RMS current is
  6 A x sqrt(0.5 x 0.5) = 3 A, much more than 0.4 A. Options:
  1. Use a hybrid polymer or low-ESR capacitor with a ripple current of 1 A or more.
  2. Add several 4.7 uF / 100 V ceramics near the output stage (they take the fast edges), keep one electrolytic
     for the 4 kHz content.
  3. Limit the maximum current in the firmware (power limit) so that the worst case is lower.
  **Decision: option 2.** Panasonic EEE-FK1J101P as `C2` plus three 4.7 uF / 100 V X7R 1210 ceramics (`C21` to `C23`)
  near the output terminal and the output FETs. Measure the supply ripple and the capacitor temperature on the
  prototype with all channels at full current; revisit if the electrolytic gets warm.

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

Source: [ESP32-C6-MINI-1 & MINI-1U datasheet v1.5](https://www.espressif.com/sites/default/files/documentation/esp32-c6-mini-1_datasheet_en.pdf),
section 3 and 4 (read from the PDF).

- **Exposed GPIOs:** 0 to 9, 12 to 15, 16 and 17 (UART0 as `TXD0`/`RXD0`), 18 to 23.
  **GPIO10 and GPIO11 are not exposed.** The earlier proposal used GPIO10 for PWM channel 5; it is now GPIO14.
- **Strapping pins:** MTMS (GPIO4), MTDI (GPIO5), GPIO8, GPIO9 and GPIO15. The DIP switch GPIOs (18 to 22)
  avoid them. GPIO9 is the BOOT button input (default internal pull-up).
- **USB:** `IO12` = USB D-, `IO13` = USB D+.
- **EN:** must not float. Add the usual pull-up with an RC network and the RESET button.
- Other GPIOs carry JTAG or flash-related functions on the module only as alternative functions,
  nothing blocks their use as plain GPIO here: 0, 1 (32 kHz crystal pins, unused), 6, 7 (MTCK, MTDO).

## TVS diode

- SMBJ28A: 600 W (10/1000 us), unidirectional, DO-214AA (SMB). Standoff voltage 28 V, breakdown
  31.1 V to 35.8 V, maximum clamping voltage 45.4 V at about 13 A. Ipp differs slightly between
  manufacturers (13.2 A to 13.8 A)
  ([Diodes](https://diodes.com/part/view/SMBJ28A), [ST](https://www.st.com/en/protections-and-emi-filters/smbj28a.html),
  [Littelfuse via DigiKey](https://www.digikey.com/en/products/detail/littelfuse-inc/SMBJ28A/286002)).
- 28 V standoff is above the highest supply (24 V +10 % = 26.4 V), so it does not conduct in normal use.
- **Conflict with the 40 V output FETs.** The TVS clamps at up to 45.4 V, and an output FET that is
  switched off sees the full rail voltage between drain and source. A 40 V FET (e.g. DMTH4007LK3) can be
  exceeded during a clamped surge. Options:
  1. Use **60 V output FETs** (and check the P-FET: with the FET on, its Vds is about 0 V, so its 40 V rating
     only matters if it is off, which is the reverse-polarity case, where the TVS clamps near -0.7 V).
  2. Use a lower-clamp TVS (SMBJ26A: standoff 26 V, clamp about 42 V). The standoff is then close to the
     26.4 V maximum supply, so leakage rises at the top of the range. Not recommended.
  Recommendation: option 1. Re-check the FET choice (Vds 60 V, still 4.5 V-specified) and the
  gate driver (unchanged). The LMR36006 (66 V transients) and the fuse (63 V DC) are not affected.

## USB: ESD protection and connector

- ST USBLC6-2SC6 (SOT-23-6): 3.5 pF maximum capacitance, clamping 17 V maximum at 5 A (8/20 us), IEC 61000-4-2 level 4
  (15 kV air, 8 kV contact) ([ST](https://www.st.com/en/product/USBLC6-2),
  [datasheet](https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/5338/USBLC6-2SC6.pdf)).
- Espressif's USB-C hardware guide: a device with USB 2.0 data uses a 16-pin (or 12-pin) receptacle,
  CC1 and CC2 each pulled down with 5.1 kOhm ([guide](https://docs.espressif.com/projects/esp-iot-solution/en/latest/usb/usb_overview/usb_typec_hardware_guide.html)).
  The ESP32-C6-DevKitC-1 schematic is a reference ([schematic](https://dl.espressif.com/dl/schematics/esp32-c6-devkitc-1-schematics.pdf)).
- **Connector (chosen): GCT USB4105-GF-A**, DigiKey 2073-USB4105-GF-ACT-ND (cut tape). USB Type-C receptacle
  for USB 2.0, SMT, PCB top mount, 16 signal contacts (DigiKey counts 24 positions including 8 dummy shield
  contacts), through-hole shell stakes for mechanical strength.
  Product specification: GCT USB4105 Rev. A3 (2023-02-27), stored locally in `hardware/datasheets/`
  (`usb4105-spec.pdf`).
- **Figures from the specification** (this resolves the earlier listing conflicts):
  - Current rating: 5 A for the VBUS pins together, 6.25 A for the GND pins together, 1.25 A for VCONN,
    0.25 A per pin for all other pins. D+/D- and CC carry microamps to milliamps, so there is a large margin.
  - Voltage rating 48 V DC, operating temperature -40 to +85 C.
  - Durability 20,000 mating cycles.
  - Lead-free reflow, peak temperature 255 C (time above 217 C up to 60 s, above 250 C up to 5 s).
- **Footprint (checked in the local KiCad 10 library):** `Connector_USB:USB_C_Receptacle_GCT_USB4105-xx-A_16P_TopMnt_Horizontal`
  is the right one. Its description points to the GCT drawing (`https://gct.co/files/drawings/usb4105.pdf`) and its
  tags list `USB4105-GF-A` explicitly. It has the 16 signal pads (`A1`, `A4` to `A9`, `A12`, `B1`, `B4` to `B9`, `B12`),
  four shell pads `SH` (through hole) and two non-plated positioning holes. The `xx` stands for the plating
  and packaging variants, so the `-GF-A` we order is included.
  The product specification itself has no drawing. Compare the footprint with the GCT drawing once before
  ordering PCBs, as for any library footprint.
- **Symbol (checked in the local KiCad 10 library):** `Connector:USB_C_Receptacle_USB2.0_16P` ("USB 2.0-only 16P
  Type-C Receptacle connector"). Its pin numbers match the footprint pads one to one: `A1`, `A4` to `A9`, `A12`,
  `B1`, `B4` to `B9`, `B12` and `SH`. The footprint has four `SH` pads, which KiCad connects to the single `SH` pin.
  The 14P symbol is not needed.
- **Pins to wire:** `A6`/`B6` (D+) and `A7`/`B7` (D-) together to the ESD device and the ESP32 (GPIO13 = D+,
  GPIO12 = D-), 5.1 kOhm from `A5` (CC1) and `B5` (CC2) to GND, shell and GND pins to GND, VBUS
  (`A4`, `A9`, `B4`, `B9`) only to the ESD part and optionally a detect divider. This is the standard USB Type-C
  pinout; confirm it against the drawing.
- VBUS is not connected to the 3.3 V supply (decision). Route VBUS only through a series resistor to a
  GPIO divider if USB detection is wanted, otherwise leave it unconnected apart from the ESD part.

## Gate rail `VG`

Generic parts, no research needed beyond the schematic calculation:

- Zener-referenced NPN follower: 9.1 V Zener (e.g. a BZX84-C9V1 class SOT-23 part) from the base to ground,
  bias resistor from VIN to the base, NPN pass transistor with Vceo above the TVS clamp voltage (BC846B, 65 V; a 40 V part such as the MMBT3904 is too low)
  and 8.4 V at the emitter. Load about 2.5 mA, so power in the transistor at 24 V is about 40 mW.
- Alternative: a small high-voltage LDO set to 8 V to 9 V.
- Add the decoupling capacitors listed in the driver section.

## DIP switch

**Chosen: CTS 218-6LPSRF**, DigiKey 119-218-6LPSRFCT-ND (cut tape), orderable according to the user.
Datasheet: CTS Series 218, Rev. F (2025-11-20), stored locally in `hardware/datasheets/`.

Part number `218-6LPSRF`, decoded with the ordering table:

| Code | Meaning |
|------|---------|
| `6` | 6 switch positions |
| `LP` | low-profile actuator (prevents accidental actuation) |
| `S` | bottom epoxy seal |
| (no `T`) | no top tape seal |
| (no `J`) | gull-wing terminals |
| `R` | tape and reel packaging (DigiKey sells cut tape of it) |
| `F` | ships with all switches OFF |

Key figures (the PDF text extraction of the electrical table was partly garbled; check the table in the PDF):

- SPST, contact resistance 100 mOhm max, actuation life 1,000 cycles, capacitance 10 pF.
- Switching rating 25 mA at 24 VDC. Our load is microamps at 3.3 V, so there is a large margin.
- Operating temperature -55 to +85 C, MSL 1, maximum reflow temperature 250 C for 30 s, AEC-Q200.
- All switches ship OFF, so an unprogrammed board reads `00` (Matter over Wi-Fi) and mode `000` (software).

Mechanical data and land pattern (gull wing, 6 positions, from the datasheet drawing):

- Body width 5.8 mm, length 8.79 mm, height 2.65 mm max, stand-off 0.1 mm, width over the leads 8.44 mm (+-0.2).
- Pad layout: 1.27 mm pitch, pad width 0.51 mm, pad length 0.76 mm. The 8.89 mm dimension runs from the outer edge
  of one pad row to the outer edge of the other (the extension lines in the drawing start at the pad edges), so the
  pad centres are 8.13 mm apart. This fits the gull-wing foot: lead tips at 8.44 mm total span, feet ending inside
  the pads.
- **Footprint:** `rgbww:SW_DIP_SPSTx06_Slide_CTS-218-6LP_GullWing_P1.27mm` in the project library `hardware/lib/rgbww.pretty/`.
  Pads 1 to 6 on one row (left to right), pads 12 to 7 on the opposite row, so switch `n` connects pad `n` and pad `13 - n`,
  as in the KiCad symbol `Switch:SW_DIP_x06`. This numbering is the usual DIP convention. The CTS drawing only shows
  the numbers 1 to 12 along one edge, so check the numbering against the actual part (continuity test) on the first board.
- Tape and reel: 16 mm carrier. Not relevant for assembly by hand.

Design consequences:

- **No top tape seal:** the part is sealed at the bottom only. Do not wash the board and do not spray-clean it
  after soldering. Use no-clean flux, otherwise flux or liquid can get into the switch.
- **Wiring:** one pad row to GND, the other to GPIO18 to GPIO22 (DIP1 to DIP5) with the internal pull-ups.
  Switch ON = contact closed = GPIO low = bit 1. DIP6 stays unconnected (spare). Verify the pin numbering of
  the 12 pads against the drawing: pad `n` of one row is the other end of switch `n`.
- **Silkscreen:** label `DIP1` to `DIP6` and `ON`, and print the coding table from `firmware/README.md`
  next to the switch.
- Replaces the CTS 218-6LPSTJ (J-bend, top tape seal) from the first search.

## Tactile switches (BOOT, RESET)

- 4.5 x 4.5 mm SMD, rated 50 mA at 12 V DC:
  [Wurth WS-TASV](https://www.we-online.com/en/components/products/TASV_4_5X4_5_SMD) (3.8 mm height,
  1,000,000 cycles, -40 to +85 C) or the E-Switch TL3305 series
  ([Mouser](https://www.mouser.in/en/new/e-switch/e-switch-TL3305-tactile-switch/), several heights).
- C&K PTS647 and others are possible. The ratings are listing figures.
- BOOT on GPIO9 to GND, RESET on EN to GND, with the RC network (EN pin must not float).

## Status LED

- **Do not use a green or blue LED.** Their forward voltage is about 3.2 to 3.5 V, so a 3.3 V GPIO cannot drive them.
- Use **yellow or red**: Wurth WL-SMCW 0603. The datasheet for the yellow part (150060YS75003) gives
  Vf 1.8 V min / 2.0 V typ / 2.4 V max at 20 mA, 30 mA continuous
  ([datasheet](https://www.we-online.com/components/products/datasheet/150060YS75003.pdf)).
  Red 0603 is listed at 2.4 V (150060SS75000, [RS](https://ie.rs-online.com/web/p/leds/1623741)).
- Series resistor: about 470 Ohm for 2 to 3 mA from 3.3 V. That is bright enough for a status LED
  and well inside the GPIO current limit.
- If a green LED is wanted, drive it with a small N-FET or transistor from the 3.3 V rail and check
  that the supply (3.3 V) minus Vf still leaves headroom for the resistor. Not recommended.

## Still to do before the schematic

- Check the SRN4018-6R8M datasheet (Isat) and the DC bias of the ceramic capacitors.
- Prototype: measure the ripple on `VIN` and the temperature of `C2` at full current.
- Compare the KiCad footprints (USB4105, DIP switch, TO-252) with the manufacturer drawings. The gate driver,
  output FET, DIP switch and USB connector are chosen.
