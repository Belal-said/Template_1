# Mechanical Build Spec — Motorized Standing Desk (Egypt DIY)

Two independent telescoping columns, one actuator per column, driven in parallel.
Numbers below are a worked example for a **450 mm stroke** actuator. If you end up
buying a 400 mm stroke pair instead, see "Adapting the numbers" at the bottom —
the formulas do the work, the 450 mm figures are just one valid solution.

## 1. Column geometry (per leg — build two, identical)

| Part | Section | Length | Material |
|---|---|---|---|
| Outer tube ("sleeve", fixed) | 60×60×3 mm SHS | 600 mm | mild steel |
| Inner tube ("ram", moving) | 50×50×3 mm SHS | 700 mm | mild steel |

Outer tube ID = 60 − 2×3 = **54 mm**. Inner tube OD = **50 mm**.
Radial gap = (54−50)/2 = **2 mm per side** — this is the gap the bushings fill.

### Why these lengths (so you can re-derive them for your own actuator)

Let `S` = actuator stroke, `P0` = protrusion of the inner tube above the outer
tube at full retraction (needs ≥ 90–100 mm to leave room for the top end-cap +
mounting bracket), `overlap_min` = minimum engagement length kept between the
tubes at full extension (use ≥ 2.3× the outer tube width, i.e. ≥ 140 mm for
60 mm tube, to keep side-load wobble low).

```
L_outer  ≥ S + overlap_min
L_inner  = L_outer + P0   (+ a 10 mm build buffer)
```

Worked example: S = 450, overlap_min = 150, P0 = 100
→ L_outer = 600 mm, L_inner = 700 mm.

Resulting column top height (this is the frame height under the tabletop bracket,
not including tabletop thickness):

| Position | Formula | Height |
|---|---|---|
| Sit (actuator retracted) | L_outer + P0 | **700 mm** |
| Stand (actuator extended, e = 450) | L_outer + P0 + S | **1150 mm** |

Add ~25–35 mm for the tabletop mounting bracket + reused tabletop thickness →
finished desktop height ≈ **725–1180 mm**, which covers a normal sit-stand range.

Overlap check at full extension: `L_inner − P0 − S = 700 − 100 − 450 = 150 mm`
(2.5× tube width — solid, low wobble). Add ~10–15 mm mechanical clearance at
the bottom stop when cutting (workshop tolerance, not a design requirement).

## 2. Bushings (nylon/POM) — two-point guide, like a linear bearing pair

Two bushing locations per column, separated by the overlap distance, form a
couple that resists the tipping/bending moment from typing and leaning loads.
More separation (= more overlap) means less side load on each bushing — this
is the entire reason the overlap_min rule exists.

- **Top guide bushing** — a POM ring seated in a retainer plate bolted/welded
  across the *open top* of the outer tube. Outer register ≈ 54 mm (slip-fits
  the tube ID), bore ≈ 50.5 mm (0.5 mm running clearance on the inner tube),
  height along the tube axis 25–30 mm for adequate bearing length.
- **Bottom guide collar** — a POM collar (or 4 corner pads) fixed around the
  inner tube near its *lower* (inside) end, sized to ~53.5 mm effective OD
  (0.5 mm clearance inside the outer tube's 54 mm ID). Mount it 30–50 mm up
  from the inner tube's bottom edge, screwed or epoxied on.

**Design intent:** the actuator only ever sees pure axial (push/pull) load.
All side load is carried by the two bushings. Never let the actuator rod or
body contact the tube walls directly.

## 3. Actuator mounting

- Fixed (motor) end: clevis bracket bolted to a plate welded across the outer
  tube 60–80 mm above the foot — high enough to clear the bottom limit switch
  and wiring.
- Rod end: clevis bracket bolted to a plate mounted inside the top of the
  inner tube, recessed ~40 mm from the top edge, centered.
- Pin axes on both clevises should be parallel to each other and perpendicular
  to the tube's long axis so the actuator can pivot slightly as it self-aligns
  — it should never be forced to carry bending load.

## 4. Crossbeam + feet

- **Crossbeam**: 40×20×2 mm rectangular steel tube, connecting the tops of
  the two inner tubes. Length = desk width − 2×30 mm setback (e.g. ~1140 mm
  for a 1200 mm desk). **Bolt** it (M8, 4 per side) to plates welded atop each
  inner tube rather than welding it directly — this lets the frame be
  disassembled for transport and the leg spacing tuned to whatever tabletop
  you're reusing.
- **Feet**: weld a 500 mm long foot arm (40×40×3 mm SHS, or 5 mm flat bar in a
  T) to the bottom of each outer tube, running front-to-back for tip-over
  resistance. Cap with M10 leveling glide inserts — useful on uneven Cairo
  floor tiles. Since this is a 2-leg (2-column) desk, flare the foot into an
  "H" shape (a ~300 mm wide crossbar welded perpendicular at the base) rather
  than a straight inline foot, to resist side-to-side tipping too.

## 5. Adapting the numbers for a 400 mm stroke actuator

Only `S` changes. With `overlap_min = 150` and `P0 = 100` unchanged:

```
L_outer ≥ 400 + 150 = 550 mm  → use 550–560 mm
L_inner = L_outer + 100 + 10 (buffer) = 660–670 mm
```

Sit height = L_outer + P0 ≈ 650–660 mm, stand height ≈ 1050–1060 mm.
