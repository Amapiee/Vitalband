#include "services/sensor_manager.h"
#include "protocols/m2_protocol.h"
#include "utils/vb_utils.h"
#include <string.h>

#define SENSOR_QUEUE_CAPACITY 32u

static vb_sensor_record_t g_record_storage[SENSOR_QUEUE_CAPACITY];
static vb_ring_buffer_t g_record_rb;
static bool g_active = false;
static bool g_has_last_record = false;
static uint32_t g_last_seq = 0u;
static uint64_t g_last_ts_ms = 0u;
static vb_sensor_stats_t g_stats;

int sensor_manager_init(void)
{
    g_active = false;
    g_has_last_record = false;
    g_last_seq = 0u;
    g_last_ts_ms = 0u;
    memset(&g_stats, 0, sizeof(g_stats));
    return vb_ring_buffer_init(&g_record_rb,
                               g_record_storage,
                               sizeof(vb_sensor_record_t),
                               SENSOR_QUEUE_CAPACITY);
}

int sensor_manager_start(void)
{
    g_active = true;
    return VB_OK;
}

int sensor_manager_stop(void)
{
    g_active = false;
    return VB_OK;
}

bool sensor_manager_is_active(void)
{
    return g_active;
}

int sensor_manager_push_record(const vb_sensor_record_t *record)
{
    if (record == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    if (!g_active) {
        return VB_ERR_INVALID_STATE;
    }
    if (!record->is_valid || !vb_timestamp_is_valid(record->timestamp_ms, g_last_ts_ms)) {
        g_stats.packets_dropped_invalid++;
        return VB_ERR_PROTOCOL;
    }

    if (g_has_last_record) {
        if (record->sequence <= g_last_seq) {
            g_stats.packets_dropped_duplicate++;
            return VB_ERR_PROTOCOL;
        }
        if (record->sequence > (g_last_seq + 1u)) {
            g_stats.sequence_gaps += (record->sequence - g_last_seq - 1u);
        }
    }

    int err = vb_ring_buffer_push(&g_record_rb, record);
    if (err != VB_OK) {
        return err;
    }

    g_has_last_record = true;
    g_last_seq = record->sequence;
    g_last_ts_ms = record->timestamp_ms;
    g_stats.packets_accepted++;
    return VB_OK;
}

int sensor_manager_ingest_frame(const uint8_t *frame, size_t frame_len)
{
    vb_sensor_record_t record;
    int err = m2_protocol_decode(frame, frame_len, &record);
    if (err != VB_OK) {
        g_stats.packets_dropped_invalid++;
        return err;
    }
    return sensor_manager_push_record(&record);
}

int sensor_manager_get_record(vb_sensor_record_t *record)
{
    if (record == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    return vb_ring_buffer_pop(&g_record_rb, record);
}

void sensor_manager_get_stats(vb_sensor_stats_t *stats)
{
    if (stats != NULL) {
        *stats = g_stats;
    }
}
