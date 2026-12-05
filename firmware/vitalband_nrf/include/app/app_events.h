#ifndef APP_EVENTS_H
#define APP_EVENTS_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** System events routed to app_controller (never process heavy work in ISR/BLE CB). */
typedef enum {
    VB_EVT_NONE = 0,
    VB_EVT_ACTIVATE_DEVICE,
    VB_EVT_WAKEUP,
    VB_EVT_IDLE_TIMEOUT,
    VB_EVT_START_MEASUREMENT,
    VB_EVT_STOP_MEASUREMENT,
    VB_EVT_USER_REST,
    VB_EVT_USER_RESUME_ACTIVITY,
    VB_EVT_SYNC_DUE,
    VB_EVT_SYNC_COMPLETE,
    VB_EVT_SYNC_DEFERRED,
    VB_EVT_SENSOR_DATA_READY,
    VB_EVT_M1_STATUS_UPDATED,
    VB_EVT_LOW_BATTERY,
    VB_EVT_POWER_RECOVERED,
    VB_EVT_DATA_SAVED_SAFE,
    VB_EVT_CRITICAL_FAULT,
    VB_EVT_FAULT_RECOVERED
} vb_event_type_t;

typedef struct {
    vb_event_type_t type;
    uint64_t timestamp_ms;
    int32_t param;
} vb_event_t;

/** Initialize the internal application event queue. */
void app_events_init(void);

/** Push an event into the queue (ISR/callback safe within single-producer/lock model). */
int app_events_push(const vb_event_t *evt);

/** Pop the next pending event from the queue. */
int app_events_pop(vb_event_t *evt);

/** Return number of events currently queued. */
uint16_t app_events_count(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_EVENTS_H */
