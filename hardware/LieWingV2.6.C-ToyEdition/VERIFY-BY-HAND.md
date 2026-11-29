# Toy Edition — VERIFY-BY-HAND (human KiCad engineer checklist)

Run these in the KiCad GUI after applying the "REMAINING GUI WORK" items in
`README.md`. Only tick a box once the tool/visual confirms it. **Do not ship the
board to fabrication until every safety-critical box passes.**

## Tooling / project hygiene
- [ ] Open `.kicad_pro` in KiCad; accept the format-version upgrade prompt
      (files were authored/read by KiCad 10.0.8). Keep a git commit before save.
- [ ] Re-sync schematic→board (`Update PCB from Schematic`) after edits.

## Netlist gates (CRITICAL — must all pass before Fab)
- [ ] **+BATT → LDO VIN is a DIRECT connection** (no PMOS/diode gap). Probe in
      "Show/Ratsnest"; battery-only now powers 3V3 rail. *(fixes V2.6.C bug)*
- [ ] **USB D+ → ESP32-S2 GPIO20, D- → GPIO19** (module native USB, NOT CH340K).
- [ ] All 4 motor gates → AO3400A gate pin → MCU GPIO5/6/3/4 (per S2 table).
- [ ] All 4 SS14 flyback: cathode on motor+, anode on GND (correct polarity).
- [ ] QMI8658A I2C on SDA/SCL, **SA0 → VDD (address 0x6A)**; verify pin map in
      `hardware/datasheet` before trusting pins 3/4.
- [ ] Flow-reset (/FLOW_RST) and ToF-XSHUT (/TOF_XSHUT) on **separate** GPIOs
      (C6 split) — no shared GPIO1 net remains.
- [ ] ESP32-S2 module pads 26–32 (on-module SPI flash) are **unconnected**.
- [ ] No floating/dangling nets left by the applied deletions. **Schematic deletions
      already applied (23 symbols + orphan wires/labels) → ERC is now 9; clear these
      9 via the rewiring below.** PCB deletions already applied (23 footprints, 0
      unconnected pads).

## Electrical / safety checks
- [ ] TP4056 present; PROG = 1.2k → charge current appropriate for the chosen cell.
- [ ] AMS1117-3.3 has 10µF input + 22µF output (stability); VIN from +BATT ≤ max.
- [ ] Motor-rail bulk: 100µF electrolytic + 100nF ceramic near J2.
- [ ] Antenna keepout preserved on all copper layers; ≥8 ground stitching vias
      around it; 1µF+100nF right at module VDD; short loop to exposed GND.
- [ ] Board outline still 100×100 mm; motor arm span unchanged.

## ERC / DRC final
- [ ] `kicad-cli sch erc …` → **0 errors** (currently **9** after deletions; the 9
      need J1-CC / J11-J12 reset / U2-EN rewiring done in the GUI).
- [ ] `kicad-cli pcb drc …` → **0 errors** (baseline here is 523: 499 clearance,
      16 edge, 8 keepout — the 499 are pre-existing sub-0.2 mm routing to re-fix).
- [ ] Re-export netlist and diff against expected Toy Edition connectivity.

## Firmware sign-off (before flight)
- [ ] Register QMI8658A in the Crazyflie IMU device list / driver.c (scaffold is
      compile-only; it is NOT yet the active IMU).
- [ ] Set `CONFIG_ESP_CONSOLE_USB_SERIAL_JTAG=y`; flash over native USB and confirm
      serial output + `idf.py -p COM flash monitor` works.
- [ ] Re-verify motor PWM / I2C / SPI on S2 after the pin remap (GPIO33–38 group).
- [ ] Bench: bench-test props, then supervised hover. **This deliverable has NOT
      been flight-tested or hardware-verified.**

## Out of scope / known limits
- PCB was **not** interactively routed (no headless router available).
- BOM total ₹679 at robu single-unit exceeds the ≤₹600 goal at retail; meets it
  only at LCSC/DigiKey bulk. QMI8658A was **out of stock** at crawl time — order
  early or fall back to an MPU6050 module.
- KiCad 10.0.8 used (not 9.x): project format version bumps on first GUI save.
