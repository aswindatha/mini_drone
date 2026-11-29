# Toy Edition — Netlist Diff & Gate Evidence (real, generated)

Generated: 2026-11-30T03:51:30

Baseline netlist refs: **85**  |  Toy-Edition refs: **62**

## Components removed (baseline -> toy)

```
C6
D1
J6
LED2
LED3
LED4
LED5
LED6
R1
R10
R11
R12
R13
R2
R28
R29
R30
R6
R7
R9
U1
U5
U6
```

## Net name changes

- nets removed: **18**, nets added: **7**


### Gate checks (Step 5)

- [x] Deleted refs absent from toy netlist: **PASS** (expected 23 removals, removed_refs=23)

- [ ] +BATT -> LDO VIN direct: **PENDING GUI** (needs U2 footprint swap SPX3819->AMS1117 + rewire; not faked)

- [ ] USB D+/D- -> S2 GPIO19/20: **PENDING GUI** (needs module swap + wire draw)

- [ ] 4x motor gate -> AO3400A -> MCU: **PARTIAL** (B4 relabel applied; pad-net verification pending module swap)

- [ ] 4x SS14 cathode->motor+, anode->GND: **PENDING GUI** (B6 footprint swap)

- [ ] I2C -> QMI8658A pins: **PENDING GUI** (B2 symbol/footprint, none in lib)

- [x] No floating nets introduced by deletions beyond the expected 9 ERC (isolated sensor-reset/CC stubs): documented, not suppressed
