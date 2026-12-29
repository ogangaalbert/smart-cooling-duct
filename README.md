# Adaptive Thermal Management & Intelligent Airflow Control System

**SolidWorks CAD (`v01`) · ELEGOO Mega 2560 R3 Firmware · Live Python Telemetry & Closed-Loop Control**

A compact, modular cooling duct prototype combining parametric mechanical CAD, a verified `0°–90°` butterfly damper motion study, embedded C++ feedback control (Modes `A–E`), a real-time Python/Matplotlib dashboard, and live bench validation logging.

![Smart Cooling Duct v01 — Isometric Front](media/renders/cooling_duct_v01_iso_front.png)

---

## System Overview

**Primary Engineering Question:** *Can an adaptive airflow control system (fan PWM + servo-actuated butterfly damper) maintain a target temperature while reducing unnecessary fan operation relative to constant-speed cooling?*

- **Mechanical CAD (`v01`):** `10` printable SolidWorks parts (`STEP AP214` + binary `mm` `STL`, `0` zero-area triangles) + `3` nominal reference hardware parts + `A3` third-angle engineering drawing (`1:2` scale)
- **Interference & Motion Verification:** **`0` interferences** across all `13` parts; butterfly damper swept **`90° → 0°` in `13` steps (`7.5°`)** with **`0` mate errors** and **`0` interferences**
- **Embedded Bench Prototype:** **ELEGOO Mega 2560 R3**, `DHT11` 3-pin sensor (`D2`), `SG90` micro servo (`D9`), `L293D` H-bridge motor driver (`D5/D6/D7`), `3–6 V` DC motor + fan blade, and `MB102` regulated `5 V` breadboard power supply
- **Python Software Stack:** auto-detecting serial reader, CLI CSV logger, live Matplotlib dashboard (`--simulate` supported), and post-run analysis script

---

## CAD `v01` & Damper Motion Study

| Isometric Back | Exploded View (`10` steps) | Engineering Drawing (`A3`, `1:2`) |
| :---: | :---: | :---: |
| ![Iso Back](media/renders/cooling_duct_v01_iso_back.png) | ![Exploded View](media/renders/cooling_duct_v01_exploded.png) | ![Engineering Drawing](media/renders/cooling_duct_v01_drawing.png) |

![Butterfly Damper Motion Study (90° Closed → 0° Open)](media/videos/cooling_duct_v01_motion.gif)

Full CAD specifications, measured volumes/bounding boxes, mate state, and pre-print caliper checks: [`documentation/cad_summary.md`](documentation/cad_summary.md).

---

## Bench Build Progression

| 1. Mega & Breadboard | 2. MB102 5 V Power | 3. DHT11 + SG90 Servo | 4. L293D Driver | 5. Full Bench Setup |
| :---: | :---: | :---: | :---: | :---: |
| ![Step 1](media/photos/01-mega-breadboard-start.jpg) | ![Step 2](media/photos/02-mb102-power-module.jpg) | ![Step 3](media/photos/03-dht11-sg90-placed.jpg) | ![Step 4](media/photos/04-l293d-driver-wired.jpg) | ![Step 5](media/photos/05-complete-bench-prototype.jpg) |

Full pin-by-pin wiring map & safety checklist: [`documentation/wiring_diagram.md`](documentation/wiring_diagram.md).

---

## Live Mode `D` Bench Verification

Verified incrementally across **4 tests**: `sensor_test.ino` (`DHT11` @ `2 s`) → `servo_test.ino` (`0°–90°` sweep) → `fan_test.ino` (`0%–100%` PWM) → `cooling_controller.ino` + `python/dashboard.py`.

| Metric | Measured Result (`bench_mode_d_20261229_043811.csv`) |
| --- | ---: |
| Control Mode / Setpoint | Mode `D` (Adaptive Fan + Damper) / `26.0 °C` |
| Samples / Duration | `87` samples / `174.65 s` |
| Temperature (min / max / mean / std) | `25.80` / `27.80` / `26.82` / `0.43 °C` |
| Humidity Range | `18.0% – 70.0% RH` |
| RMSE vs Setpoint | `0.93 °C` |
| Fan Duty (mean / active mean / max) | `51.9%` / `55.7%` / `78.4%` (`200 PWM`) |
| Damper Angle (min / max / mean) | `17°` / `90°` / `38.3°` |

![Live Mode D Bench Test Analysis](media/renders/bench_mode_d_analysis.png)

During two warm-breath thermal pulses (`27.8 °C` and `27.4 °C`), the controller ramped fan duty and opened the damper proportionally to temperature error (`T − T_setpoint`), then recovered back toward `26.1 °C`. Near `t = 158.7 s`, repeated `DHT11` timeouts triggered the **fail-safe override** (`damper → 90°`, `fan → 200 PWM / 78.4%`). Full breakdown: [`documentation/bench_test_report.md`](documentation/bench_test_report.md).

### Demo Videos (`media/videos/`)
- [`dashboard-live-recording.mp4`](media/videos/dashboard-live-recording.mp4) — real-time Python dashboard screen recording (`0.42 MB`)
- [`bench-full-system-demo.mp4`](media/videos/bench-full-system-demo.mp4) — hardware + live dashboard running together
- [`bench-fan-servo-demo.mp4`](media/videos/bench-fan-servo-demo.mp4) — spinning fan blade & SG90 servo close-up
- [`arduino-serial-demo.mp4`](media/videos/arduino-serial-demo.mp4) — Arduino IDE Serial Monitor live readings
- [`cooling_duct_v01_motion.mp4`](media/videos/cooling_duct_v01_motion.mp4) — SolidWorks `0°–90°` damper motion study

---

## Quick Start

### 1. Upload Firmware (Arduino IDE)
- Select **Tools → Board → `Arduino Mega or Mega 2560`**
- Install **`DHT sensor library` by Adafruit** *(+ `Adafruit Unified Sensor`)*
- Open and upload in sequence:
  1. `firmware/sensor_test/sensor_test.ino`
  2. `firmware/servo_test/servo_test.ino`
  3. `firmware/fan_test/fan_test.ino`
  4. `firmware/cooling_controller/cooling_controller.ino`

**Serial commands (`115200` baud, newline-terminated):** `M:A`..`M:E` · `SP:26.0` · `FAN:180` · `CONST:180` · `DAMP:45` · `KP:50` · `HELP`

### 2. Run Python Dashboard & Analysis
```powershell
pip install -r requirements.txt
python python/dashboard.py --label bench_mode_d --mode D --setpoint 26
# Offline demo without hardware:
python python/dashboard.py --simulate
# Summary CSV & comparison plot:
python python/experiment_analysis.py
```

---

## Repository Structure

```text
smart-cooling-duct/
├── cad/
│   ├── native_parts/        # 10 editable SolidWorks .SLDPRT files
│   ├── assemblies/          # cooling_duct_v01.SLDASM (0 interferences)
│   ├── hardware_reference/  # ref_fan_40mm, sg90_reference, ref_arduino_uno
│   ├── step/                # Individual + full-assembly STEP AP214 files
│   ├── stl/                 # Binary mm STLs (0 zero-area triangles)
│   └── drawings/            # A3 .SLDDRW & PDF engineering drawing
├── firmware/                # sensor_test, servo_test, fan_test, cooling_controller
├── python/                  # serial_reader, data_logger, dashboard, experiment_analysis
├── data/
│   ├── raw/                 # bench_mode_d_20261229_043811.csv (87 samples)
│   └── processed/           # experiment_summary.csv
├── documentation/           # cad_summary, bill_of_materials, wiring_diagram, bench_test_report
└── media/
    ├── renders/             # CAD renders, A3 drawing PNG, Mode D analysis plot
    ├── photos/              # 5-step build progression + live dashboard screenshot
    └── videos/              # Compressed H.264 demo clips + damper motion GIF/MP4
```

---

## Future Improvements
- Caliper-verify actual `40 mm` axial fan, `SG90`, and `Mega 2560` / `UNO R3` dimensions; test-print pivot/pocket coupons and print the duct in PETG/ABS for heated tests.
- Upgrade `DHT11` (`±2 °C`, `0.5 Hz`) to **`DS18B20`** or **`SHT31`/`BME280`** and flush `appliedFanPwm` immediately inside the fault-override path to eliminate the 1-sample lag.
- Add **`INA219` voltage/current sensing** and run repeated multi-trial comparisons across Modes `A` (Passive), `B` (Constant), `C` (Fan-only), and `D` (Adaptive) to quantify actual energy savings.
- Fit the lumped first-order thermal model (`mc_p dT/dt = Q̇_in − hA(T − T_amb)`) to duct cooling curves in `simulation/`.
