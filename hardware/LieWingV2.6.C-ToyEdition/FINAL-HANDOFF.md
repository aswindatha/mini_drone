# Toy Edition — FINAL HANDOFF

Authoritative status of the headless Toy-Edition effort. All DRC/ERC/build numbers
below are REAL (from `kicad-cli` / `idf.py`), not estimated.

## 1. What is on the branch (verified)
Branch `toy-edition-v2` (NOT merged to `main`). Original `hardware/LieWingV2.6.C/`
untouched. Verified applied to the delivered copy
`hardware/LieWingV2.6.C-ToyEdition/`:
- **Deletions (schematic + PCB):** U5, U6, R9, R10, R1, R2, J6, LED2–LED6, U1, D1,
  R28, R29, R30 + continuation parts R6, R7, R11, R12, R13, C6 (23 symbols / 23
  footprints). PCB: 93→70 footprints, orphan copper pruned. Netlist export confirms
  0 stale refs.
- **B4:** IRLML6344 → AO3400A relabel on both `.kicad_sch` + `.kicad_pcb` (same
  SOT-23, 0 routing impact).
- **C1:** `.kicad_pro` DRC → min_clearance 0.2 mm, edge severity=error, edge 0.3 mm.
- **Pour re-fill (net-aware):** DRC 523 → 134, 0 shorts, 0 unconnected, 0 footprint
  errors (`drc-report.txt`).
- **ERC cleanup:** `no_connect` on J1 CC1/CC2 + IC1 CHRG/STDBY, orphan `#PWR0122`
  removed, and `/IO1` global labels on J11 p7/8 + J12 p5 (A5 reset hardwire). **ERC
  9 -> 1** (`erc-report.txt`).
- **Firmware:** `esp32s2` target + `components/drivers/i2c_devices/qmi8658/` scaffold;
  `idf.py build` exit 0. S3 source untouched.
- Docs: `CHANGELOG.md`, `README.md` (S2 pinmap + native-USB flash + REMAINING GUI
  WORK), `VERIFY-BY-HAND.md`, `NET-REMAP.md`, `NETLIST-DIFF.md`, `ENVIRONMENT.md`.
- BOM: `hardware/bom/toy-edition-bom.csv` (MPU6050 primary ₹386; QMI8658A external/
  backorder; total ₹930 robu single-unit).

## 2. What the GUI engineer must do, in order
File: `hardware/LieWingV2.6.C-ToyEdition/LieWingV2.6.C.kicad_pcb` + `.kicad_sch`.
Do NOT change the 100×100 mm outline or motor span. Keep TP4056 + 3V3 LDO.

1. **B1 module** — replace `Library:ESP32-S3-WROOM-1` footprint+symbol with
   `RF_Module:ESP32-S2-WROVER` (== S2-WROOM padout). Re-verify EVERY pad's GPIO per
   the S2 datasheet (per-pad function differs S3↔S2; see `NET-REMAP.md`). De-route
   and re-route nets: `/MOSI /CLK /MISO /CS /SDA1 /SCL1 /SDA /SCL /MPU_INT /MOT_1..4
   /LED_* /ADC_BAT /IO0 /IO1 /TX /RX +3V3 +5V GND EN`. Pads 26–32 (on-module SPI
   flash) must stay unconnected.
2. **A1 USB to native** — route `/USB_D+`→GPIO20, `/USB_D-`→GPIO19; add GPIO0 5.1k PD
   and EN 10k PU + 1µF. Clear the last ERC: **U2 EN not-driven**.
3. **B5 connector** — replace USB-C footprint with `Connector_USB:USB_Micro-B_*`.
4. **B3 LDO** — replace `Library:MIC5219-3.3YM5` symbol + SOT-23-5 footprint with
   `Regulator_Linear:AMS1117-3.3` + `Package_TO_SOT_SMD:SOT-223-3_TabPin2`; wire
   VIN=+BATT (A4 fix), VOUT=+3V3, GND; add 10µF in / 22µF out. (Removing EN clears
   the U2 EN ERC too.)
5. **A5 reset hardwire** — connect J11 pin7/8 + J12 pin5 reset to their GPIO (split
   onto two free S2 GPIOs per `NET-REMAP.md`; else tie `/IO1`). Clears J11 p7/8, J12 p5.
6. **B6 flyback** — replace `Library:D_SOD-123F` (D2–D5) with `Diode_SMD:D_SMA`,
   value SS14; cathode→+BATT (motor+), anode→FET drain; re-route.
7. **C2/C4/C5** — place 1µF+100nF at module VDD + ≥8 antenna stitching vias; place
   test points (3V3, BATT, GND×2, TX, RX, BOOT, EN, 4× motor gate) with pour cutouts;
   100µF+100nF bulk at J2; narrow motor-arm pours to ~1 A.
8. Re-run `kicad-cli sch erc` (target 0) and `pcb drc` (target 0). Board must stay
   0 shorts before fabrication.

## 3. Headless techniques tried + DRC evidence (all scratch; never the real board)
| attempt | shorting_items | outcome |
|---|---|---|
| footprint swap + escape tracks | 61 (small) / 199 (full) | not promoted |
| region de-route + swap (Avenue 1) | 19 | not promoted |
| plain-data swap onto routed board | 199 | not promoted |
| TP: naive | 34 | not promoted |
| TP: pour-aware | 21 | not promoted |
| TP: segment-aware | 23 | not promoted |
| net-aware re-pour only | 0 | **PROMOTED** (DRC 523→134) |
| schematic no_connect + orphan-pwr (Avenue 2) | n/a | **PROMOTED** (ERC 9→4) |

Conclusion: net-aware re-pour and schematic no_connect/orphan cleanup are the only
safe headless wins. Short-free footprint swap / TP / cap placement and the last 4
ERC require KiCad GUI live-copper fill + interactive routing (the objective's stated
hard constraint).

## 4. Deliverable state
`toy-edition-v2 @ <HEAD>`: board = 70 footprints, **DRC 134 / 0 shorts / 0 unconnected
/ 0 footprint errors**; **ERC 1** (U2 EN — pre-existing baseline, cleared by the
AMS1117 symbol swap in the GUI). Original untouched. Build: `idf.py build` esp32s2
exit 0. This is the final headless state; goal blocked on GUI authoring.
