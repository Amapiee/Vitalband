#ifndef PHONE_PROTOCOL_H
#define PHONE_PROTOCOL_H

#include "../app/vitalband_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PHONE_PROTO_MAGIC       0x5042u /* "PB" */
#define PHONE_PROTO_VERSION     0x01u

typedef enum {
    PHONE_MSG_RECORD_DATA = 0x01,
    PHONE_MSG_ACK = 0x02,
    PHONE_MSG_SYNC_REQ = 0x03
} phone_msg_type_t;

typedef struct {
    uint32_t acked_sequence;
} phone_ack_t;

/** Encode a sensor record for smartphone BLE transfer (with header + CRC16). */
int phone_protocol_encode_record(const vb_sensor_record_t *record,
                                 uint8_t *out_buf,
                                 size_t max_len,
                                 size_t *out_len);

/** Encode an ACK packet for a received record sequence. */
int phone_protocol_encode_ack(uint32_t acked_sequence,
                              uint8_t *out_buf,
                              size_t max_len,
                              size_t *out_len);

/** Decode an incoming smartphone command/ACK packet. */
int phone_protocol_decode_command(const uint8_t *buf,
                                  size_t len,
                                  phone_msg_type_t *out_type,
                                  phone_ack_t *out_ack);

#ifdef __cplusplus
}
#endif

#endif /* PHONE_PROTOCOL_H */
