#ifndef M1_PROTOCOL_H
#define M1_PROTOCOL_H

#include "../app/vitalband_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define M1_PROTO_MAGIC      0x4D31u /* "M1" */
#define M1_PROTO_VERSION    0x01u
#define M1_FRAME_SIZE       10u

/**
 * Parse an M1 power status frame:
 * [0..1] magic (BE), [2] version, [3] flags (bit0=charging, bit1=low_bat),
 * [4..5] battery_mv (BE), [6] battery_percent (int8), [7] reserved, [8..9] crc16 (BE)
 */
int m1_protocol_decode(const uint8_t *buf, size_t len, vb_power_status_t *out_status);

/** Encode an M1 power status frame (useful for simulation and testing). */
int m1_protocol_encode(const vb_power_status_t *status, uint8_t *out_buf, size_t max_len, size_t *out_len);

#ifdef __cplusplus
}
#endif

#endif /* M1_PROTOCOL_H */
