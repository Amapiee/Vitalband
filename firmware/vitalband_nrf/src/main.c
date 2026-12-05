#include "app/app_controller.h"
#include "app/app_events.h"
#include "app/app_fsm.h"
#include "services/diagnostics.h"
#include "utils/vb_utils.h"

#ifdef __ZEPHYR__
#include <zephyr/kernel.h>
#include <zephyr/logging/LOG.h>

LOG_MODULE_REGISTER(vitalband_main, LOG_LEVEL_INF);

int main(void)
{
    int err = app_controller_init();
    if (err != VB_OK) {
        LOG_ERR("app_controller_init failed (%d)", err);
        return err;
    }

    diagnostics_increment_reset_count();

    vb_event_t boot_evt = {
        .type = VB_EVT_ACTIVATE_DEVICE,
        .timestamp_ms = vb_timestamp_now_ms(),
        .param = 0
    };
    (void)app_events_push(&boot_evt);

    LOG_INF("VitalBand prototype firmware started");

    while (1) {
        (void)app_controller_run_pending();
        k_sleep(K_MSEC(50));
    }
    return 0;
}
#else
#include <stdio.h>

int main(void)
{
    if (app_controller_init() != VB_OK) {
        return 1;
    }
    diagnostics_increment_reset_count();
    vb_event_t boot_evt = {
        .type = VB_EVT_ACTIVATE_DEVICE,
        .timestamp_ms = vb_timestamp_now_ms(),
        .param = 0
    };
    (void)app_events_push(&boot_evt);
    (void)app_controller_run_pending();
    printf("VitalBand host build booted cleanly (state=%s)\n",
           app_fsm_state_name(app_controller_get_state()));
    return 0;
}
#endif
