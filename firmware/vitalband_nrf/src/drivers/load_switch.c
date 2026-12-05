#include "drivers/load_switch.h"
#include "app/vitalband_types.h"

static bool g_m2_enabled = false;

int load_switch_init(void)
{
    /* TODO: Configure Zephyr GPIO DT spec for M2 EN_SENS load switch (active state per hardware) */
    g_m2_enabled = false;
    return VB_OK;
}

int load_switch_set_m2(bool enabled)
{
    g_m2_enabled = enabled;
    return VB_OK;
}

bool load_switch_get_m2(void)
{
    return g_m2_enabled;
}
