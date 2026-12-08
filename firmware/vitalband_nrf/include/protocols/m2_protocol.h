#ifndef M2_PROTOCOL_H
#define M2_PROTOCOL_H

#include "../app/vitalband_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define M2_PROTO_MAGIC          0x5642u /* "VB" */
#define M2_PROTO_VERSION        0x01u
#define M2_HEADER_SIZE          20u
#define M2_CRC_SIZE             2u
#define M2_MAX_PAYLOAD_BYTES    32u
#define M2_MAX_FRAME_SIZE       (M2_HEADER_SIZE + M2_MAX_PAYLOAD_BYTES + M2_CRC_SIZE)

/** Encode a vb_sensor_record_t into an M2 protocol frame with CRC16. */
int m2_protocol_encode(const vb_sensor_record_t *record,
                       uint8_t *out_buf,
                       size_t max_len,
                       size_t *out_len);

/** Decode and validate an M2 protocol frame (magic, version, length, CRC16). */
int m2_protocol_decode(const uint8_t *buf, size_t len, vb_sensor_record_t *out_record);

#ifdef __cplusplus
}
#endif

#endif /* M2_PROTOCOL_H */
