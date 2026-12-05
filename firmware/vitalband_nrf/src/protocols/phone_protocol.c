#include "protocols/phone_protocol.h"
#include "protocols/m2_protocol.h"
#include "protocols/proto_endian.h"
#include "utils/vb_utils.h"
#include <string.h>

#define PHONE_CMD_HEADER_SIZE 6u
#define PHONE_ACK_PACKET_SIZE 12u /* magic(2) + ver(1) + type(1) + len(2) + seq(4) + crc(2) */

int phone_protocol_encode_record(const vb_sensor_record_t *record,
                                 uint8_t *out_buf,
                                 size_t max_len,
                                 size_t *out_len)
{
    if (record == NULL || out_buf == NULL || out_len == NULL) {
        return VB_ERR_INVALID_ARG;
    }

    uint8_t inner[M2_MAX_FRAME_SIZE];
    size_t inner_len = 0u;
    int err = m2_protocol_encode(record, inner, sizeof(inner), &inner_len);
    if (err != VB_OK) {
        return err;
    }

    size_t total_len = PHONE_CMD_HEADER_SIZE + inner_len + 2u;
    if (max_len < total_len) {
        return VB_ERR_NO_MEM;
    }

    proto_put_u16_be(&out_buf[0], PHONE_PROTO_MAGIC);
    out_buf[2] = PHONE_PROTO_VERSION;
    out_buf[3] = (uint8_t)PHONE_MSG_RECORD_DATA;
    proto_put_u16_be(&out_buf[4], (uint16_t)inner_len);
    memcpy(&out_buf[PHONE_CMD_HEADER_SIZE], inner, inner_len);

    uint16_t crc = vb_crc16_ccitt(out_buf, PHONE_CMD_HEADER_SIZE + inner_len);
    proto_put_u16_be(&out_buf[PHONE_CMD_HEADER_SIZE + inner_len], crc);
    *out_len = total_len;
    return VB_OK;
}

int phone_protocol_encode_ack(uint32_t acked_sequence,
                              uint8_t *out_buf,
                              size_t max_len,
                              size_t *out_len)
{
    if (out_buf == NULL || out_len == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    if (max_len < PHONE_ACK_PACKET_SIZE) {
        return VB_ERR_NO_MEM;
    }

    proto_put_u16_be(&out_buf[0], PHONE_PROTO_MAGIC);
    out_buf[2] = PHONE_PROTO_VERSION;
    out_buf[3] = (uint8_t)PHONE_MSG_ACK;
    proto_put_u16_be(&out_buf[4], 4u);
    proto_put_u32_be(&out_buf[6], acked_sequence);

    uint16_t crc = vb_crc16_ccitt(out_buf, 10u);
    proto_put_u16_be(&out_buf[10], crc);
    *out_len = PHONE_ACK_PACKET_SIZE;
    return VB_OK;
}

int phone_protocol_decode_command(const uint8_t *buf,
                                  size_t len,
                                  phone_msg_type_t *out_type,
                                  phone_ack_t *out_ack)
{
    if (buf == NULL || out_type == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    if (len < (PHONE_CMD_HEADER_SIZE + 2u)) {
        return VB_ERR_PROTOCOL;
    }
    if (proto_get_u16_be(&buf[0]) != PHONE_PROTO_MAGIC) {
        return VB_ERR_PROTOCOL;
    }
    if (buf[2] != PHONE_PROTO_VERSION) {
        return VB_ERR_UNSUPPORTED_VERSION;
    }

    uint16_t payload_len = proto_get_u16_be(&buf[4]);
    if (len != (size_t)(PHONE_CMD_HEADER_SIZE + payload_len + 2u)) {
        return VB_ERR_PROTOCOL;
    }

    uint16_t expected_crc = vb_crc16_ccitt(buf, PHONE_CMD_HEADER_SIZE + payload_len);
    uint16_t actual_crc = proto_get_u16_be(&buf[PHONE_CMD_HEADER_SIZE + payload_len]);
    if (expected_crc != actual_crc) {
        return VB_ERR_CRC;
    }

    uint8_t msg_type = buf[3];
    if (msg_type == PHONE_MSG_ACK) {
        if (payload_len != 4u || out_ack == NULL) {
            return VB_ERR_PROTOCOL;
        }
        *out_type = PHONE_MSG_ACK;
        out_ack->acked_sequence = proto_get_u32_be(&buf[PHONE_CMD_HEADER_SIZE]);
        return VB_OK;
    }

    if (msg_type == PHONE_MSG_SYNC_REQ) {
        *out_type = PHONE_MSG_SYNC_REQ;
        return VB_OK;
    }

    return VB_ERR_PROTOCOL;
}
