#include "test_harness.h"
#include "app/app_fsm.h"

static void test_fsm_nominal_lifecycle(void)
{
    vb_state_t s = VB_STATE_SHIP;
    app_fsm_init();
    TEST_ASSERT_EQ(VB_STATE_SHIP, app_fsm_get_state());

    TEST_ASSERT_EQ(VB_OK, app_fsm_process_event(VB_EVT_ACTIVATE_DEVICE, &s));
    TEST_ASSERT_EQ(VB_STATE_SLEEP, s);

    TEST_ASSERT_EQ(VB_OK, app_fsm_process_event(VB_EVT_WAKEUP, &s));
    TEST_ASSERT_EQ(VB_STATE_READY, s);

    TEST_ASSERT_EQ(VB_OK, app_fsm_process_event(VB_EVT_START_MEASUREMENT, &s));
    TEST_ASSERT_EQ(VB_STATE_MEASUREMENT, s);

    TEST_ASSERT_EQ(VB_OK, app_fsm_process_event(VB_EVT_USER_REST, &s));
    TEST_ASSERT_EQ(VB_STATE_REST, s);

    TEST_ASSERT_EQ(VB_OK, app_fsm_process_event(VB_EVT_USER_RESUME_ACTIVITY, &s));
    TEST_ASSERT_EQ(VB_STATE_MEASUREMENT, s);

    TEST_ASSERT_EQ(VB_OK, app_fsm_process_event(VB_EVT_STOP_MEASUREMENT, &s));
    TEST_ASSERT_EQ(VB_STATE_TRANSFER, s);

    TEST_ASSERT_EQ(VB_OK, app_fsm_process_event(VB_EVT_SYNC_COMPLETE, &s));
    TEST_ASSERT_EQ(VB_STATE_READY, s);

    TEST_ASSERT_EQ(VB_OK, app_fsm_process_event(VB_EVT_IDLE_TIMEOUT, &s));
    TEST_ASSERT_EQ(VB_STATE_SLEEP, s);
}

static void test_fsm_invalid_transitions_rejected(void)
{
    vb_state_t s = VB_STATE_SHIP;
    app_fsm_init();

    /* Cannot jump directly from SHIP to MEASUREMENT */
    TEST_ASSERT_EQ(VB_ERR_INVALID_STATE, app_fsm_process_event(VB_EVT_START_MEASUREMENT, &s));
    TEST_ASSERT_EQ(VB_STATE_SHIP, s);

    /* Cannot jump from SLEEP to TRANSFER without waking up */
    TEST_ASSERT_EQ(VB_OK, app_fsm_process_event(VB_EVT_ACTIVATE_DEVICE, &s));
    TEST_ASSERT_EQ(VB_ERR_INVALID_STATE, app_fsm_process_event(VB_EVT_SYNC_DUE, &s));
    TEST_ASSERT_EQ(VB_STATE_SLEEP, s);
}

static void test_fsm_low_battery_and_fault_recovery(void)
{
    vb_state_t s = VB_STATE_SHIP;
    app_fsm_init();
    TEST_ASSERT_EQ(VB_OK, app_fsm_set_state(VB_STATE_MEASUREMENT));

    TEST_ASSERT_EQ(VB_OK, app_fsm_process_event(VB_EVT_LOW_BATTERY, &s));
    TEST_ASSERT_EQ(VB_STATE_LOW_BATTERY, s);

    TEST_ASSERT_EQ(VB_OK, app_fsm_process_event(VB_EVT_POWER_RECOVERED, &s));
    TEST_ASSERT_EQ(VB_STATE_READY, s);

    TEST_ASSERT_EQ(VB_OK, app_fsm_process_event(VB_EVT_CRITICAL_FAULT, &s));
    TEST_ASSERT_EQ(VB_STATE_FAULT, s);

    TEST_ASSERT_EQ(VB_OK, app_fsm_process_event(VB_EVT_FAULT_RECOVERED, &s));
    TEST_ASSERT_EQ(VB_STATE_SLEEP, s);
}

void run_fsm_tests(void)
{
    printf("Suite: FSM\n");
    RUN_TEST(test_fsm_nominal_lifecycle);
    RUN_TEST(test_fsm_invalid_transitions_rejected);
    RUN_TEST(test_fsm_low_battery_and_fault_recovery);
}
