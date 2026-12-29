"""CLI serial data logger for Smart Cooling Duct experiments.

Example:
    python python/data_logger.py --label mode_d_trial1 --mode D --setpoint 26
"""

from __future__ import annotations

import argparse
import csv
import time
from datetime import datetime
from pathlib import Path

from serial_reader import EXPECTED_HEADER, open_serial, parse_telemetry_line

ROOT = Path(__file__).resolve().parent.parent
RAW_DIR = ROOT / "data" / "raw"


def main() -> None:
    parser = argparse.ArgumentParser(description="Log Smart Cooling Duct serial telemetry to CSV.")
    parser.add_argument("--port", default=None, help="Serial port (e.g., COM3). Auto-detected if omitted.")
    parser.add_argument("--baud", type=int, default=115200, help="Baud rate (default: 115200).")
    parser.add_argument("--label", default="bench_run", help="Filename label prefix.")
    parser.add_argument("--mode", choices=["A", "B", "C", "D", "E"], default=None, help="Initial controller mode.")
    parser.add_argument("--setpoint", type=float, default=None, help="Initial setpoint in deg C.")
    parser.add_argument("--duration", type=float, default=0.0, help="Stop after N seconds (0 = until Ctrl+C).")
    args = parser.parse_args()

    RAW_DIR.mkdir(parents=True, exist_ok=True)
    stamp = datetime.now().strftime("%Y%m%d_%H%M%S")
    out_path = RAW_DIR / f"{args.label}_{stamp}.csv"

    ser = open_serial(args.port, args.baud)
    print(f"Connected to {ser.port} @ {args.baud} baud. Logging to {out_path}")
    print("Press Ctrl+C to stop.")

    # Allow Mega auto-reset after serial open
    time.sleep(2.0)
    if args.mode:
        ser.write(f"M:{args.mode}\n".encode("ascii"))
    if args.setpoint is not None:
        ser.write(f"SP:{args.setpoint:.1f}\n".encode("ascii"))

    t_start = time.monotonic()
    count = 0

    with out_path.open("w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)
        writer.writerow(["wall_time_s", *EXPECTED_HEADER])

        try:
            while True:
                if args.duration > 0 and (time.monotonic() - t_start) >= args.duration:
                    break
                raw = ser.readline().decode("utf-8", errors="ignore").strip()
                if not raw:
                    continue
                if raw.startswith("#"):
                    print(raw)
                    continue
                sample = parse_telemetry_line(raw)
                if sample is None:
                    continue
                elapsed = time.monotonic() - t_start
                writer.writerow([f"{elapsed:.2f}", *sample.to_csv_row()])
                f.flush()
                count += 1
                print(
                    f"[{elapsed:6.1f}s] Mode={sample.mode} | T={sample.temperature_c:5.1f} C "
                    f"(SP {sample.setpoint_c:4.1f} C) | RH={sample.humidity_pct:4.1f}% | "
                    f"Fan={sample.fan_pct:5.1f}% ({sample.fan_pwm:3d}) | Damper={sample.damper_deg:2d} deg"
                )
        except KeyboardInterrupt:
            print("\nStopped by user.")
        finally:
            ser.close()

    print(f"Saved {count} samples to {out_path}")


if __name__ == "__main__":
    main()
