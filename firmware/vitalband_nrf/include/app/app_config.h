#ifndef APP_CONFIG_H
#define APP_CONFIG_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Runtime configuration parameters (prototype defaults; adjust per product spec). */
typedef struct {
    uint16_t low_battery_mv;        // Ngưỡng pin thấp (mV) → chuyển LOW_BATTERY
    uint16_t recover_battery_mv;    // Ngưỡng phục hồi pin (mV) → chuyển RECOVER_BATTERY
    uint8_t ble_max_retries_per_session; // Số lần thử lại BLE tối đa per session
    uint32_t user_weight_grams;     // Trọng lượng người dùng (gram)
    uint32_t rest_timeout_ms;       // Thời gian nghỉ trước khi chuyển REST → TRANSFER
} vb_app_config_t;

/** Return default configuration values. */
void app_config_get_defaults(vb_app_config_t *cfg);

/** Get active configuration (initializes defaults on first call). */
const vb_app_config_t *app_config_get(void);

/** Update active configuration after validation. */
int app_config_set(const vb_app_config_t *cfg);

#ifdef __cplusplus
}
#endif

#endif /* APP_CONFIG_H */
