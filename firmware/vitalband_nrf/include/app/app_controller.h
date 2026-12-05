#ifndef APP_CONTROLLER_H
#define APP_CONTROLLER_H

#include "app/app_events.h"
#include "app/vitalband_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Initialize application controller, FSM, and coordinated services. */
int app_controller_init(void);

/** Process one queued event and apply side effects on services. */
int app_controller_step(void);

/** Drain and handle all currently queued events. */
int app_controller_run_pending(void);

/** Convenience helper to handle a single event immediately. */
int app_controller_handle_event(const vb_event_t *evt);

/** Return current FSM state via app_fsm. */
vb_state_t app_controller_get_state(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_CONTROLLER_H */
