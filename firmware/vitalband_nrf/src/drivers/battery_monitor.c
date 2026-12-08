#include "../../include/drivers/battery_monitor.h"
#include <stddef.h>

// Test
static vb_power_status_t g_mock_status = {
    .battery_millivolt = 3900u,
    .battery_percent = 80,
    .is_charging = false,
    .is_low_battery = false
};

int battery_monitor_init(void)
{
    /* TODO: Bind I2C/ADC M1 interface once M1 power architecture is locked */
    return VB_OK;
}

int battery_monitor_read(vb_power_status_t *out_status)
{
    if (out_status == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    *out_status = g_mock_status;
    return VB_OK;
}

void battery_monitor_set_mock(const vb_power_status_t *status)
{
    if (status != NULL) {
        g_mock_status = *status;
    }
}
