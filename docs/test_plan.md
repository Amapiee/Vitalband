# Test Plan — VitalBand

> **Trạng thái:** Kế hoạch kiểm thử phần mềm & phần cứng (Unit, Integration, Hardware Validation).

## 1. Unit Tests (Host GCC — `firmware/vitalband_nrf/tests/unit/`)

- **FSM (`app_fsm`):** Mọi chuyển trạng thái hợp lệ và từ chối chuyển trạng thái không hợp lệ.
- **Protocol Parser (`m2_protocol`, `m1_protocol`, `phone_protocol`):** Gói hợp lệ, sai độ dài, sai magic, sai CRC16, version không hỗ trợ.
- **Sequence & Timestamp (`sensor_manager`, `ring_buffer`, `timestamp`):** Phát hiện mất gói, gói trùng lặp, timestamp không hợp lệ.
- **Storage Queue (`storage_manager`):** Append, đọc bản ghi pending, đánh dấu ACK, mô phỏng mất nguồn giữa chừng.
- **Power Manager (`power_manager`):** Ngưỡng pin thấp, đánh thức, điều khiển bật/tắt M2 qua Load Switch.
- **Data Processor & Kcal Estimator:** Dữ liệu biên, giá trị âm/bất thường, bộ dữ liệu tham chiếu.

## 2. Integration Tests (`firmware/vitalband_nrf/tests/integration/`)

- M3 giao tiếp M2 qua bus đã chốt (SPI + INT + Load Switch).
- M3 nhận trạng thái nguồn từ M1.
- M3 ghi/đọc bản ghi từ External SPI NOR Flash và giữ hàng đợi qua chu kỳ sleep/wakeup.
- Smartphone nhận bản ghi qua BLE, gửi ACK, và tiếp tục từ bản ghi chưa ACK khi reconnect.

## 3. Hardware Validation

- Đo dòng theo từng trạng thái bằng power analyzer.
- Kiểm tra tín hiệu SPI/I2C/UART bằng logic analyzer.
- Đo nhiệt bề mặt tiếp xúc da theo `thermal_validation.md`.
- Đánh giá RF/BLE khi lắp trong vỏ và đeo trên cổ tay giả lập.
