# Data Protocol Specification — VitalBand

> **Trạng thái:** Draft v1 cho prototype (`firmware/vitalband_nrf/include/protocols/`).

## 1. Nguyên tắc chung

- Mọi gói tin giao tiếp đều phải có: **Magic/Sync**, **Protocol Version**, **Payload Length** giới hạn, **Sequence Number**, và **CRC16-CCITT** (poly `0x1021`, init `0xFFFF`).
- Kiểm tra chặt chẽ version, độ dài tối thiểu/tối đa và CRC trước khi đưa vào `sensor_manager` hoặc xử lý lệnh.

## 2. Khung gói tin M2 → M3 (Prototype Frame)

| Offset | Kích thước | Trường | Mô tả |
|---|---|---|---|
| 0 | 2 B | `magic` | `0x5642` (`'V' 'B'`) |
| 2 | 1 B | `version` | Phiên bản giao thức (`0x01`) |
| 3 | 1 B | `flags` | Cờ trạng thái gói |
| 4 | 2 B | `data_type` | Loại dữ liệu cảm biến |
| 6 | 4 B | `sequence` | Số thứ tự tăng dần |
| 10 | 8 B | `timestamp_ms` | Mốc thời gian ms |
| 18 | 2 B | `payload_len` | Độ dài payload (0..32 bytes cho prototype) |
| 20 | `payload_len` | `payload` | Dữ liệu cảm biến (tối đa 8 x `int32_t`) |
| 20+N | 2 B | `crc16` | CRC16-CCITT tính từ byte 0 đến hết `payload` |

## 3. Quy tắc đồng bộ & ACK với Smartphone (`phone_protocol`)

- Mỗi bản ghi lưu trữ mang `sequence` duy nhất tăng dần.
- Bản ghi chưa nhận được ACK (`PHONE_CMD_ACK` với `acked_sequence` hoặc khoảng `[start_seq, end_seq]`) **tuyệt đối không được xóa** khỏi hàng đợi Flash.
- Khi mất kết nối BLE giữa chừng, phiên tiếp theo đọc từ con trỏ chưa ACK đầu tiên.
- Có giới hạn số lần retry mỗi phiên đồng bộ để bảo vệ pin; vượt quá giới hạn sẽ tạm hoãn phiên đồng bộ nhưng vẫn giữ nguyên dữ liệu.
