# Bench Test Report — Mode D Live Run (`bench_mode_d_20261229_043811.csv`)

## Hardware Under Test
- **Controller:** ELEGOO Mega 2560 R3 (`115200` baud USB serial)
- **Sensor:** `DHT11` 3-pin module on `D2` (`2000 ms` poll interval)
- **Actuators:** `SG90` micro servo (`D9`, `0°–90°`) + `3–6 V` DC motor with fan blade via `L293D` (`D5` PWM, `D6/D7` direction)
- **Power:** ELEGOO MB102 breadboard supply (`5 V` on both rails, common `GND` to Mega)

## Test Progression
1. **`sensor_test.ino`:** Verified live `DHT11` temperature/humidity readings at `2 s` intervals once MB102 rail power was enabled.
2. **`servo_test.ino`:** Verified smooth `SG90` sweep (`0° → 15° → 30° → 45° → 60° → 75° → 90° → 0°`).
3. **`fan_test.ino`:** Verified `L293D` PWM motor ramp from `0% → 100%` (after resolving a loose `L293D` seating contact and missing top-side `Pins 16/13/12` connections).
4. **`cooling_controller.ino` + `python/dashboard.py`:** Live closed-loop Mode `D` run logging `87` samples (`174.65 s`) while applying two warm-breath thermal pulses.

## Quantitative Summary (`data/raw/bench_mode_d_20261229_043811.csv`)

| Metric | Measured Value |
| --- | ---: |
| Mode / Setpoint | Mode `D` / `26.0 °C` |
| Samples / Duration | `87` samples / `174.65 s` |
| Temperature (min / max / mean / std) | `25.80` / `27.80` / `26.82` / `0.43 °C` |
| Humidity range | `18.0% – 70.0% RH` |
| RMSE vs setpoint | `0.93 °C` |
| Fan duty (min / max / overall mean / active mean) | `0%` / `78.4%` (`200 PWM`) / `51.9%` / `55.7%` |
| Damper angle (min / max / mean) | `17°` / `90°` / `38.3°` |
| Pulse 1 peak (`t_rel = 15.9 s`) | `27.8 °C`, `58% RH` → fan `180 PWM` (`70.6%`), damper `49°` |
| Pulse 1 recovery low (`t_rel = 36.1 s`) | `26.1 °C` → fan `120 PWM` (`47.1%`), damper `17°` |
| Pulse 2 peak (`t_rel = 92.4 s`) | `27.4 °C`, `55% RH` → fan `140 PWM` (`54.9%`), damper `41°` |

![Live Mode D Bench Test Analysis](../media/renders/bench_mode_d_analysis.png)

## Real-World Control Observations
- **Closed-loop response:** Starting near `25.8–26.0 °C` (`fan = 0%`), both warm-air disturbances smoothly raised proportional fan duty and opened the servo damper proportionally to temperature error (`T − T_setpoint`), then ramped both back down as temperature returned toward `26.1 °C`.
- **Fail-safe override verified live:** Near `t_rel = 158.7 s`, repeated `DHT11` read timeouts tripped `sensorFaults >= 3`, snapping the damper open to **`90°`** and driving the fan to **`200 PWM` (`78.4%`)** on the subsequent `100 ms` actuator update tick.
- **Improvement spotted from real data:**
  - Upgrade `DHT11` (`±2 °C`, `0.5 Hz` max) to **`DS18B20`** or **`BME280`/`SHT31`** for faster, cleaner thermal feedback without timeout spikes.
  - Apply `appliedFanPwm` immediately inside the fault override path to remove the `1`-sample telemetry lag seen at `t_rel = 158.7 s` and `167.6 s`.
  - Run repeated multi-mode comparison trials (`A` Passive, `B` Constant, `C` Fan-only, `D` Adaptive) inside the 3D-printed duct assembly with an `INA219` current/power sensor.
