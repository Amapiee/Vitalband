# Hardware Architecture — VitalBand

> **Trạng thái:** Kiến trúc mức khối chưa chốt linh kiện cuối cùng.

## 1. Bảng quyết định phần cứng mở

| Khối | Phương án đang cân nhắc | Việc cần làm |
|---|---|---|
| **M3 – MCU** | nRF52840  | So sánh BOM, tiêu thụ điện, SDK, kích thước module và RF |
| **MCU phụ** | STM32 (tùy chọn) | Chỉ bổ sung nếu M2 cần bộ điều khiển riêng |
| **M1 – Power** | IC sạc + bảo vệ pin + fuel gauge/ADC | Chốt IC cụ thể và giao tiếp với M3 (I2C, GPIO/ADC hoặc UART) |
| **M2 – Sensor** | Cảm biến vận động & sinh học | Chốt part cảm biến, điện áp, tốc độ lấy mẫu |
| **External Flash** | SPI NOR Flash (tài liệu hiện ghi 32 MB) | Xác minh 32 MB vs 32 Mbit, chọn part và dòng standby |
| **Clock / RTC** | LFXO 32.768 kHz hoặc RTC nội | Chốt sai số timestamp khi ngủ |
| **Anten** | Anten 2.4 GHz + matching hoặc module RF tích hợp | Kiểm tra keep-out, ảnh hưởng pin/vỏ/cổ tay |
| **Pin** | Li-Po / Li-ion wearable | Chốt kích thước, dung lượng, mạch bảo vệ |

## 2. Nguyên tắc thiết kế PCB & RF

- Tách miền nguồn hợp lý; có **Load Switch** cắt nguồn hoàn toàn M2 khi ở `SHIP` / `SLEEP` / `LOW_BATTERY` / `FAULT`.
- Đảm bảo antenna keep-out và ground plane theo reference design của Nordic.
- Bố trí test point cho bus SPI/I2C/UART, đường nguồn M2 và điểm đo dòng từng nhánh.
