#ifndef APP_FSM_H
#define APP_FSM_H

#include "app/app_events.h"
#include "app/vitalband_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Initialize FSM in VB_STATE_SHIP. */
void app_fsm_init(void);

/** Return current FSM state. */
vb_state_t app_fsm_get_state(void);

/** Force-set state (intended for recovery / unit tests). */
int app_fsm_set_state(vb_state_t state);

/**
 * Evaluate an event against the current state and transition if valid.
 *
 * @param evt_type Incoming event type.
 * @param new_state Optional output receiving the resulting state.
 * @return VB_OK if a valid transition occurred, VB_ERR_INVALID_STATE otherwise.
 */
int app_fsm_process_event(vb_event_type_t evt_type, vb_state_t *new_state);

/** Return human-readable name for a state. */
const char *app_fsm_state_name(vb_state_t state);

#ifdef __cplusplus
}
#endif

#endif /* APP_FSM_H */
