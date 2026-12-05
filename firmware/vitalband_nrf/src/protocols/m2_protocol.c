#include "protocols/m2_protocol.h"
#include "protocols/proto_endian.h"
#include "utils/vb_utils.h"
#include <string.h>

int m2_protocol_encode(const vb_sensor_record_t *record,
                       uint8_t *out_buf,
                       size_t max_len,
                       size_t *out_len)
{
    if (record == NULL || out_buf == NULL || out_len == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    if (record->payload_length > M2_MAX_PAYLOAD_BYTES || (record->payload_length % 4u) != 0u) {
        return VB_ERR_INVALID_ARG;
    }

    size_t total_len = M2_HEADER_SIZE + (size_t)record->payload_length + M2_CRC_SIZE;
    if (max_len < total_len) {
        return VB_ERR_NO_MEM;
    }

    proto_put_u16_be(&out_buf[0], M2_PROTO_MAGIC);
    out_buf[2] = M2_PROTO_VERSION;
    out_buf[3] = record->is_valid ? 0x01u : 0x00u;
    proto_put_u16_be(&out_buf[4], record->data_type);
    proto_put_u32_be(&out_buf[6], record->sequence);
    proto_put_u64_be(&out_buf[10], record->timestamp_ms);
    proto_put_u16_be(&out_buf[18], record->payload_length);

    size_t value_count = record->payload_length / 4u;
    for (size_t i = 0; i < value_count; ++i) {
        proto_put_u32_be(&out_buf[M2_HEADER_SIZE + (i * 4u)], (uint32_t)record->value[i]);
    }

    uint16_t crc = vb_crc16_ccitt(out_buf, M2_HEADER_SIZE + record->payload_length);
    proto_put_u16_be(&out_buf[M2_HEADER_SIZE + record->payload_length], crc);
    *out_len = total_len;
    return VB_OK;
}

int m2_protocol_decode(const uint8_t *buf, size_t len, vb_sensor_record_t *out_record)
{
    if (buf == NULL || out_record == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    if (len < (M2_HEADER_SIZE + M2_CRC_SIZE) || len > M2_MAX_FRAME_SIZE) {
        return VB_ERR_PROTOCOL;
    }
    if (proto_get_u16_be(&buf[0]) != M2_PROTO_MAGIC) {
        return VB_ERR_PROTOCOL;
    }
    if (buf[2] != M2_PROTO_VERSION) {
        return VB_ERR_UNSUPPORTED_VERSION;
    }

    uint16_t payload_len = proto_get_u16_be(&buf[18]);
    if (payload_len > M2_MAX_PAYLOAD_BYTES || (payload_len % 4u) != 0u) {
        return VB_ERR_PROTOCOL;
    }
    if (len != (size_t)(M2_HEADER_SIZE + payload_len + M2_CRC_SIZE)) {
        return VB_ERR_PROTOCOL;
    }

    uint16_t expected_crc = vb_crc16_ccitt(buf, M2_HEADER_SIZE + payload_len);
    uint16_t actual_crc = proto_get_u16_be(&buf[M2_HEADER_SIZE + payload_len]);
    if (expected_crc != actual_crc) {
        return VB_ERR_CRC;
    }

    memset(out_record, 0, sizeof(*out_record));
    out_record->is_valid = (buf[3] & 0x01u) != 0u;
    out_record->data_type = proto_get_u16_be(&buf[4]);
    out_record->sequence = proto_get_u32_be(&buf[6]);
    out_record->timestamp_ms = proto_get_u64_be(&buf[10]);
    out_record->payload_length = payload_len;

    size_t value_count = payload_len / 4u;
    for (size_t i = 0; i < value_count; ++i) {
        out_record->value[i] = (int32_t)proto_get_u32_be(&buf[M2_HEADER_SIZE + (i * 4u)]);
    }

    return VB_OK;
}
