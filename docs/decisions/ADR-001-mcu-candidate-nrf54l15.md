# ADR-001: Ứng viên MCU trung tâm M3 (nRF54L15 vs nRF52840 / STM32)

- **Trạng thái:** Proposed (đang đánh giá)
- **Bối cảnh:** Tài liệu M3 hiện tại mô tả **nRF52840** làm MCU trung tâm.

## Đề xuất khởi đầu

1. Chọn **nRF52840** làm ứng viên chính M3 để khởi tạo firmware trên nền **Nordic nRF Connect SDK (NCS) / Zephyr RTOS**.
2. Không đưa **STM32** vào từ đầu nếu nRF54L15 đáp ứng đủ điều phối, BLE và xử lý; chỉ thêm STM32 khi có yêu cầu tách biệt rõ ràng cho M2.

## Hệ quả

- Cấu trúc firmware tách biệt hoàn toàn logic khỏi driver phần cứng để chuyển đổi giữa `nrf54l15` và `nrf52840` mà không sửa `app/` hay `services/`.
- Cần hoàn tất so sánh BOM, dòng tiêu thụ, RF và SDK trước khi chốt PCB.
