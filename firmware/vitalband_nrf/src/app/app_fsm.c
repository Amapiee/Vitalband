#include "app/app_fsm.h"

// Trang thai nguon - su kien - trang thai dich
typedef struct {
    vb_state_t from;
    vb_event_type_t event;
    vb_state_t to;
} vb_fsm_transition_t;

/* Transition table aligned directly with VitalBand_README.md Section 4 */
// vitalband finite state machine transition table
static const vb_fsm_transition_t g_transitions[] = {
    { VB_STATE_SHIP,        VB_EVT_ACTIVATE_DEVICE,      VB_STATE_SLEEP },

    { VB_STATE_SLEEP,       VB_EVT_WAKEUP,               VB_STATE_READY },

    { VB_STATE_READY,       VB_EVT_START_MEASUREMENT,    VB_STATE_MEASUREMENT },
    { VB_STATE_READY,       VB_EVT_IDLE_TIMEOUT,         VB_STATE_SLEEP },
    { VB_STATE_READY,       VB_EVT_SYNC_DUE,             VB_STATE_TRANSFER },
    { VB_STATE_READY,       VB_EVT_LOW_BATTERY,          VB_STATE_LOW_BATTERY },
    { VB_STATE_READY,       VB_EVT_CRITICAL_FAULT,       VB_STATE_FAULT },

    { VB_STATE_MEASUREMENT, VB_EVT_USER_REST,            VB_STATE_REST },
    { VB_STATE_MEASUREMENT, VB_EVT_STOP_MEASUREMENT,     VB_STATE_TRANSFER },
    { VB_STATE_MEASUREMENT, VB_EVT_LOW_BATTERY,          VB_STATE_LOW_BATTERY },
    { VB_STATE_MEASUREMENT, VB_EVT_CRITICAL_FAULT,       VB_STATE_FAULT },

    { VB_STATE_REST,        VB_EVT_USER_RESUME_ACTIVITY, VB_STATE_MEASUREMENT },
    { VB_STATE_REST,        VB_EVT_SYNC_DUE,             VB_STATE_TRANSFER },
    { VB_STATE_REST,        VB_EVT_LOW_BATTERY,          VB_STATE_LOW_BATTERY },
    { VB_STATE_REST,        VB_EVT_CRITICAL_FAULT,       VB_STATE_FAULT },

    { VB_STATE_TRANSFER,    VB_EVT_SYNC_COMPLETE,        VB_STATE_READY },
    { VB_STATE_TRANSFER,    VB_EVT_SYNC_DEFERRED,        VB_STATE_READY },
    { VB_STATE_TRANSFER,    VB_EVT_LOW_BATTERY,          VB_STATE_LOW_BATTERY },
    { VB_STATE_TRANSFER,    VB_EVT_CRITICAL_FAULT,       VB_STATE_FAULT },

    { VB_STATE_LOW_BATTERY, VB_EVT_DATA_SAVED_SAFE,      VB_STATE_SLEEP },
    { VB_STATE_LOW_BATTERY, VB_EVT_POWER_RECOVERED,      VB_STATE_READY },
    {VB_STATE_LOW_BATTERY,  VB_EVT_CRITICAL_FAULT,       VB_STATE_FAULT },

    { VB_STATE_FAULT,       VB_EVT_FAULT_RECOVERED,      VB_STATE_SLEEP }
};

// Trang thai hien tai cua FSM
static vb_state_t g_current_state = VB_STATE_SHIP;

// Reset FSM ve trang thai khoi tao
void app_fsm_init(void)
{
    g_current_state = VB_STATE_SHIP;
}

// Ham read-only lay trang thai hien tai cua FSM
vb_state_t app_fsm_get_state(void)
{
    return g_current_state;
}

// Ham set trang thai hien tai cua FSM
int app_fsm_set_state(vb_state_t state)
{
    if (state < VB_STATE_SHIP || state >= VB_STATE_COUNT) {
        return VB_ERR_INVALID_ARG;
    }
    g_current_state = state;
    return VB_OK;
}

// Ham xu ly su kien cua FSM, tra ve trang thai moi neu co
int app_fsm_process_event(vb_event_type_t evt_type, vb_state_t *new_state)
{
    size_t count = sizeof(g_transitions) / sizeof(g_transitions[0]);

    for (size_t i = 0; i < count; ++i) {
        if (g_transitions[i].from == g_current_state &&
            g_transitions[i].event == evt_type) {
            g_current_state = g_transitions[i].to;
            if (new_state != NULL) {
                *new_state = g_current_state;
            }
            return VB_OK;
        }
    }

    if (new_state != NULL) {
        *new_state = g_current_state;
    }
    return VB_ERR_INVALID_STATE;
}

const char *app_fsm_state_name(vb_state_t state)
{
    switch (state) {
    case VB_STATE_SHIP:        return "SHIP";
    case VB_STATE_SLEEP:       return "SLEEP";
    case VB_STATE_READY:       return "READY";
    case VB_STATE_MEASUREMENT: return "MEASUREMENT";
    case VB_STATE_REST:        return "REST";
    case VB_STATE_TRANSFER:    return "TRANSFER";
    case VB_STATE_LOW_BATTERY: return "LOW_BATTERY";
    case VB_STATE_FAULT:       return "FAULT";
    default:                   return "UNKNOWN";
    }
}
