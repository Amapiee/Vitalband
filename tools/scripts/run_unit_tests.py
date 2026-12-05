#!/usr/bin/env python3
"""Compile and execute all VitalBand C unit tests on host using gcc."""

from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
FW_DIR = ROOT / "firmware" / "vitalband_nrf"
BUILD_DIR = FW_DIR / "build_unit_tests"

FW_SOURCES = [
    FW_DIR / "src/app/app_config.c",
    FW_DIR / "src/app/app_events.c",
    FW_DIR / "src/app/app_fsm.c",
    FW_DIR / "src/app/app_controller.c",
    FW_DIR / "src/services/power_manager.c",
    FW_DIR / "src/services/sensor_manager.c",
    FW_DIR / "src/services/data_processor.c",
    FW_DIR / "src/services/kcal_estimator.c",
    FW_DIR / "src/services/storage_manager.c",
    FW_DIR / "src/services/ble_manager.c",
    FW_DIR / "src/services/diagnostics.c",
    FW_DIR / "src/protocols/m1_protocol.c",
    FW_DIR / "src/protocols/m2_protocol.c",
    FW_DIR / "src/protocols/phone_protocol.c",
    FW_DIR / "src/drivers/m2_spi_driver.c",
    FW_DIR / "src/drivers/external_flash.c",
    FW_DIR / "src/drivers/load_switch.c",
    FW_DIR / "src/drivers/battery_monitor.c",
    FW_DIR / "src/drivers/ui_driver.c",
    FW_DIR / "src/utils/ring_buffer.c",
    FW_DIR / "src/utils/crc.c",
    FW_DIR / "src/utils/timestamp.c",
]

TEST_SOURCES = sorted((FW_DIR / "tests" / "unit").glob("test_*.c"))


def main() -> int:
    if not TEST_SOURCES:
        print("No unit test files found in", FW_DIR / "tests" / "unit")
        return 1

    BUILD_DIR.mkdir(parents=True, exist_ok=True)
    exe_path = BUILD_DIR / "vitalband_unit_tests.exe"

    cmd = [
        "gcc",
        "-std=c11",
        "-Wall",
        "-Wextra",
        "-Werror",
        "-I",
        str(FW_DIR / "include"),
        "-I",
        str(FW_DIR / "tests" / "unit"),
        *[str(p) for p in FW_SOURCES],
        *[str(p) for p in TEST_SOURCES],
        "-o",
        str(exe_path),
    ]

    print("Compiling unit tests...")
    res = subprocess.run(cmd, cwd=ROOT)
    if res.returncode != 0:
        return res.returncode

    print("Running unit tests...")
    run_res = subprocess.run([str(exe_path)], cwd=ROOT)
    return run_res.returncode


if __name__ == "__main__":
    sys.exit(main())
