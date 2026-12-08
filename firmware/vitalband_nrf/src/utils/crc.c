#include "utils/vb_utils.h"

/**
 * Tính CRC16-CCITT (poly 0x1021, init 0xFFFF, không reflect in/out).
 * Dùng để kiểm tra toàn vẹn frame (ví dụ frame M1) trước khi gửi/nhận.
 * Trả về 0xFFFF nếu data == NULL (coi như "chưa có dữ liệu để tính").
 */

uint16_t vb_crc16_ccitt(const uint8_t *data, size_t len)
{
    uint16_t crc = 0xFFFFu;

    if (data == NULL) {
        return crc;
    }

    for (size_t i = 0; i < len; ++i) {
        crc ^= (uint16_t)data[i] << 8;
        for (int bit = 0; bit < 8; ++bit) {
            if ((crc & 0x8000u) != 0u) {
                crc = (uint16_t)((crc << 1) ^ 0x1021u);
            } else {
                crc = (uint16_t)(crc << 1);
            }
        }
    }

    return crc;
}
