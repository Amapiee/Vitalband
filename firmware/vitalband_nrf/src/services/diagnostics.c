#include "services/diagnostics.h"
#include <stddef.h>

static vb_diag_snapshot_t g_diag = {
    .reset_count = 0u,
    .error_count = 0u,
    .last_fault = VB_FAULT_NONE,
    .last_fault_ts_ms = 0u
};

void diagnostics_init(void)
{
    g_diag.error_count = 0u;
    g_diag.last_fault = VB_FAULT_NONE;
    g_diag.last_fault_ts_ms = 0u;
}

void diagnostics_record_fault(vb_fault_code_t code, uint64_t timestamp_ms)
{
    g_diag.error_count++;
    g_diag.last_fault = code;
    g_diag.last_fault_ts_ms = timestamp_ms;
}

void diagnostics_clear_fault(void)
{
    g_diag.last_fault = VB_FAULT_NONE;
}

void diagnostics_increment_reset_count(void)
{
    g_diag.reset_count++;
}

void diagnostics_get_snapshot(vb_diag_snapshot_t *snapshot)
{
    if (snapshot != NULL) {
        *snapshot = g_diag;
    }
}
