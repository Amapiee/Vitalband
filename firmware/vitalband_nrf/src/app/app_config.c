#include "../../include/app/app_config.h"
#include "../../include/app/vitalband_types.h"
#include <stddef.h>

static vb_app_config_t g_cfg;           // Bien luu cau hinh duy nhat toan cuc
static bool g_cfg_initialized = false;  // Co danh dau cau hinh da duoc khoi tao hay chua

void app_config_get_defaults(vb_app_config_t *cfg)
{
    if (cfg == NULL) {
        return;
    }
    cfg->low_battery_mv = 3400u;            // Nguong pin thap = 3.4V
    cfg->recover_battery_mv = 3550u;        // Nguong pin khoi phuc = 3.55V
    cfg->ble_max_retries_per_session = 3u;  // So lan thu lai BLE toi da moi session
    cfg->user_weight_grams = 65000u; /* 65 kg prototype default */
    cfg->rest_timeout_ms = 60000u;          // Thoi gian nghi 60 giay
}

// Ham getter cau hinh toan cuc
const vb_app_config_t *app_config_get(void)
{
    if (!g_cfg_initialized) {
        app_config_get_defaults(&g_cfg);
        g_cfg_initialized = true;
    }
    return &g_cfg;
}

// Ham setter cau hinh toan cuc
int app_config_set(const vb_app_config_t *cfg)
{
    if (cfg == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    // Kiem tra nguong hoi phuc pin > nguong pin thap va can nang nguoi dung > 0
    if (cfg->recover_battery_mv <= cfg->low_battery_mv || cfg->user_weight_grams == 0u) {
        return VB_ERR_INVALID_ARG;
    }
    g_cfg = *cfg;
    g_cfg_initialized = true;
    return VB_OK;
}
