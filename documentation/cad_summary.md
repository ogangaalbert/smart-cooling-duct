# Smart Cooling Duct — CAD `v01` Summary

All editable native SolidWorks parts, assembly, printable `STL` (`mm`, binary, `0` zero-area triangles), `STEP AP214` exports, reference hardware models, renders, and the `0°–90°` butterfly damper motion study live in this repository.

## Printable Parts (`cad/native_parts/`, `cad/step/`, `cad/stl/`)

| ID | Part | Bounding Box (mm) | Volume (mm³) | STL Tris | Key Features |
| --- | --- | --- | ---: | ---: | --- |
| `CAD-001` | `base_plate_v01` | `180.0 × 240.0 × 5.0` | `214,073.9` | `2,352` | `R6` corners, `4× Ø4.2` foot holes, `4× Ø3.4` duct holes, `4× Ø3.4` tray holes, `22×8` cable slot |
| `CAD-002` | `fan_housing_v01` | `22.0 × 45.0 × 57.5` | `29,845.0` | `848` | `Ø39` intake bore, `4× Ø3.4` M3 fan holes (`32×32` pitch), flat foot to base |
| `CAD-003` | `transition_duct_v01` | `50.0 × 65.0 × 65.0` | `26,250.0` | `32` | Lofted smooth expansion: `40×40` inner → `60×60` inner (`2.5 mm` walls) |
| `CAD-004` | `thermal_chamber_v01` | `100.0 × 88.0 × 67.5` | `77,558.5` | `828` | `60×60` inner cavity, `60×44` top window, `Ø6.0` sensor port, `12×6` cable slot, `76×76` bolt tabs |
| `CAD-004b` | `chamber_lid_v01` | `64.0 × 48.0 × 5.0` | `14,371.9` | `28` | Translucent inspection cover with `59.4×43.4×2.0` snap lip (`0.3 mm` clearance/side) |
| `CAD-005a` | `damper_housing_v01` | `62.0 × 65.0 × 67.5` | `48,749.0` | `328` | `60×60` inner duct, coaxial `Ø4.4` bearing holes centered at `X = 31` |
| `CAD-005b` | `damper_plate_v01` | `4.0 × 81.0 × 58.0` | `7,302.0` | `216` | `58×58×2.0` butterfly blade (`1.0 mm` radial clearance) + integrated `Ø4.0` pivot shaft |
| `CAD-006` | `servo_bracket_v01` | `26.0 × 46.0 × 49.0` | `15,332.7` | `336` | External L-bracket with SG90 body cutout (`23.6×13.0`, shifted `−5.25 mm`) + `2× Ø1.8` M2 ear holes |
| `CAD-007` | `servo_coupler_v01` | `11.0 × 12.0 × 11.0` | `974.1` | `368` | Direct-drive shaft coupler (`Ø4.2` bore, 1:1 damper-to-servo ratio) |
| `CAD-008` | `electronics_tray_v01` | `60.0 × 120.0 × 18.0` | `33,975.0` | `44` | Open-top bay (`55×115×15` inner) for Arduino UNO + driver + `30×10` cable slot |

## Reference Hardware (`cad/hardware_reference/`, not printed)

- `ref_fan_40mm.SLDPRT` — nominal `40 × 40 × 10 mm` axial fan (`Ø36` bore, `32 × 32` M3 pattern)
- `sg90_reference.SLDPRT` — nominal ELEGOO/TowerPro SG90 envelope (`32.2 × 12.2 × 30.2 mm`)
- `ref_arduino_uno.SLDPRT` — nominal Arduino UNO R3 (`68.6 × 53.3 × 1.6 mm` PCB + USB-B & barrel jack blocks)

## Assembly Verification (`cad/assemblies/cooling_duct_v01.SLDASM`)

- **Total parts checked:** `13` (`10` printable + `3` reference)
- **Interference check (rest position):** **`0` interferences**
- **Damper motion study (`Angle1`):** stepped across **`13` angles (`90° → 0°`, i.e., Closed → Open, `7.5°` increments)**
  - **`13/13` steps succeeded**
  - **`0` mate errors**
  - **`0` interferences at every step**
- **Assembly STEP export:** `cad/step/cooling_duct_v01_assembly.step` (`582 KB`, `13` solid bodies, `STEP AP214`)
- **Engineering drawing:** `cad/drawings/cooling_duct_v01.SLDDRW` & [`cooling_duct_v01_drawing.pdf`](../cad/drawings/cooling_duct_v01_drawing.pdf) (`A3`, third-angle projection, `1:2` scale, `4` views + title block)
- **Saved media:**
  - `media/renders/cooling_duct_v01_iso_front.png`
  - `media/renders/cooling_duct_v01_iso_back.png`
  - `media/renders/cooling_duct_v01_side_view.png`
  - `media/renders/cooling_duct_v01_top_view.png`
  - `media/renders/cooling_duct_v01_exploded.png` (`Exploded View1`, `10` steps, assembly left collapsed)
  - `media/videos/cooling_duct_v01_motion.mp4` (`56 KB`) & `.gif` (`744 KB`)

## Mate & Degrees-of-Freedom State (`v01`)

- **Fixed components (`2`):** `base_plate_v01-1`, `damper_housing_v01-1`
- **Mated component (`1`):** `damper_plate_v01-1` (`Coincident1`, `Concentric1`, `Angle1`, resting at `0°` open; `0` mate errors)
- **Positioned / unmated components (`10`, still free to drag in SolidWorks):** `ref_fan_40mm-1`, `fan_housing_v01-1`, `transition_duct_v01-1`, `thermal_chamber_v01-1`, `chamber_lid_v01-1`, `servo_coupler_v01-1`, `servo_bracket_v01-1`, `sg90_reference-1`, `electronics_tray_v01-1`, `ref_arduino_uno-2`

## Design Notes & Caliper Checks Before Printing

- **Base width (`180 mm`):** Expanded from the preliminary `120 mm` estimate so the Arduino UNO electronics bay (`60 mm` wide), `65 mm` duct, and external SG90 servo bracket all sit cleanly on a single monolithic baseplate.
- **Minor nominal overhangs:** `ref_fan_40mm` extends `2.0 mm` past the `−X` base edge (`X = −122` vs `−120`) for unobstructed intake mounting; `sg90_reference` body extends `6.95 mm` past the `+Y` base edge (`Y = 96.95` vs `90.0`).
- **Damper housing length (`62 mm`):** Sized so the `58 × 58 mm` butterfly blade stays completely enclosed even at `90°` open (`2 mm` clearance at both ends).
- **Direct coupling (`CAD-007`):** Selected over a crank-and-link mechanism for minimum backlash, simpler assembly, and exact 1:1 servo-to-damper angle mapping (`θ_damper = θ_servo`).
- **Verify with calipers before final printing:** actual `40 mm` fan thickness/hole pitch, actual SG90 body/ear/spline dimensions, and Arduino UNO mounting hole clearance. Print test coupons for the `Ø4.0`/`Ø4.4 mm` pivot fit and SG90 pocket first.
- **Material note:** PLA is suitable for room-temperature fit checks only; switch to PETG/ABS/ASA if the thermal chamber approaches `>50 °C`.
