# VitalBand

Repository phát triển phần cứng và firmware cho thiết bị wearable đeo cổ tay **VitalBand**.

> Tài liệu gốc định hướng dự án: [VitalBand_README.md](VitalBand_README.md)

## Trạng thái hiện tại

- **Giai đoạn:** Xác định yêu cầu, kiến trúc và prototype firmware nền tảng.
- **MCU ứng viên chính (M3):** Nordic **nRF54L15** (với phương án dự phòng **nRF52840**; STM32 phụ chỉ bổ sung khi có yêu cầu rõ ràng).
- **Nền tảng firmware:** Nordic nRF Connect SDK (NCS) / Zephyr RTOS (`firmware/vitalband_nrf/`), kèm lớp trừu tượng phần cứng cho phép biên dịch và chạy unit test trên host bằng `gcc`.

## Cấu trúc thư mục

- `docs/` — Tài liệu yêu cầu, kiến trúc hệ thống, phần cứng, giao thức, power budget, kiểm thử nhiệt, test plan và ADR (`docs/decisions/`).
- `firmware/vitalband_nrf/` — Project firmware Zephyr/NCS theo kiến trúc phân lớp (`app`, `services`, `protocols`, `drivers`, `utils`, `tests`).
- `hardware/` — Yêu cầu phần cứng, schematics, PCB, BOM và cơ khí.
- `tools/` — Script chạy unit test trên host, công cụ tính power budget và dữ liệu kiểm thử mẫu.

## Chạy Unit Test trên Host (GCC)

```bash
python tools/scripts/run_unit_tests.py
```

Hoặc build trực tiếp cho nRF Connect SDK (khi đã cài `west` / NCS):

```bash
cd firmware/vitalband_nrf
west build -b nrf54l15dk/nrf54l15/cpuapp
```
