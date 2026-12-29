"""Serial port auto-detection and telemetry parsing for Smart Cooling Duct."""

from __future__ import annotations

from dataclasses import dataclass
from typing import Optional

import serial
from serial.tools import list_ports

EXPECTED_HEADER = [
    "timestamp_ms",
    "temperature_c",
    "humidity_pct",
    "setpoint_c",
    "fan_pwm",
    "damper_deg",
    "mode",
]


@dataclass
class TelemetrySample:
    timestamp_ms: int
    temperature_c: float
    humidity_pct: float
    setpoint_c: float
    fan_pwm: int
    damper_deg: int
    mode: str

    @property
    def fan_pct(self) -> float:
        return (self.fan_pwm / 255.0) * 100.0

    def to_csv_row(self) -> list[object]:
        return [
            self.timestamp_ms,
            f"{self.temperature_c:.2f}" if self.temperature_c == self.temperature_c else "NAN",
            f"{self.humidity_pct:.2f}" if self.humidity_pct == self.humidity_pct else "NAN",
            f"{self.setpoint_c:.2f}",
            self.fan_pwm,
            self.damper_deg,
            self.mode,
        ]


def detect_arduino_port() -> Optional[str]:
    """Return the most likely Arduino Mega / UNO serial port, or None."""
    keywords = ("arduino", "elegoo", "mega", "ch340", "usb serial", "acm", "usbmodem")
    ports = list(list_ports.comports())
    for p in ports:
        desc = f"{p.description} {p.manufacturer or ''}".lower()
        if any(k in desc for k in keywords):
            return p.device
    return ports[0].device if ports else None


def parse_telemetry_line(line: str) -> Optional[TelemetrySample]:
    """Parse one CSV line from cooling_controller.ino; ignore comments/headers."""
    text = line.strip()
    if not text or text.startswith("#") or text.startswith("timestamp_ms"):
        return None
    parts = [p.strip() for p in text.split(",")]
    if len(parts) != len(EXPECTED_HEADER):
        return None
    try:
        ts = int(parts[0])
        temp = float("nan") if parts[1].upper() == "NAN" else float(parts[1])
        hum = float("nan") if parts[2].upper() == "NAN" else float(parts[2])
        sp = float(parts[3])
        fan = int(parts[4])
        damper = int(parts[5])
        mode = parts[6][:1].upper() or "D"
    except ValueError:
        return None
    return TelemetrySample(
        timestamp_ms=ts,
        temperature_c=temp,
        humidity_pct=hum,
        setpoint_c=sp,
        fan_pwm=fan,
        damper_deg=damper,
        mode=mode,
    )


def open_serial(port: Optional[str] = None, baud: int = 115200, timeout: float = 2.5) -> serial.Serial:
    """Open serial connection to the Arduino Mega (auto-detects port if omitted)."""
    chosen = port or detect_arduino_port()
    if not chosen:
        raise RuntimeError(
            "No serial ports found. Plug in the Arduino Mega USB cable and try again (or pass --port COMx)."
        )
    return serial.Serial(chosen, baudrate=baud, timeout=timeout)
