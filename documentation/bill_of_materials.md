# Bill of Materials — Smart Cooling Duct (`v01` Preliminary)

| Item | Part / Component | Qty | Source | Notes |
| --- | --- | ---: | --- | --- |
| 1 | `base_plate_v01` | 1 | 3D print (PLA prototype) | `180 × 240 × 5 mm` |
| 2 | `fan_housing_v01` | 1 | 3D print | Fits `40 × 40 mm` axial fan |
| 3 | `transition_duct_v01` | 1 | 3D print | `40×40 → 60×60` lofted diffuser |
| 4 | `thermal_chamber_v01` | 1 | 3D print (PETG for heated tests) | `100 mm` chamber with probe port |
| 5 | `chamber_lid_v01` | 1 | 3D print / laser-cut clear acrylic | Removable inspection cover |
| 6 | `damper_housing_v01` | 1 | 3D print | `62 mm` long, coaxial `Ø4.4` bearings |
| 7 | `damper_plate_v01` | 1 | 3D print | `58×58×2 mm` blade + `Ø4.0` shaft |
| 8 | `servo_bracket_v01` | 1 | 3D print | External SG90 mount |
| 9 | `servo_coupler_v01` | 1 | 3D print | Direct-drive shaft hub |
| 10 | `electronics_tray_v01` | 1 | 3D print | Holds Arduino UNO + MOSFET driver |
| 11 | `ELEGOO Mega 2560 R3` | 1 | ELEGOO Most Complete Starter Kit | Bench controller (or `UNO R3` for final compact tray) |
| 12 | `SG90` micro servo | 1 | ELEGOO starter kit | Damper actuator (`D9`, `0°–90°`) |
| 13 | `DHT11` 3-pin temperature/humidity module | 1 | ELEGOO starter kit | Bench sensor (`D2`); upgrade to `DS18B20` for duct tests |
| 14 | `L293D` motor driver IC | 1 | ELEGOO starter kit | `D5` PWM, `D6/D7` direction, built-in flyback diodes |
| 15 | `3–6 V` DC motor + yellow fan blade | 1 | ELEGOO starter kit | Bench airflow stand-in |
| 16 | `MB102` breadboard power module + `9 V` source | 1 | ELEGOO starter kit | Regulated `5 V` rails, common `GND` with Mega |
| 17 | Breadboard & jumper wires | 1 set | ELEGOO starter kit | Bench prototyping |
| 18 | `40 × 40 × 10 mm` `5 V` axial fan | 1 | Next stage (purchase) | Matches `fan_housing_v01` CAD |
| 19 | `INA219` current/voltage sensor | 1 | Optional (purchase) | Electrical energy comparison across Modes `A–D` |
| 20 | M3 screws/nuts + M2 SG90 ear screws + rubber feet | 1 set | Hardware | Final duct assembly |
