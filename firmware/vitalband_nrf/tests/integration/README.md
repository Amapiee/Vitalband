# Integration Tests — VitalBand

Các bài kiểm thử tích hợp phần cứng (Zephyr ztest / Twister trên DK `nrf54l15dk/nrf54l15/cpuapp` hoặc `nrf52840dk/nrf52840`):

1. Giao tiếp M3 ↔ M2 qua SPI + INT + Load Switch.
2. Đọc trạng thái nguồn từ M1 (I2C/ADC).
3. Đọc/ghi SPI NOR Flash ngoài và duy trì hàng đợi qua sleep/wakeup.
4. Truyền dữ liệu BLE tới smartphone, xử lý ACK và nối tiếp sau khi mất kết nối.
