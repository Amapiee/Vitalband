#include "test_harness.h"
#include "app/app_controller.h"
#include "drivers/external_flash.h"
#include "services/data_processor.h"
#include "services/diagnostics.h"
#include "services/kcal_estimator.h"
#include "services/power_manager.h"
#include "services/sensor_manager.h"
#include "services/storage_manager.h"

static void test_power_manager_low_battery_and_load_switch(void)
{
    TEST_ASSERT_EQ(VB_OK, power_manager_init());
    TEST_ASSERT(!power_manager_is_m2_enabled());

    TEST_ASSERT_EQ(VB_OK, power_manager_apply_state_policy(VB_STATE_MEASUREMENT));
    TEST_ASSERT(power_manager_is_m2_enabled());

    TEST_ASSERT_EQ(VB_OK, power_manager_apply_state_policy(VB_STATE_LOW_BATTERY));
    TEST_ASSERT(!power_manager_is_m2_enabled());

    vb_power_status_t low_st = {
        .battery_millivolt = 3350u, .battery_percent = 5,
        .is_charging = false, .is_low_battery = false
    };
    TEST_ASSERT_EQ(VB_OK, power_manager_update_from_m1(&low_st));
    vb_power_status_t cur;
    TEST_ASSERT_EQ(VB_OK, power_manager_get_status(&cur));
    TEST_ASSERT(cur.is_low_battery);

    /* Hysteresis: 3480 mV is still below recover threshold (3550 mV) */
    vb_power_status_t mid_st = {
        .battery_millivolt = 3480u, .battery_percent = 12,
        .is_charging = false, .is_low_battery = false
    };
    TEST_ASSERT_EQ(VB_OK, power_manager_update_from_m1(&mid_st));
    TEST_ASSERT_EQ(VB_OK, power_manager_get_status(&cur));
    TEST_ASSERT(cur.is_low_battery);
}

static void test_data_processor_and_kcal_boundaries(void)
{
    data_processor_init();
    kcal_estimator_init(70000u); /* 70 kg */

    vb_sensor_record_t raw = {
        .sequence = 1u, .timestamp_ms = 1000u, .data_type = VB_DATA_TYPE_MOTION,
        .payload_length = 12u,
        .value = { -50, 300, 3700 }, /* negative motion & excessive HR clamped */
        .is_valid = true
    };
    vb_processed_sample_t proc;
    TEST_ASSERT_EQ(VB_OK, data_processor_process(&raw, &proc));
    TEST_ASSERT_EQ(0, proc.motion_magnitude_mg);
    TEST_ASSERT_EQ(240, proc.heart_rate_bpm);
    TEST_ASSERT_EQ(3700, proc.skin_temp_centi_c);

    uint32_t delta_cal = 0u;
    uint32_t total_cal = 0u;
    TEST_ASSERT_EQ(VB_OK, kcal_estimator_update(&proc, 60000u, &delta_cal, &total_cal));
    TEST_ASSERT(delta_cal > 0u);
    TEST_ASSERT_EQ(delta_cal, total_cal);
}

static void test_app_controller_end_to_end_pipeline(void)
{
    TEST_ASSERT_EQ(VB_OK, external_flash_erase_all());
    TEST_ASSERT_EQ(VB_OK, app_controller_init());
    TEST_ASSERT_EQ(VB_STATE_SHIP, app_controller_get_state());

    vb_event_t evts[] = {
        { .type = VB_EVT_ACTIVATE_DEVICE, .timestamp_ms = 100u, .param = 0 },
        { .type = VB_EVT_WAKEUP, .timestamp_ms = 200u, .param = 0 },
        { .type = VB_EVT_START_MEASUREMENT, .timestamp_ms = 300u, .param = 0 }
    };
    for (size_t i = 0u; i < 3u; ++i) {
        TEST_ASSERT_EQ(VB_OK, app_events_push(&evts[i]));
    }
    TEST_ASSERT_EQ(3, app_controller_run_pending());
    TEST_ASSERT_EQ(VB_STATE_MEASUREMENT, app_controller_get_state());
    TEST_ASSERT(power_manager_is_m2_enabled());

    vb_sensor_record_t rec = {
        .sequence = 1u, .timestamp_ms = 1000u, .data_type = VB_DATA_TYPE_MOTION,
        .payload_length = 12u, .value = { 600, 110, 3660 }, .is_valid = true
    };
    TEST_ASSERT_EQ(VB_OK, sensor_manager_push_record(&rec));

    vb_event_t data_evt = { .type = VB_EVT_SENSOR_DATA_READY, .timestamp_ms = 1001u, .param = 0 };
    TEST_ASSERT_EQ(VB_OK, app_controller_handle_event(&data_evt));
    TEST_ASSERT_EQ(1u, storage_manager_pending_count());
    TEST_ASSERT(kcal_estimator_get_total_cal() > 0u);

    /* Fault triggers diagnostics recording & turns M2 off */
    vb_event_t fault_evt = {
        .type = VB_EVT_CRITICAL_FAULT, .timestamp_ms = 2000u, .param = VB_FAULT_M2_COMM
    };
    TEST_ASSERT_EQ(VB_OK, app_controller_handle_event(&fault_evt));
    TEST_ASSERT_EQ(VB_STATE_FAULT, app_controller_get_state());
    TEST_ASSERT(!power_manager_is_m2_enabled());

    vb_diag_snapshot_t diag;
    diagnostics_get_snapshot(&diag);
    TEST_ASSERT_EQ(VB_FAULT_M2_COMM, diag.last_fault);
    TEST_ASSERT_EQ(1u, diag.error_count);
}

void run_power_and_kcal_tests(void)
{
    printf("Suite: Power, Kcal & Controller\n");
    RUN_TEST(test_power_manager_low_battery_and_load_switch);
    RUN_TEST(test_data_processor_and_kcal_boundaries);
    RUN_TEST(test_app_controller_end_to_end_pipeline);
}
