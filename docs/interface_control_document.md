# Interface Control Document (ICD) — VitalBand

> **Trạng thái:** Khung giao tiếp dự kiến; cần chốt điện áp, tốc độ và pinout cùng thiết kế phần cứng.

## 1. Giao diện M3 ↔ M2 (Sensor)

- **Bus dự kiến:** SPI + ngắt `INT` + điều khiển nguồn `EN_SENS` (qua Load Switch) + `RESET` (tùy chọn).
- **Cần chốt:** mức logic (1.8V / 3.3V), SPI mode/clock, kích thước frame tối đa, timeout phản hồi và cơ chế khôi phục khi treo bus.

## 2. Giao diện M3 ↔ M1 (Power)

- **Bus dự kiến:** Chưa chốt (cân nhắc I2C, GPIO/ADC hoặc UART tùy IC nguồn/sạc).
- **Dữ liệu cần truyền:** điện áp pin (`mV`), phần trăm pin (hoặc `-1` nếu chưa hợp lệ), trạng thái đang sạc, cảnh báo pin thấp/quá nhiệt.

## 3. Giao diện M3 ↔ External Flash

- **Bus dự kiến:** SPI (hoặc QSPI tùy part được chọn).
- **Yêu cầu:** hỗ trợ đọc/ghi page, xóa sector, deep power-down khi không truyền/ghi dữ liệu.

## 4. Giao diện M3 ↔ UI

- **Input:** Nút nhấn (đánh thức từ `SLEEP`, bắt đầu/tạm dừng phiên đo, kích hoạt đồng bộ).
- **Output:** LED trạng thái (chỉ báo kết nối BLE, sạc, pin thấp, lỗi).
