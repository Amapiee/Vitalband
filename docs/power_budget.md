# Power Budget — VitalBand

> **Trạng thái:** Khung theo dõi và đo đạc dòng tiêu thụ; số liệu thực tế cần điền từ đo trên prototype.

## 1. Công thức ước tính sơ bộ

$$
T_{hours} \approx \frac{C_{battery,mAh} \times \eta}{I_{avg,mA}}
$$

Trong đó $\eta$ là hệ số dung lượng khả dụng thực tế (phụ thuộc pin, dòng tải, ngưỡng cắt, nhiệt độ và hiệu suất mạch nguồn M1 — **không dùng hằng số giả định làm cam kết**).

## 2. Bảng theo dõi dòng theo trạng thái FSM

| Trạng thái | Thành phần hoạt động | Dòng đo (mA / uA) | Duty cycle (%) | Hướng tối ưu |
|---|---|---|---|---|
| `SHIP` | System-off / mạch bảo vệ | TBD | — | Giảm dòng rò toàn mạch |
| `SLEEP` | RTC + ngắt đánh thức | TBD | TBD | Dùng interrupt thay polling |
| `READY` | MCU idle + chờ lệnh | TBD | TBD | Giảm clock, tắt ngoại vi dư |
| `MEASUREMENT` | M3 + M2 (Load Switch ON) + xử lý | TBD | TBD | Batch dữ liệu, tối ưu tần số lấy mẫu |
| `REST` | Lấy mẫu thưa hơn (nếu cho phép) | TBD | TBD | Giảm tần số cảm biến |
| `TRANSFER` | M3 + BLE TX/RX + đọc SPI Flash | TBD | TBD | Gom batch, đóng kết nối khi xong |
| `LOW_BATTERY` | Lưu trạng thái an toàn | TBD | — | Tắt M2, dừng retry vô hạn |

## 3. Danh mục bắt buộc đo trên Prototype

- Dòng sleep và dòng chờ BLE.
- Dòng trong lúc đo cảm biến và xử lý dữ liệu.
- Dòng khi advertising, connected và truyền dữ liệu BLE.
- Dòng đỉnh khi radio phát và khi bật Load Switch M2.
- Dòng rò qua Load Switch, IC nguồn, cảm biến, Flash và mạch đo pin.
- Dòng standby khi sạc (nếu hỗ trợ).

Có thể dùng `tools/scripts/power_budget_calc.py` để tính dòng trung bình và thời lượng ước tính từ bảng đo.
