#include "drivers/ui_driver.h"
#include "app/vitalband_types.h"

static vb_led_pattern_t g_led_pattern = VB_LED_OFF;

int ui_driver_init(void)
{
    /* TODO: Configure button interrupt & LED PWM/GPIO from DeviceTree */
    g_led_pattern = VB_LED_OFF;
    return VB_OK;
}

int ui_driver_set_led(vb_led_pattern_t pattern)
{
    g_led_pattern = pattern;
    return VB_OK;
}

vb_led_pattern_t ui_driver_get_led(void)
{
    return g_led_pattern;
}

bool ui_driver_is_button_pressed(void)
{
    return false;
}
