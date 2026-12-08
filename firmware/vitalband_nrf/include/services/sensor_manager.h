#ifndef SENSOR_MANAGER_H
#define SENSOR_MANAGER_H

#include "../app/vitalband_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint32_t packets_accepted;
    uint32_t packets_dropped_invalid;
    uint32_t packets_dropped_duplicate;
    uint32_t sequence_gaps;
} vb_sensor_stats_t;

/** Initialize sensor manager state and internal sample queue. */
int sensor_manager_init(void);

/** Start sensor acquisition session. */
int sensor_manager_start(void);

/** Stop sensor acquisition session. */
int sensor_manager_stop(void);

/** Return true if sensor session is active. */
bool sensor_manager_is_active(void);

/** Ingest a raw M2 frame, validate protocol & sequence/timestamp, and enqueue record. */
int sensor_manager_ingest_frame(const uint8_t *frame, size_t frame_len);

/** Ingest an already-parsed sensor record (checks sequence, duplicate, timestamp). */
int sensor_manager_push_record(const vb_sensor_record_t *record);

/** Pop next validated sensor record from the internal buffer. */
int sensor_manager_get_record(vb_sensor_record_t *record);

/** Retrieve acquisition quality counters. */
void sensor_manager_get_stats(vb_sensor_stats_t *stats);

#ifdef __cplusplus
}
#endif

#endif /* SENSOR_MANAGER_H */
