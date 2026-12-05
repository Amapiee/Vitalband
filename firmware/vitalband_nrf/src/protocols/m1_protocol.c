#include "protocols/m1_protocol.h"
#include "protocols/proto_endian.h"
#include "utils/vb_utils.h"

int m1_protocol_encode(const vb_power_status_t *status,
                       uint8_t *out_buf,
                       size_t max_len,
                       size_t *out_len)
{
    if (status == NULL || out_buf == NULL || out_len == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    if (max_len < M1_FRAME_SIZE) {
        return VB_ERR_NO_MEM;
    }

    uint8_t flags = 0u;
    if (status->is_charging) {
        flags |= 0x01u;
    }
    if (status->is_low_battery) {
        flags |= 0x02u;
    }

    proto_put_u16_be(&out_buf[0], M1_PROTO_MAGIC);
    out_buf[2] = M1_PROTO_VERSION;
    out_buf[3] = flags;
    proto_put_u16_be(&out_buf[4], status->battery_millivolt);
    out_buf[6] = (uint8_t)status->battery_percent;
    out_buf[7] = 0u;

    uint16_t crc = vb_crc16_ccitt(out_buf, 8u);
    proto_put_u16_be(&out_buf[8], crc);
    *out_len = M1_FRAME_SIZE;
    return VB_OK;
}

int m1_protocol_decode(const uint8_t *buf, size_t len, vb_power_status_t *out_status)
{
    if (buf == NULL || out_status == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    if (len != M1_FRAME_SIZE) {
        return VB_ERR_PROTOCOL;
    }
    if (proto_get_u16_be(&buf[0]) != M1_PROTO_MAGIC) {
        return VB_ERR_PROTOCOL;
    }
    if (buf[2] != M1_PROTO_VERSION) {
        return VB_ERR_UNSUPPORTED_VERSION;
    }

    uint16_t expected_crc = vb_crc16_ccitt(buf, 8u);
    uint16_t actual_crc = proto_get_u16_be(&buf[8]);
    if (expected_crc != actual_crc) {
        return VB_ERR_CRC;
    }

    int8_t pct = (int8_t)buf[6];
    if (pct < -1 || pct > 100) {
        return VB_ERR_PROTOCOL;
    }

    out_status->is_charging = (buf[3] & 0x01u) != 0u;
    out_status->is_low_battery = (buf[3] & 0x02u) != 0u;
    out_status->battery_millivolt = proto_get_u16_be(&buf[4]);
    out_status->battery_percent = pct;
    return VB_OK;
}
