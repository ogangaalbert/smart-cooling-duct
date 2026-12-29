"""Real-time Matplotlib dashboard & CSV logger for Smart Cooling Duct.

Usage:
    python python/dashboard.py --label trial1 --mode D --setpoint 26
    python python/dashboard.py --simulate   # Demo mode without hardware connected
"""

from __future__ import annotations

import argparse
import csv
import math
import random
import time
from collections import deque
from datetime import datetime
from pathlib import Path

import matplotlib.animation as animation
import matplotlib.pyplot as plt

from serial_reader import EXPECTED_HEADER, TelemetrySample, open_serial, parse_telemetry_line

ROOT = Path(__file__).resolve().parent.parent
RAW_DIR = ROOT / "data" / "raw"


def make_sim_sample(t_s: float, setpoint_c: float, mode: str) -> TelemetrySample:
    """Synthetic cooling-curve sample used only when --simulate is passed."""
    base = setpoint_c + 6.0 * math.exp(-t_s / 45.0) + random.uniform(-0.15, 0.15)
    err = base - setpoint_c
    if mode == "A":
        pwm, damper = 0, 90
    elif mode == "B":
        pwm, damper = 180, 90
    elif mode == "C":
        pwm = int(max(0, min(255, 95 + 50 * max(0.0, err))))
        damper = 90
    else:
        pwm = int(max(0, min(255, 95 + 50 * max(0.0, err))))
        damper = int(max(15, min(90, 15 + 75 * max(0.0, min(1.0, err / 4.0)))))
    return TelemetrySample(
        timestamp_ms=int(t_s * 1000),
        temperature_c=base,
        humidity_pct=42.0 + random.uniform(-0.5, 0.5),
        setpoint_c=setpoint_c,
        fan_pwm=pwm,
        damper_deg=damper,
        mode=mode,
    )


def main() -> None:
    parser = argparse.ArgumentParser(description="Live Smart Cooling Duct dashboard.")
    parser.add_argument("--port", default=None, help="Serial port (auto-detected if omitted).")
    parser.add_argument("--baud", type=int, default=115200)
    parser.add_argument("--label", default="live_run")
    parser.add_argument("--mode", choices=["A", "B", "C", "D", "E"], default="D")
    parser.add_argument("--setpoint", type=float, default=26.0)
    parser.add_argument("--window", type=int, default=120, help="Number of recent samples plotted.")
    parser.add_argument("--simulate", action="store_true", help="Run synthetic demo without Arduino.")
    args = parser.parse_args()

    RAW_DIR.mkdir(parents=True, exist_ok=True)
    stamp = datetime.now().strftime("%Y%m%d_%H%M%S")
    out_path = RAW_DIR / f"{args.label}_{'sim_' if args.simulate else ''}{stamp}.csv"

    ser = None
    if not args.simulate:
        ser = open_serial(args.port, args.baud)
        print(f"Connected to {ser.port} @ {args.baud} baud. Logging to {out_path}")
        time.sleep(2.0)
        ser.write(f"M:{args.mode}\n".encode("ascii"))
        ser.write(f"SP:{args.setpoint:.1f}\n".encode("ascii"))
    else:
        print(f"SIMULATION mode (no hardware). Logging to {out_path}")

    times: deque[float] = deque(maxlen=args.window)
    temps: deque[float] = deque(maxlen=args.window)
    sps: deque[float] = deque(maxlen=args.window)
    fans: deque[float] = deque(maxlen=args.window)
    dampers: deque[int] = deque(maxlen=args.window)

    t0 = time.monotonic()
    csv_file = out_path.open("w", newline="", encoding="utf-8")
    writer = csv.writer(csv_file)
    writer.writerow(["wall_time_s", *EXPECTED_HEADER])

    fig, (ax_t, ax_a) = plt.subplots(2, 1, figsize=(9.5, 6.2), sharex=True)
    fig.canvas.manager.set_window_title("Smart Cooling Duct — Live Dashboard")

    (line_temp,) = ax_t.plot([], [], color="#e11d48", lw=2.2, label="Temperature (°C)")
    (line_sp,) = ax_t.plot([], [], color="#0f766e", lw=1.6, ls="--", label="Setpoint (°C)")
    ax_t.set_ylabel("Temperature (°C)")
    ax_t.grid(True, alpha=0.3)
    ax_t.legend(loc="upper right")

    (line_fan,) = ax_a.plot([], [], color="#2563eb", lw=2.0, label="Fan Duty (%)")
    (line_damp,) = ax_a.plot([], [], color="#d97706", lw=2.0, label="Damper Angle (°)")
    ax_a.set_xlabel("Elapsed Time (s)")
    ax_a.set_ylabel("Duty (%) / Angle (°)")
    ax_a.set_ylim(-5, 105)
    ax_a.grid(True, alpha=0.3)
    ax_a.legend(loc="upper right")

    title_text = fig.suptitle(f"Smart Cooling Duct — Mode {args.mode} | Waiting for data...")

    def update(_frame: int):
        sample = None
        if args.simulate:
            sample = make_sim_sample(time.monotonic() - t0, args.setpoint, args.mode)
        else:
            assert ser is not None
            raw = ser.readline().decode("utf-8", errors="ignore").strip()
            if raw.startswith("#"):
                print(raw)
            else:
                sample = parse_telemetry_line(raw)

        if sample is not None:
            elapsed = time.monotonic() - t0
            writer.writerow([f"{elapsed:.2f}", *sample.to_csv_row()])
            csv_file.flush()

            times.append(elapsed)
            temps.append(sample.temperature_c)
            sps.append(sample.setpoint_c)
            fans.append(sample.fan_pct)
            dampers.append(sample.damper_deg)

            line_temp.set_data(times, temps)
            line_sp.set_data(times, sps)
            line_fan.set_data(times, fans)
            line_damp.set_data(times, dampers)

            ax_t.relim()
            ax_t.autoscale_view()
            ax_a.set_xlim(max(0.0, times[0]), max(10.0, times[-1] + 2.0))
            title_text.set_text(
                f"Mode {sample.mode} | T={sample.temperature_c:.1f} °C | "
                f"RH={sample.humidity_pct:.1f}% | Fan={sample.fan_pct:.0f}% | Damper={sample.damper_deg}°"
            )

        return line_temp, line_sp, line_fan, line_damp, title_text

    interval_ms = 1000 if args.simulate else 500
    _ani = animation.FuncAnimation(fig, update, interval=interval_ms, blit=False, cache_frame_data=False)

    try:
        plt.tight_layout(rect=[0, 0, 1, 0.94])
        plt.show()
    finally:
        csv_file.close()
        if ser is not None and ser.is_open:
            ser.close()
        print(f"Log saved to {out_path}")


if __name__ == "__main__":
    main()
