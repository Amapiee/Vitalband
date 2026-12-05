#include "test_harness.h"

int g_tests_run = 0;
int g_tests_failed = 0;

void run_fsm_tests(void);
void run_protocol_tests(void);
void run_sensor_and_storage_tests(void);
void run_power_and_kcal_tests(void);

int main(void)
{
    printf("=== VitalBand Firmware Unit Tests ===\n");
    run_fsm_tests();
    run_protocol_tests();
    run_sensor_and_storage_tests();
    run_power_and_kcal_tests();

    printf("\nSummary: %d run, %d failed\n", g_tests_run, g_tests_failed);
    return (g_tests_failed == 0) ? 0 : 1;
}
