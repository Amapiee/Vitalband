# Product Requirements Document (PRD) — VitalBand

> **Trạng thái:** Draft — đang thu thập và chốt yêu cầu (Giai đoạn 1).

## 1. Mục tiêu sản phẩm

VitalBand là thiết bị đeo cổ tay thu thập dữ liệu vận động và sinh học, xử lý trên thiết bị (bao gồm ước tính kcal), lưu trữ cục bộ an toàn và đồng bộ với smartphone qua BLE.

## 2. Trụ cột thiết kế

1. **An toàn & độ tin cậy:** kiểm soát nhiệt độ bề mặt tiếp xúc da, bảo vệ pin, nguồn và xử lý lỗi firmware (`FAULT`, `LOW_BATTERY`).
2. **Thời lượng pin:** tối ưu dòng tiêu thụ theo từng trạng thái hoạt động (`SHIP`, `SLEEP`, `READY`, `MEASUREMENT`, `REST`, `TRANSFER`).
3. **Kích thước & sự thoải mái:** tối giản diện tích PCB, số linh kiện và thể tích pin mà vẫn đảm bảo RF và chất lượng đo cảm biến.
4. **Chất lượng dữ liệu:** gắn timestamp ổn định, kiểm tra CRC/tính hợp lệ và bảo toàn hàng đợi chưa ACK.
5. **Khả năng mở rộng:** phần mềm tách lớp rõ ràng để có thể thay đổi cảm biến (M2), mạch nguồn (M1) hoặc MCU (M3).

## 3. Phạm vi chức năng

- Thu nhận dữ liệu vận động và sinh học từ M2.
- Theo dõi trạng thái pin, sạc và nguồn từ M1.
- Điều khiển bật/tắt nguồn M2 qua load switch.
- Chuẩn hóa dữ liệu và ước tính năng lượng tiêu thụ (kcal).
- Lưu bản ghi và hàng đợi đồng bộ vào bộ nhớ ngoài (SPI NOR Flash).
- Đồng bộ bản ghi qua BLE tới smartphone; chỉ xóa khỏi hàng đợi sau khi nhận ACK hợp lệ.

## 4. Các hạng mục cần chốt (Open Items)

| Hạng mục | Trạng thái | Cần xác định |
|---|---|---|
| Chỉ số sinh học & thuật toán kcal | Chưa chốt | Danh sách metric, tần số lấy mẫu, độ chính xác mục tiêu |
| Chế độ đeo | Chưa chốt | Đeo liên tục 24/7 hay chỉ khi tập luyện |
| Mục tiêu pin & cơ khí | Chưa chốt | Thời lượng pin mục tiêu, dung lượng pin, kích thước/trọng lượng tối đa |
| Màn hình / UI | Chưa chốt | Số nút nhấn, LED trạng thái; không mặc định có màn hình |
| Dữ liệu đồng bộ App | Chưa chốt | Schema bản ghi gửi smartphone, tần suất đồng bộ |
| Yêu cầu an toàn / chứng nhận | Chưa chốt | Giới hạn nhiệt bề mặt theo tiêu chuẩn áp dụng; prototype không dùng cho chẩn đoán y tế |
