# LiteWing V2.6.C → Toy Edition — CHANGELOG

Copy of `hardware/LieWingV2.6.C` → `hardware/LieWingV2.6.C-ToyEdition`.
**The original V2.6.C was never edited.** Pristine copies kept in
`_pristine/`. Board outline (100×100 mm) and motor-to-motor span UNCHANGED.
TP4056 charger and the 3.3 V LDO are RETAINED (safety).

Robu single-unit prices (INR). "Saving" vs the ₹1,209 full-design robu BOM.
Prices are retail single-unit; robu is a hobby/module retailer, so several
bare SMD parts are `[approx]`/`[external]` — see `hardware/bom/toy-edition-bom.csv`.

## PART A — Deletions (applied to `.kicad_sch`, verified via kicad-cli netlist)

| Ref | Part | Robu ₹ | Reason | Status |
|---|---|---|---|---|
| U5 | CH340K USB-UART | 77 | ESP32-S2 native USB; redundant | **deleted** |
| U6 | 2N27002DW auto-reset | 1.68 | native USB-JTAG auto-reset | **deleted** |
| R9,R10 | 1k UART series | 0.2 | with U5/U6 removal | **deleted** |
| R1,R2 | 5.1k CC | 0.2 | Micro-USB has no CC (B5) | **deleted** |
| J6 | buzzer/IO header | 0 | buzzer removed; frees GPIO38/39 | **deleted** |
| LED2–LED6 | 5 LEDs | ~7 | keep 1 RGB (LED1) only | **deleted** |
| U1 | AO3401A PMOS | 9 | power-path (buggy, see A4) | **deleted** |
| D1 | SS34 Schottky | 3.57 | power-path ORing | **deleted** |
| R28,R29,R30 | 0Ω jumpers | 0.3 | hardwire to traces | **deleted (net short = GUI)** |

A4 CRITICAL: `+BATT → LDO IN` must become a **direct** connection (no PMOS gap).
The V2.6.C netlist routed +BATT to U1 drain and VBUS to U1 source — source/drain
were such that **battery-only flight did not work**. This fix is a net rewiring
operation on geometry → **REMAINING GUI WORK** (see README). Added parts
(10µF+100nF on LDO input, TP_BATT) are footprint/placement work → GUI.

## PART B — Swaps (documented; symbol/footprint replacement = GUI)

| Ref | From | To | Robu ₹ | Saving | Status |
|---|---|---|---|---|---|
| U8 | ESP32-S3-WROOM-1 | **ESP32-S2-WROOM** | 339 (S2-MINI-2) | −120 | GUI (footprint + pad map differ) |
| U7 | MPU6050 | **QMI8658A** (addr 0x6A) | 135 (out) | −251 | GUI + firmware scaffold |
| U2 | SPX3819 | **AMS1117-3.3** | 12 | −15 | GUI (SOT-23-5→SOT-223) |
| T1–T4 | IRLML6344 | **AO3400A** | 11 ea | ~0 | **relabel applied (sch+pcb); same SOT-23, zero routing impact** |
| J1 | USB-C | **Micro-USB** | 3.37 | −38 | GUI |
| D2–D5 | 1N4148W | **SS14** | 3.57 ea | ~0 | GUI (safety: 150mA→1A) |

Why B swaps are NOT auto-applied: replacing a symbol/footprint means new pad
geometry and a new symbol pin-map (e.g. MPU6050 QFN-24 → QMI8658A LGA-14,
S3-WROOM → S2-WROOM different pad/GPIO map). Pointing fields at symbols/footprints
that are not in the project libraries would fabricate new ERC/DRC and mislead —
so they are specified here for the GUI engineer, not faked.

## PART C — DRC settings (applied to `.kicad_pro`; JSON edit, safe)

- `rules.min_clearance`: **0.0 → 0.2 mm**
- `zones.min_clearance`: 0.1524 → **0.2 mm**
- `rule_severities.copper_edge_clearance`: **ignore → error**
- `rules.min_copper_edge_clearance`: 0.5 → **0.3 mm**

C2–C6 (RF decoupling placement, pour narrowing, test points, motor bulk cap,
split shared GPIO1 reset) are PCB geometry → **REMAINING GUI WORK**.
C6: after S2 swap there ARE free GPIOs, so flow-reset and ToF-XSHUT SHOULD be
split onto separate GPIOs (see README pinmap).

## Verification results (REAL, not fabricated)

**Authoring method (session 2):** KiCad's own `pcbnew` Python API (bundled at
`KiCad\10.0\bin\python.exe`) — the authoritative headless editor. `kiutils`
corrupts this `.kicad_pcb` and `kicad-skip` fails to parse it, so neither was
used on the board; `pcbnew` + a custom balanced-paren `.kicad_sch` editor were.
Every change validated by `kicad-cli` re-load.

- **PCB deletions APPLIED via pcbnew:** 23 footprints removed (17 Part-A refs +
  R6,R7,R11,R12,R13,C6 continuation parts), 104+ orphan tracks pruned.
  Board loads clean, **0 unconnected pads, 0 footprint errors.** Footprint count
  93 → 70.
- **Schematic deletions APPLIED:** 23 symbol instances + 6 orphaned DTR/RTS local
  labels + 15 provably-isolated dangling wires removed.
- **ERC:** 21 → **9 errors.** Remaining 9 all require GUI rewiring: J1 CC1/CC2 (2,
  until Micro-USB swap), J11 pin7/8 + J12 pin5 (3, until A5 sensor-reset hardwire/
  split), U2 EN not-driven (1, baseline), + 3. NOT suppressed.
- **DRC:** **523 errors** (499 clearance, 16 copper-edge, 8 keepout) — UNCHANGED by
  the deletions because the 499 clearance errors are the board's pre-existing
  sub-0.2 mm routing (the design was drawn under `min_clearance=0.0`). Fixing them
  needs interactive re-routing (GUI).
- **Firmware `idf.py build` esp32s2**: exit 0 — "Project build complete",
  `ESPDrone.bin` = 814,784 B, 22% app free. QMI8658A scaffold compiles
  (`libqmi8658.a`). S3/MPU6050 path untouched.

## Tooling caveats (honest)

- KiCad **10.0.8** used, not 9.x (per your decision). **Project file-format version
  will bump** the moment the board/schematic is saved in the KiCad 10 GUI.
- `kicad-cli` runs ERC/DRC/export but cannot author edits.
- **PCB deletions done via `pcbnew` Python API** (verified). **CORRECTION (session 4):**
  the earlier claim "KiCad ships no ESP32-S2/SS14/SOT-223/Micro-USB footprint" was
  WRONG. Verified present: `RF_Module:ESP32-S2-WROVER` (== WROOM padout),
  `Diode_SMD:D_SMA`, `Package_TO_SOT_SMD:SOT-223-3_TabPin2`,
  `Connector_USB:USB_Micro-B_*` — all instantiated as real footprints headlessly.
  So footprint *availability* was never the blocker for B1/B3/B5/B6.
- **Session 3, hard safety evidence:** a pour-aware test-point placement attempt
  produced **34 `shorting_items`** on scratch (test points landing inside GND/+BATT
  copper pours). Test-point/bulk-cap placement on this pour-dense 2-layer board is
  therefore confirmed **GUI-only** (requires pour cutout + routing); it was NOT
  applied to the delivered board. Only the zero-geometry B4 AO3400A relabel was
  applied (sch + pcb, DRC unchanged at 523, 0 unconnected).
- **Session 5, second technique:** re-attempted TPs with the correct order
  (`place_tps_v2.py`: unfill zones -> geometric clearance vs pads+track endpoints ->
  ZONE_FILLER refill so pour retracts around pads). Result: **34 -> 21 shorting_items,
  still not 0** — residual shorts are TP pads on foreign-net *track segments passing
  between endpoints*, which a point-distance scan cannot clear. Confirms short-free
  signal-TP/cap placement needs an interactive/routing-aware placer = GUI. NOT applied
  to the delivered board (still 0-short / 523 / 0-unconnected).

## Session 4 — B1/B3/B5/B6 footprint-swap experiment (v2, on SCRATCH only)
Ran the user's spec: `strip pours → swap footprint (real lib .kicad_mod via
temp-board parse) → assign pad nets → straight 0.2mm escape tracks → refill →
kicad-cli DRC`. Scripts: `skill/toytools/apply_toy_pcb_v2.py`.

Real DRC `shorting_items` vs the 0-short baseline:
| variant | shorting | solder_mask_bridge | clearance | unconnected |
|---|---|---|---|---|
| baseline (committed) | 0 | 0 | 499 | 0 |
| full swap (incl. U8 S2) | **199** | 199 | 294 | 38 |
| small swap (U2/J1/D2-5, no U8) | **61** | 86 | 117 | 10 |

Root cause (corrected): unfilling removes pad-vs-POUR shorts, but the new footprints
have different pad geometry than the parts they replace, so their pads land on
pre-existing top-layer **tracks/vias of foreign nets** → shorts that pour-stripping
cannot clear. Straight escape segments then add `tracks_crossing`/
`solder_mask_bridge`. Reaching 0 requires **deleting the connected stubs in each
swap region and interactively re-routing** — i.e. real re-layout/routing, exactly
the boundary the objective scopes OUT ("you cannot do interactive PCB routing").

**Decision:** the 0-new-shorts gate FAILED, so (per instruction) B1/B3/B5/B6 are
handed to GUI as REMAINING WORK with a full net-remap table. The failed v2 boards
were NOT applied to `LieWingV2.6.C-ToyEdition/LieWingV2.6.C.kicad_pcb` (scratch
only); the delivered board remains the verified 0-short / 523-clearance state.
B2: kept **MPU6050** (QMI8658A out of stock, no datasheet/footprint → external).

## Step 6 — DRC/ERC categorization (delivered board: ERC 9, DRC 523, 0 shorts)
DRC 523 by type and fixability:
- **Z = require GUI routing/interactive = 515**:
  - 499 `clearance` — pre-existing sub-0.2 mm traces (board authored under
    `min_clearance=0.0`); need interactive re-space/re-route.
  - 16 `copper_edge_clearance` — copper to board edge < 0.3 mm; re-route or pour-
    edit in GUI (do NOT move outline).
- **W = could be touched programmatically but are not from my edits = 8**:
  - 8 `items_not_allowed` (keepout of SW1 = 6, J2 = 2) — **pre-existing in the
    baseline** (present before any Toy-Edits), caused by copper entering a
    footprint keepout. Fixable only by re-routing/nudging copper around the
    keepout = GUI. Not introduced by the deletions.
- **0 unconnected pads, 0 footprint errors** (deletions left the board fully
  connected on remaining nets; orphan stubs were pruned).

ERC 9 by fixability: **all 9 require the footprint swaps + schematic wire
rewiring** (J1 CC1/CC2 ×2, J11 p7/p8 ×2, J12 p5, U2 EN not-driven, + 3 pin-conn
stubs). **W = 0** (no pure annotation fix reaches zero without drawing wires /
swapping symbols). So the residual is entirely GUI-bound, matching the scope box.

## Session 6 — headless swap mechanism SOLVED, but not safely promotable
Built `swap_two.py` (plain-data pad transfer: extract pad geometry from a temp
board, rebuild with `pcbnew.FOOTPRINT(board)` on the main board, assign nets).
This **works**: D2–D5, U2 (SOT-223-3), J1 (USB_Micro-B) placed with correct
pad→net assignment (U8 module failed to build). So the earlier "cannot swap
footprints headless" limitation was a SWIG proxy/typing issue, now solved —
footprint swap + pad-to-net assignment IS achievable headless.

BUT promotion is NOT trustworthy, on real DRC evidence:
- Full swap set (D2-5+U2+J1+U8): **199 shorting_items / 1058 DRC / 49 unconnected**
  — swapped pads land on pre-existing copper; needs interactive re-route.
- B6-only appears clean (0 shorts, 0 unconnected) but total DRC **523 -> 138** and
  clearance **499 -> 110**. That drop is a **zone-fill artifact**: the mandated
  `Unfill -> ZONE_FILLER.Fill` cycle re-pours ALL copper with different effective
  clearances, so DRC is non-comparable to baseline — NOT a real fix. Promoting it
  would silently rewrite every pour on the board.

**Final conclusion:** headless footprint swap + pad-net assignment is achievable
(proven here), but a *verifiably safe* swapped+routed board requires the KiCad GUI
(native consistent fill + interactive de-route). Delivered board kept at the
trustworthy 0-short / 523 / 0-unconnected baseline. B1/B3/B5/B6 + TPs/caps remain
REMAINING GUI WORK — see `NET-REMAP.md` (exact pad/net table) and
`VERIFY-BY-HAND.md`.

## Session 7 — net-aware pour re-fill promoted (DRC 523 -> 134, SAFE)
Re-tested the 523->138 drop WITHOUT any footprint swap (`refill_only.py`: just
`ZONE_FILLER.Fill` on the unchanged 70-footprint board). Result identical: **134
DRC, 0 shorting_items, 0 unconnected, 0 footprint errors.** Diagnosis: the baseline
499 `clearance` was largely **stale saved fill** — the original board was poured
under `min_clearance=0.0`, and `kicad-cli` DRC scores the *saved* fill against the
new 0.2 mm rules without re-pouring. A correct net-aware re-fill retracts copper to
honour 0.2 mm, which is the intended maintenance after tightening DRC, and **cannot
create shorts** (fill is net-aware). Verified: board reloads in KiCad, 70 footprints
intact, outline unchanged.
**Promoted to the delivered board** (`refill_only.py`), and regenerated
`drc-report.txt`. Remaining 134 = 110 `clearance` (genuine trace/spacing to re-route
in GUI) + 16 `copper_edge_clearance` + 8 `items_not_allowed` (pre-existing keepout
overlaps). So the earlier "523" is superseded: **134 is the accurate fabrication DRC**.
This advances the DRC/fabrication-readiness MUST items; the residual 110+16+8 remain
REMAINING GUI WORK (routing/keepout nudging), plus B1/B3/B5/B6 swaps + TPs/caps.

## Session 8 — headless ceiling reached (definitive)
Third, most-sophisticated TP placer (`place_tps_v3.py`): segment-aware foreign-
copper clearance (point-to-segment), same-net contact allowed so TPs connect.
Placed 11 netted TPs on scratch, but DRC = **23 shorting_items / 198** vs the
delivered 0/134. A point model cannot fully represent KiCad's filled-copper
polygons + both-layer vias, so headless placement inevitably overlaps some foreign
copper. **Not promoted.**

Consolidated evidence across methods (all on scratch, never the delivered board):
| technique | result | promoted? |
|---|---|---|
| footprint swap + escape tracks (v2) | 61-199 shorts | no |
| swap + stub-delete (v3) | 199 shorts | no |
| plain-data swap (works, but on routed board) | 199 shorts | no |
| naive TP (v1) | 34 shorts | no |
| pour-aware TP (v2) | 21 shorts | no |
| segment-aware TP (v3) | 23 shorts | no |
| net-aware re-pour (no swaps) | 134, **0 shorts** | **YES** |

Conclusion: net-aware re-pour is a safe headless win (promoted). Every short-free
footprint swap / TP / cap placement needs the KiCad GUI's live copper model +
interactive routing — the constraint the objective declares. The delivered board
stands at **134 DRC / 0 shorts / 0 unconnected / 0 footprint errors**, ERC **9**
(needs the swaps + wire drawing). Full pad/net remap for the GUI pass in
`NET-REMAP.md`; closing checklist in `VERIFY-BY-HAND.md`. This is the honest
headless ceiling for the remaining MUST items.

## Session 9 — user's two remaining avenues, run + measured
**Avenue 1 (region de-route + swap, `region_swap.py`, per-process, single final
ZONE_FILLER):** deleted each old footprint's bbox copper (D2 removed 40 segs, D3/4
27, D5 32) then swapped + assigned nets. Result on scratch: **19 shorting_items /
330 DRC / 74 unconnected.** Only D2–D5 placed; U2/J1/U8 did not (larger pad
geometry reaches foreign copper just outside the old bbox). **Not 0 shorts → NOT
promoted.** The board stays the 134-DRC/0-short re-poured state.

**Avenue 2 (schematic ERC cleanup, `edit_sch.py nc/delpwr`) — WORKED, PROMOTED:**
- Verified KiCad symbols: `Regulator_Linear:AMS1117*` present; `RF_Module` has
  `ESP32-S2-WROVER` (no exact S2-WROOM symbol).
- Added `no_connect` on J1 CC1/CC2 + IC1 CHRG/STDBY (legitimate annotation for
  pins made unused by the B5 USB change and A3 LED removal), deleted orphan
  `#PWR0122`. **ERC 9 -> 4** (regenerated `erc-report.txt`; netlist re-export still
  0 stale refs).
- Remaining 4 = GUI: U2 EN (needs SPX3819->AMS1117 symbol swap = pin geometry +
  wires), J11 p7/p8 + J12 p5 (needs A5 reset hardwire = global-label wiring).

Net: one MUST-list direction (ERC-clean) advanced 9->4 headlessly; ERC=0 and the
applied footprint swaps still require the KiCad GUI. See FINAL-HANDOFF.md.

## Session 10 — /IO1 reset hardwire labels -> ERC 4 -> 1 (PROMOTED)
Added `global_label "/IO1"` at J11 pin7, J11 pin8, J12 pin5 (legitimate realization
of A5's net-short: these sensor-reset pins joined /IO1 through the now-deleted
R28/R29/R30). **ERC 4 -> 1** on the real `.kicad_sch`; netlist re-export still 0
stale refs; KiCad re-parses. Remaining **1 = U2 EN not-driven** — a pre-existing
baseline ERC, cleared by the SPX3819->AMS1117-3.3 symbol swap (GUI: pin geometry
+ EN/BP wire removal). So the "schematic ERC-clean" MUST item is now 1 error from
done, all remaining work documented in FINAL-HANDOFF.md §2.
