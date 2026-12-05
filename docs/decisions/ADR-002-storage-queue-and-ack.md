# ADR-002: Hàng đợi lưu trữ bền vững và cơ chế ACK khi đồng bộ BLE

- **Trạng thái:** Proposed
- **Bối cảnh:** Thiết bị wearable có thể mất kết nối BLE giữa phiên đồng bộ hoặc sập nguồn khi pin yếu; không được phép mất dữ liệu đã đo.

## Quyết định đề xuất

1. Mỗi bản ghi gắn `sequence` tăng dần ổn định và `timestamp_ms`.
2. `storage_manager` lưu bản ghi vào hàng đợi trên Flash ngoài (qua driver HAL `external_flash`).
3. Bản ghi chỉ được đánh dấu `acked` / giải phóng khỏi hàng đợi truyền **sau khi** nhận được ACK hợp lệ từ smartphone (`phone_protocol`).
4. Hỗ trợ khôi phục trạng thái hàng đợi sau reset/mất nguồn và giới hạn số lần retry trong một phiên `TRANSFER` để tránh cạn pin.

## Hệ quả

- Tăng độ tin cậy đồng bộ và cho phép nối tiếp (`resume`) từ bản ghi chưa ACK ở lần kết nối sau.
- Cần thiết kế chống ghi lặp và đảm bảo atomic/journaling khi triển khai driver SPI NOR Flash thực tế.
