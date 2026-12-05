#include "app/app_events.h"
#include "app/vitalband_types.h"
#include "utils/vb_utils.h"

#define APP_EVENT_QUEUE_CAPACITY 32u

static vb_event_t g_event_storage[APP_EVENT_QUEUE_CAPACITY];
static vb_ring_buffer_t g_event_rb;
static bool g_events_initialized = false;

void app_events_init(void)
{
    (void)vb_ring_buffer_init(&g_event_rb,
                              g_event_storage,
                              sizeof(vb_event_t),
                              APP_EVENT_QUEUE_CAPACITY);
    g_events_initialized = true;
}

int app_events_push(const vb_event_t *evt)
{
    if (!g_events_initialized) {
        app_events_init();
    }
    if (evt == NULL || evt->type == VB_EVT_NONE) {
        return VB_ERR_INVALID_ARG;
    }
    return vb_ring_buffer_push(&g_event_rb, evt);
}

int app_events_pop(vb_event_t *evt)
{
    if (!g_events_initialized) {
        app_events_init();
    }
    if (evt == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    return vb_ring_buffer_pop(&g_event_rb, evt);
}

uint16_t app_events_count(void)
{
    if (!g_events_initialized) {
        return 0u;
    }
    return (uint16_t)vb_ring_buffer_count(&g_event_rb);
}
