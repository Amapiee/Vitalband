#ifndef BATTERY_MONITOR_H
#define BATTERY_MONITOR_H

#include "../app/vitalband_types.h"

#ifdef __cplusplus
extern "C" {
#endif

int battery_monitor_init(void);
int battery_monitor_read(vb_power_status_t *out_status);
void battery_monitor_set_mock(const vb_power_status_t *status);

#ifdef __cplusplus
}
#endif

#endif /* BATTERY_MONITOR_H */
