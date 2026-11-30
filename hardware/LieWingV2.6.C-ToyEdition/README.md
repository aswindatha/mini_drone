# LiteWing "Toy Edition" — V2.6.C-ToyEdition

Cost-reduced, assembly-simplified variant of the V2.6.C quadcopter FC for
student/kit use. Wi-Fi ESP-NOW (phone) control, PCB-as-frame, 1S LiPo.
**Design-verification deliverable only — NOT flight-tested. The original
`LieWingV2.6.C/` was never modified.** See `CHANGELOG.md` and `ENVIRONMENT.md`.

## What was changed programmatically (real, verified)
- **Schematic:** 23 symbol instances deleted (U5,U6,R9,R10,R1,R2,J6,LED2–LED6,
  U1,D1,R28–R30 + continuation parts R6,R7,R11,R12,R13,C6), 6 orphaned DTR/RTS
  labels and 15 isolated dangling wires removed. Netlist export confirms no
  deleted ref is instantiated.
- **PCB (via KiCad `pcbnew` Python API):** the same 23 footprints deleted +
  104 orphan tracks pruned. Board loads, **0 unconnected pads, 0 footprint
  errors**; footprint count 93 → 70.
- **`.kicad_pro` DRC:** min_clearance 0.0→0.2 mm, edge severity ignore→error,
  edge clearance 0.3 mm, pour 0.2 mm.
- **Reports (real):** `erc-report.txt` = **1 error** (down from 9: no_connect on
  J1-CC/IC1-CHRG/STDBY + `/IO1` reset hardwire on J11/J12; only U2 EN remains,
  cleared by the AMS1117 symbol swap in the GUI),
  `drc-report.txt` = **134** (110 clearance needing re-route + 16 edge + 8 keepout,
  after net-aware re-fill of the stale `min_clearance=0.0` pour — see CHANGELOG S7).
  Original pre-refill count was 523 (inflated by stale saved fill).
  Netlist export + diff in `NETLIST-DIFF.md` (85→62 refs, all 23 deletions gone).
- **Firmware:** `idf.py build` for **esp32s2** → exit 0; QMI8658A scaffold added
  (`components/drivers/i2c_devices/qmi8658/`, builds as `libqmi8658.a`).

## What is NOT done (cannot be done safely headless)
**Footprint swaps B1/B3/B5/B6 are feasible but NOT applied (0-shorts gate failed
on scratch); test points/caps need pour-aware placement; all routing remains GUI.**
Deletions were applied programmatically (sch+pcb via `pcbnew`). **Correction:**
KiCad DOES ship `ESP32-S2-WROVER` (==WROOM padout), `D_SMA`, `SOT-223-3`, and
`USB_Micro-B` footprints — footprint *availability* is not the blocker. The v2
experiment (strip pours → swap → escape → refill) measured **61 (small) / 199 (full)
shorting_items**, because swapped pads land on pre-existing foreign-net tracks at
different geometry. Clearing that needs de-route + interactive re-route — the
explicit tooling limit. Net-remap detail in `NET-REMAP.md`. (QMI8658A has no
footprint/datasheet → kept MPU6050.) See `VERIFY-BY-HAND.md`.

## Proposed ESP32-S2-WROOM pin map (NOT yet applied to the netlist)
ESP32-S2-WROOM pads 26–32 are wired to on-module SPI flash and MUST NOT be used.
Native USB is GPIO19(D-)/GPIO20(D+). GPIO0 is the BOOT strap. Strapping GPIO45/46
avoided. This table is the target for the GUI + firmware port; the current
schematic still carries the ESP32-S3 symbol/pins.

| Function | Net | S3 (current) | S2 (proposed) | Note |
|---|---|---|---|---|
| Motor 1 | /MOT_1 | GPIO5 | GPIO5 | keep |
| Motor 2 | /MOT_2 | GPIO6 | GPIO6 | keep |
| Motor 3 | /MOT_3 | GPIO3 | GPIO3 | keep |
| Motor 4 | /MOT_4 | GPIO4 | GPIO4 | keep |
| RGB data | /LED_RGB | GPIO7/8/9 (3 LED) | GPIO7 | 1× WS2812; 8/9 freed |
| IMU I2C SDA | /SDA | GPIO11 | GPIO11 | QMI8658A SDA |
| IMU I2C SCL | /SCL | GPIO10 | GPIO10 | QMI8658A SCL |
| IMU INT | /MPU_INT | GPIO12 | GPIO12 | QMI8658 INT |
| Flow MOSI | /MOSI | GPIO35 | GPIO33 | **moved** (35 collides w/ flash) |
| Flow CLK | /CLK | GPIO36 | GPIO34 | **moved** |
| Flow MISO | /MISO | GPIO37 | GPIO35 | **moved** |
| Flow CS | /CS | GPIO42 | GPIO36 | **moved** |
| Flow reset | /FLOW_RST | GPIO1 (via R29) | GPIO37 | **split from ToF** (C6) |
| ToF SDA | /SDA1 | GPIO40 | GPIO41 | |
| ToF SCL | /SCL1 | GPIO41 | GPIO42 | |
| ToF XSHUT | /TOF_XSHUT | GPIO1 (via R28) | GPIO38 | **split from flow** (C6) |
| Battery ADC | /ADC_BAT | GPIO2 | GPIO2 | S2 ADC1_CH2 |
| USB D- | /USB_D- | → CH340K | **GPIO19** | native USB (A1) |
| USB D+ | /USB_D+ | → CH340K | **GPIO20** | native USB (A1) |
| BOOT | /IO0 | GPIO0 | GPIO0 | + 5.1k PD (SW2) |
| EN | /EN | +RC via U6 | EN | + 10k PU, 1µF (SW3) |

GPIO budget fits comfortably on S2 (≥30 usable after flash/USB/straps), so the
shared-GPIO1 reset limitation of V2.6.C is **resolved** by splitting as above.

## Flash / build procedure (native USB-Serial-JTAG — no CH340K)
```powershell
# activate IDF (fresh shell; see ENVIRONMENT.md)
cd firmware
idf.py set-target esp32s2
# enable native-USB console + flasher once (menuconfig or sdkconfig.defaults):
#   CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG=y
#   CONFIG_ESP_DEBUG_LOG_DEFAULT_UART_NUM=-1  (or leave; logs go over USB-JTAG)
idf.py build
idf.py -p COMPORT flash monitor     # ESP32-S2 built-in USB-Serial-JTAG
# No auto-reset? hold BOOT(SW2), pulse RESET(SW3), release BOOT, then flash.
# esptool fallback:
#   esptool.py --chip esp32s2 -p COMPORT -b 460800 --before default_reset write_flash 0x10000 build/ESPDrone.bin
```
Existing ESP32-S3 build remains selectable via `idf.py set-target esp32s3`
(firmware S3/MPU6050 path untouched; QMI8658A driver is scaffold-only, not yet
registered, so it does not alter S3 behaviour).

## REMAINING GUI WORK — exact nets / pads
1. **U8 module swap**: delete ESP32-S3-WROOM footprint+symbol, place
   ESP32-S2-WROOM; reassign EVERY pad net per table (pads whose GPIO changed:
   /MOSI,/CLK,/MISO,/CS,/FLOW_RST,/TOF_XSHUT,/SDA1,/SCL1,/LED_RGB, and NEW
   /USB_D-→GPIO19,/USB_D+→GPIO20). Verify pad26–32 left unconnected.
2. **A1 USB to native**: cut J1 D+/D- from removed U5, route to GPIO20/GPIO19;
   add GPIO0 5.1k PD, EN 10k PU + 1µF→GND.
3. **A4 power fix**: connect U2(AMS1117) VIN pad **directly** to +BATT (was VBUS);
   remove D1/VBUS stub; add 10µF+100nF +BATT→GND at LDO IN; add TP_BATT.
4. **A5 hardwire**: replace R28/R29/R30 0Ω with copper shorts (or 2-pad bridges).
5. **B2 IMU**: MPU6050 QFN-24 → QMI8658A LGA-14; SDA/SCL to datasheet pins,
   SA0→VDD (addr 0x6A); 100nF VDD.
6. **B3 LDO**: SPX3819 SOT-23-5 → AMS1117-3.3 SOT-223; 10µF in + 22µF out.
7. **B4 FETs**: IRLML6344 → AO3400A — **relabeled in schematic + PCB (same SOT-23,
   zero routing impact); only verify gate/drain/source pad nets.** Keep gate R.
8. **B5 USB**: USB-C → Micro-USB; remove CC nets (R1/R2 already deleted).
9. **B6 flyback**: D2–D5 → SS14 SMA; cathode→motor+, anode→GND.
10. **C2 RF**: 1µF+100nF at module VDD; ≥8 stitching vias around antenna keepout.
11. **C3 pours**: narrow motor-arm +BATT/GND pours to ~1 A.
12. **C4 TPs**: 3V3, BATT, GND×2, TX, RX, BOOT, EN, 4× motor gate (1.5 mm pads).
    **NOTE: a pour-aware headless placement attempt created 34 `shorting_items`
    (TPs landing inside GND/+BATT pours) — so TPs are confirmed GUI-only** (need
    pour cutout + shorting-safe placement).
13. **C5 bulk**: 100µF electrolytic + 100nF ceramic near J2 motor rail (**GUI**,
    same pour-short constraint as C4).
14. Re-run ERC/DRC to zero after all above; re-export netlist; confirm gates in
    `VERIFY-BY-HAND.md`.

## Honest cost note
Toy Edition robu single-unit BOM ≈ **₹679** (see `../bom/toy-edition-bom.csv`),
dominated by the S2 module (₹339) and QMI8658A (₹135, currently **out of stock**).
The ≤₹600 target is **not met at robu retail**; it is met at LCSC/DigiKey bulk
(bare TP4056 ~₹8 vs ₹49 module; S2-WROOM-1 [external]; passives in reels). Do not
read the robu number as production cost.
