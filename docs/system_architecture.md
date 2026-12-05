# System Architecture — VitalBand

> **Trạng thái:** Đề xuất khởi đầu (Prototype architecture).

## 1. Kiến trúc khối logic

- **M1 (Power):** Pin, mạch sạc, bảo vệ pin, đo pin và báo trạng thái nguồn cho M3.
- **M2 (Sensor):** Cảm biến vận động và sinh học, được cấp nguồn qua **Load Switch** điều khiển bởi M3.
- **M3 (Main Controller):** Ứng viên chính **nRF54L15** (NCS/Zephyr RTOS); điều phối FSM, xử lý dữ liệu, lưu trữ Flash ngoài và giao tiếp BLE với smartphone.
- **External Storage:** SPI NOR Flash lưu dữ liệu thô, kết quả xử lý và hàng đợi chưa đồng bộ.
- **UI:** Button & LED trạng thái.

## 2. Kiến trúc phân lớp Firmware (`firmware/vitalband_nrf`)

| Tầng | Thành phần | Trách nhiệm |
|---|---|---|
| **Application** | `app_controller`, `app_fsm`, `app_events`, `app_config` | Quản lý trạng thái (`SHIP`..`FAULT`) và luồng sự kiện; không gọi trực tiếp SPI/GPIO |
| **Service** | `power_manager`, `sensor_manager`, `data_processor`, `kcal_estimator`, `storage_manager`, `ble_manager`, `diagnostics` | Logic nghiệp vụ độc lập phần cứng |
| **Protocol** | `m1_protocol`, `m2_protocol`, `phone_protocol` | Đóng/mở gói tin, kiểm tra version, length, CRC, sequence |
| **Driver / HAL** | `m2_spi_driver`, `external_flash`, `load_switch`, `battery_monitor`, `ui_driver` | Truy cập ngoại vi qua Zephyr DeviceTree hoặc mock trên host |
| **Utils** | `ring_buffer`, `crc`, `timestamp` | Cấu trúc dữ liệu dùng chung, CRC16-CCITT, quản lý thời gian |

## 3. Nguyên tắc vận hành

- **Event-driven:** ISR và BLE callback chỉ đẩy sự kiện vào queue, không thực hiện xử lý nặng trong ngữ cảnh ngắt.
- **Tối thiểu thread:** Dùng event queue/workqueue; chỉ tách thread khi có yêu cầu thời gian thực rõ ràng.
- **An toàn dữ liệu:** Chỉ đánh dấu bản ghi đã đồng bộ sau khi nhận ACK xác định rõ `sequence` hoặc phạm vi `sequence`.
