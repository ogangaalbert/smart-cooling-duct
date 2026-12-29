"""Post-experiment analysis & comparison plots for Smart Cooling Duct CSV logs.

Usage:
    python python/experiment_analysis.py
"""

from __future__ import annotations

from pathlib import Path

import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

ROOT = Path(__file__).resolve().parent.parent
RAW_DIR = ROOT / "data" / "raw"
FIG_DIR = ROOT / "figures"
PROCESSED_DIR = ROOT / "data" / "processed"


def summarize_run(csv_path: Path) -> dict[str, object]:
    df = pd.read_csv(csv_path)
    df = df.dropna(subset=["temperature_c"])
    if df.empty:
        return {}
    err = df["temperature_c"] - df["setpoint_c"]
    rmse = float(np.sqrt(np.mean(err ** 2)))
    fan_pct = (df["fan_pwm"] / 255.0) * 100.0
    mode = str(df["mode"].mode().iloc[0]) if not df["mode"].mode().empty else "?"
    return {
        "file": csv_path.name,
        "mode": mode,
        "samples": len(df),
        "duration_s": round(float(df["wall_time_s"].iloc[-1] - df["wall_time_s"].iloc[0]), 1),
        "t_start_c": round(float(df["temperature_c"].iloc[0]), 2),
        "t_end_c": round(float(df["temperature_c"].iloc[-1]), 2),
        "t_max_c": round(float(df["temperature_c"].max()), 2),
        "t_avg_c": round(float(df["temperature_c"].mean()), 2),
        "t_std_c": round(float(df["temperature_c"].std(ddof=0)), 2),
        "rmse_sp_c": round(rmse, 2),
        "avg_fan_pct": round(float(fan_pct.mean()), 1),
        "avg_damper_deg": round(float(df["damper_deg"].mean()), 1),
    }


def main() -> None:
    files = sorted(RAW_DIR.glob("*.csv"))
    if not files:
        print(f"No CSV logs found in {RAW_DIR}. Run data_logger.py or dashboard.py first.")
        return

    FIG_DIR.mkdir(parents=True, exist_ok=True)
    PROCESSED_DIR.mkdir(parents=True, exist_ok=True)

    rows = []
    fig, ax = plt.subplots(figsize=(9.5, 5.2))
    for path in files:
        info = summarize_run(path)
        if not info:
            continue
        rows.append(info)
        df = pd.read_csv(path).dropna(subset=["temperature_c"])
        t_rel = df["wall_time_s"] - df["wall_time_s"].iloc[0]
        ax.plot(t_rel, df["temperature_c"], lw=1.8, label=f"{path.stem} (Mode {info['mode']})")

    summary = pd.DataFrame(rows)
    out_csv = PROCESSED_DIR / "experiment_summary.csv"
    summary.to_csv(out_csv, index=False)
    print(summary.to_string(index=False))
    print(f"\nSaved summary table to {out_csv}")

    ax.set_xlabel("Time (s)")
    ax.set_ylabel("Temperature (°C)")
    ax.set_title("Smart Cooling Duct — Temperature Response Comparison")
    ax.grid(True, alpha=0.3)
    ax.legend(fontsize=8)
    fig.tight_layout()
    out_fig = FIG_DIR / "temperature_comparison.png"
    fig.savefig(out_fig, dpi=160)
    print(f"Saved plot to {out_fig}")


if __name__ == "__main__":
    main()
