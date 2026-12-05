#include "services/power_manager.h"
#include "app/app_config.h"
#include "drivers/battery_monitor.h"
#include "drivers/load_switch.h"
#include <stddef.h>

static vb_power_status_t g_power_status = {
    .battery_millivolt = 3800u,
    .battery_percent = -1,
    .is_charging = false,
    .is_low_battery = false
};

int power_manager_init(void)
{
    int err = load_switch_init();
    if (err != VB_OK) {
        return err;
    }
    err = battery_monitor_init();
    if (err != VB_OK) {
        return err;
    }

    (void)battery_monitor_read(&g_power_status);
    return load_switch_set_m2(false);
}

int power_manager_set_m2_enabled(bool enabled)
{
    return load_switch_set_m2(enabled);
}

bool power_manager_is_m2_enabled(void)
{
    return load_switch_get_m2();
}

int power_manager_update_from_m1(const vb_power_status_t *status)
{
    if (status == NULL) {
        return VB_ERR_INVALID_ARG;
    }

    const vb_app_config_t *cfg = app_config_get();
    vb_power_status_t next = *status;

    /* Apply hysteresis unless M1 explicitly flagged low battery while not charging */
    if (!next.is_charging) {
        if (next.battery_millivolt > 0u && next.battery_millivolt <= cfg->low_battery_mv) {
            next.is_low_battery = true;
        } else if (g_power_status.is_low_battery &&
                   next.battery_millivolt < cfg->recover_battery_mv) {
            next.is_low_battery = true;
        }
    } else if (next.battery_millivolt >= cfg->recover_battery_mv) {
        next.is_low_battery = false;
    }

    g_power_status = next;
    return VB_OK;
}

int power_manager_get_status(vb_power_status_t *status)
{
    if (status == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    *status = g_power_status;
    return VB_OK;
}

int power_manager_apply_state_policy(vb_state_t state)
{
    switch (state) {
    case VB_STATE_MEASUREMENT:
    case VB_STATE_REST:
        return power_manager_set_m2_enabled(true);

    case VB_STATE_SHIP:
    case VB_STATE_SLEEP:
    case VB_STATE_READY:
    case VB_STATE_TRANSFER:
    case VB_STATE_LOW_BATTERY:
    case VB_STATE_FAULT:
        return power_manager_set_m2_enabled(false);

    default:
        return VB_ERR_INVALID_ARG;
    }
}
