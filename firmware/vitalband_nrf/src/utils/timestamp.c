#include "utils/vb_utils.h"

#ifdef __ZEPHYR__
#include <zephyr/kernel.h>
#endif

static uint64_t g_host_time_offset_ms = 0u;
static uint64_t g_host_sim_time_ms = 0u;

void vb_timestamp_init(void)
{
    g_host_time_offset_ms = 0u;
    g_host_sim_time_ms = 0u;
}

void vb_timestamp_set_ms(uint64_t now_ms)
{
#ifdef __ZEPHYR__
    uint64_t uptime = (uint64_t)k_uptime_get();
    g_host_time_offset_ms = (now_ms >= uptime) ? (now_ms - uptime) : 0u;
#else
    g_host_sim_time_ms = now_ms;
#endif
}

void vb_timestamp_advance_ms(uint64_t delta_ms)
{
    g_host_sim_time_ms += delta_ms;
}

uint64_t vb_timestamp_now_ms(void)
{
#ifdef __ZEPHYR__
    return (uint64_t)k_uptime_get() + g_host_time_offset_ms;
#else
    return g_host_sim_time_ms;
#endif
}

bool vb_timestamp_is_valid(uint64_t ts_ms, uint64_t prev_ts_ms)
{
    if (ts_ms == 0u) {
        return false;
    }
    if (prev_ts_ms > 0u && ts_ms < prev_ts_ms) {
        return false;
    }
    return true;
}
