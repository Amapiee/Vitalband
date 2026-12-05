#!/usr/bin/env python3
"""
Estimate VitalBand average current and battery runtime using the formula
in VitalBand_README.md Section 8:
    T_hours ~= (C_battery_mAh * eta) / I_avg_mA
"""

import argparse
import json
from pathlib import Path


def calculate_power_budget(data: dict) -> dict:
    cap_mah = float(data["battery_capacity_mah"])
    eta = float(data["usable_capacity_eta"])
    states = data["states"]

    duty_sum = sum(float(s["duty_cycle_percent"]) for s in states)
    if abs(duty_sum - 100.0) > 1e-6:
        raise ValueError(f"State duty cycles must sum to 100%, got {duty_sum:.2f}%")

    avg_current_ma = sum(
        float(s["current_ma"]) * (float(s["duty_cycle_percent"]) / 100.0)
        for s in states
    )
    if avg_current_ma <= 0:
        raise ValueError("Average current must be > 0 mA")

    runtime_hours = (cap_mah * eta) / avg_current_ma
    return {
        "battery_capacity_mah": cap_mah,
        "usable_capacity_eta": eta,
        "average_current_ma": round(avg_current_ma, 4),
        "estimated_runtime_hours": round(runtime_hours, 2),
        "estimated_runtime_days": round(runtime_hours / 24.0, 2),
    }


def main() -> None:
    parser = argparse.ArgumentParser(description="VitalBand power budget calculator")
    parser.add_argument(
        "input_json",
        nargs="?",
        default=str(Path(__file__).resolve().parents[1] / "test_data" / "sample_power_budget.json"),
        help="Path to power budget JSON file",
    )
    args = parser.parse_args()

    with open(args.input_json, "r", encoding="utf-8") as f:
        data = json.load(f)

    result = calculate_power_budget(data)
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
