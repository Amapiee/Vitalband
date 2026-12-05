#ifndef UI_DRIVER_H
#define UI_DRIVER_H

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    VB_LED_OFF = 0,
    VB_LED_READY,
    VB_LED_MEASURING,
    VB_LED_TRANSFER,
    VB_LED_LOW_BATTERY,
    VB_LED_FAULT
} vb_led_pattern_t;

int ui_driver_init(void);
int ui_driver_set_led(vb_led_pattern_t pattern);
vb_led_pattern_t ui_driver_get_led(void);
bool ui_driver_is_button_pressed(void);

#ifdef __cplusplus
}
#endif

#endif /* UI_DRIVER_H */
