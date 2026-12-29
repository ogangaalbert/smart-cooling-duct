# Wiring Diagram & Pin Map (`ELEGOO Mega 2560 R3` Bench Prototype)

All bench tests run on an **ELEGOO Mega 2560 R3** (Most Complete Starter Kit) with an **MB102 breadboard power supply** providing regulated `5 V` to both breadboard rails (`5 V + VCC` jumpers on both sides) while USB powers the Mega microcontroller.

## Power Architecture
- **Mega USB-B** → Laptop (programming + `115200` baud serial telemetry)
- **9 V adapter / battery** → **MB102 barrel jack** (button ON/OFF; green LED = regulated `5 V` active)
- **Common ground (mandatory):** Mega `GND` (`POWER` header) → left breadboard `blue (-)` rail → bridge jumper → right breadboard `blue (-)` rail
- **No direct Mega `5 V` tie:** Mega `5 V` stays unconnected to avoid fighting the MB102 regulated `5 V` rails

## Pin-by-Pin Connections

| Subsystem | Part | Pin | Connects To | Notes |
| --- | --- | --- | --- | --- |
| Temperature | `DHT11` 3-pin module | `S` (DATA) | Mega `D2` | Built-in `10 kΩ` pull-up on PCB |
| Temperature | `DHT11` 3-pin module | `+` (middle, VCC) | Left `red (+)` `5 V` rail | — |
| Temperature | `DHT11` 3-pin module | `-` (GND) | Left `blue (-)` `GND` rail | — |
| Damper | `SG90` micro servo | Orange (SIG) | Mega `D9` | `Servo.h` bounded `[0°, 90°]` |
| Damper | `SG90` micro servo | Red (VCC) | Right `red (+)` `5 V` rail | — |
| Damper | `SG90` micro servo | Brown (GND) | Right `blue (-)` `GND` rail | — |
| Fan driver | `L293D` IC (notch left/up) | Pin `1` (`1,2EN`) | Mega `D5` | Hardware PWM speed control |
| Fan driver | `L293D` IC | Pin `2` (`1A`) | Mega `D6` | Direction A (`HIGH` = forward) |
| Fan driver | `L293D` IC | Pin `7` (`2A`) | Mega `D7` | Direction B (`LOW` = forward) |
| Fan driver | `L293D` IC | Pin `3` (`1Y`) | DC motor lead 1 | Swap leads to reverse spin |
| Fan driver | `L293D` IC | Pin `6` (`2Y`) | DC motor lead 2 | Built-in flyback diodes in IC |
| Fan driver | `L293D` IC | Pin `8` (`VCC2`) | `red (+)` `5 V` rail | Motor supply |
| Fan driver | `L293D` IC | Pin `16` (`VCC1`) | `red (+)` `5 V` rail | Logic supply |
| Fan driver | `L293D` IC | Pins `4, 5, 12, 13` | `blue (-)` `GND` rails | Common ground |

## Safety Checks Before Powering On
1. Confirm both MB102 jumpers cover **`5V + VCC`** (not `3.3`).
2. Confirm polarity (`+` on module matches **red `+`**, `-` matches **blue `-`** on both sides).
3. Test `fan_test.ino` on the bare motor shaft first; snap the fan blade on with `2–3 mm` clearance before closed-loop runs.
4. Note: leaving Mega USB running with MB102 **OFF** can dimly back-power the MB102 LED through the `L293D` input clamp diodes (`D6 = HIGH`). Keep MB102 **ON** while running motor sketches.
