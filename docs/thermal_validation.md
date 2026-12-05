# Thermal Validation Plan — VitalBand

> **Trạng thái:** Kế hoạch kiểm thử nhiệt sơ bộ; ngưỡng chấp nhận phải xác định theo tiêu chuẩn an toàn và vật liệu tiếp xúc da.

## 1. Nguyên tắc thiết kế nhiệt

- Đánh giá tổng nhiệt từ MCU, radio BLE, LED cảm biến quang học (nếu có), IC nguồn/sạc, pin và tổn hao PCB.
- Tránh đặt linh kiện tổn hao cao sát vùng tiếp xúc da.
- **Không** dùng nhiệt độ junction của MCU làm đại diện duy nhất cho nhiệt độ bề mặt cổ tay.

## 2. Các kịch bản kiểm thử bắt buộc

1. Trạng thái `SLEEP` / standby.
2. M2 chạy ở cấu hình lấy mẫu lớn nhất dự kiến.
3. BLE truyền liên tục hoặc ở duty cycle cao nhất dự kiến.
4. M2 và BLE hoạt động đồng thời.
5. Pin gần ngưỡng `LOW_BATTERY`.
6. Tình huống sạc theo chính sách sử dụng sản phẩm.
7. Đo tại bề mặt tiếp xúc da và vùng linh kiện nguồn/pin bằng thermocouple hoặc thermal camera đã hiệu chuẩn.
8. Lặp lại trong điều kiện môi trường và vỏ đại diện cho sản phẩm hoàn chỉnh.
