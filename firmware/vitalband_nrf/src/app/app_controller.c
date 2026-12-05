#include "../../include/app/app_config.h"
#include "../../include/app/app_fsm.h"
#include "../../include/drivers/ui_driver.h"
#include "../../include/services/ble_manager.h"
#include "../../include/services/data_processor.h"
#include "../../include/services/diagnostics.h"
#include "../../include/services/kcal_estimator.h"
#include "../../include/services/power_manager.h"
#include "../../include/services/sensor_manager.h"
#include "../../include/services/storage_manager.h"
#include "../../include/utils/vb_utils.h"

static uint64_t g_last_kcal_ts_ms = 0u;

static void apply_state_side_effects(vb_state_t new_state)
{
    (void)power_manager_apply_state_policy(new_state);

    switch (new_state) {
    case VB_STATE_SHIP:
    case VB_STATE_SLEEP:
        (void)sensor_manager_stop();
        ble_manager_stop_transfer();
        (void)storage_manager_flush();
        (void)ui_driver_set_led(VB_LED_OFF);
        break;

    case VB_STATE_READY:
        (void)sensor_manager_stop();
        ble_manager_stop_transfer();
        (void)ui_driver_set_led(VB_LED_READY);
        break;

    case VB_STATE_MEASUREMENT:
        (void)sensor_manager_start();
        ble_manager_stop_transfer();
        (void)ui_driver_set_led(VB_LED_MEASURING);
        break;

    case VB_STATE_REST:
        /* Keep sensor_manager running at lower duty cycle per policy */
        (void)ui_driver_set_led(VB_LED_READY);
        break;

    case VB_STATE_TRANSFER:
        (void)sensor_manager_stop();
        (void)ble_manager_start_transfer();
        (void)ui_driver_set_led(VB_LED_TRANSFER);
        break;

    case VB_STATE_LOW_BATTERY:
        (void)sensor_manager_stop();
        ble_manager_stop_transfer();
        (void)storage_manager_flush();
        (void)ui_driver_set_led(VB_LED_LOW_BATTERY);
        break;

    case VB_STATE_FAULT:
        (void)sensor_manager_stop();
        ble_manager_stop_transfer();
        (void)storage_manager_flush();
        (void)ui_driver_set_led(VB_LED_FAULT);
        break;

    default:
        break;
    }
}

static void drain_sensor_pipeline(void)
{
    vb_sensor_record_t raw;
    vb_processed_sample_t processed;

    while (sensor_manager_get_record(&raw) == VB_OK) {
        if (data_processor_process(&raw, &processed) != VB_OK) {
            continue;
        }
        uint32_t delta_ms = 1000u;
        if (g_last_kcal_ts_ms > 0u && processed.timestamp_ms > g_last_kcal_ts_ms) {
            delta_ms = (uint32_t)(processed.timestamp_ms - g_last_kcal_ts_ms);
        }
        g_last_kcal_ts_ms = processed.timestamp_ms;

        (void)kcal_estimator_update(&processed, delta_ms, NULL, NULL);
        (void)storage_manager_append(&raw);
    }
}

int app_controller_init(void)
{
    const vb_app_config_t *cfg = app_config_get();

    vb_timestamp_init();
    app_events_init();
    app_fsm_init();
    diagnostics_init();
    data_processor_init();
    kcal_estimator_init(cfg->user_weight_grams);
    g_last_kcal_ts_ms = 0u;

    int err = ui_driver_init();
    if (err != VB_OK) {
        return err;
    }
    err = power_manager_init();
    if (err != VB_OK) {
        return err;
    }
    err = sensor_manager_init();
    if (err != VB_OK) {
        return err;
    }
    err = storage_manager_init();
    if (err != VB_OK) {
        return err;
    }
    err = ble_manager_init(cfg->ble_max_retries_per_session);
    if (err != VB_OK) {
        return err;
    }

    apply_state_side_effects(app_fsm_get_state());
    return VB_OK;
}

int app_controller_handle_event(const vb_event_t *evt)
{
    if (evt == NULL) {
        return VB_ERR_INVALID_ARG;
    }

    if (evt->type == VB_EVT_SENSOR_DATA_READY) {
        drain_sensor_pipeline();
        return VB_OK;
    }

    if (evt->type == VB_EVT_CRITICAL_FAULT) {
        diagnostics_record_fault((vb_fault_code_t)evt->param, evt->timestamp_ms);
    } else if (evt->type == VB_EVT_FAULT_RECOVERED) {
        diagnostics_clear_fault();
    }

    vb_state_t next_state = app_fsm_get_state();
    int err = app_fsm_process_event(evt->type, &next_state);
    if (err != VB_OK) {
        return err;
    }

    apply_state_side_effects(next_state);

    if (next_state == VB_STATE_TRANSFER && ble_manager_is_connected()) {
        (void)ble_manager_send_pending_records();
    }

    return VB_OK;
}

int app_controller_step(void)
{
    vb_event_t evt;
    int err = app_events_pop(&evt);
    if (err != VB_OK) {
        return err;
    }
    return app_controller_handle_event(&evt);
}

int app_controller_run_pending(void)
{
    int handled = 0;
    while (app_events_count() > 0u) {
        if (app_controller_step() == VB_OK) {
            handled++;
        }
    }
    return handled;
}

vb_state_t app_controller_get_state(void)
{
    return app_fsm_get_state();
}
