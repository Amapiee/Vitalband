#ifndef POWER_MANAGER_H
#define POWER_MANAGER_H

#include "../app/vitalband_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Initialize power manager and ensure M2 load switch starts disabled. */
int power_manager_init(void);

/** Enable or disable M2 sensor domain via load switch. */
int power_manager_set_m2_enabled(bool enabled);

/** Query whether M2 load switch is currently enabled. */
bool power_manager_is_m2_enabled(void);

/** Update cached power status from M1 / battery monitor and evaluate thresholds. */
int power_manager_update_from_m1(const vb_power_status_t *status);

/** Read current power status. */
int power_manager_get_status(vb_power_status_t *status);

/** Apply state-specific power policy (e.g., disable M2 in SLEEP/LOW_BATTERY/FAULT). */
int power_manager_apply_state_policy(vb_state_t state);

#ifdef __cplusplus
}
#endif

#endif /* POWER_MANAGER_H */
