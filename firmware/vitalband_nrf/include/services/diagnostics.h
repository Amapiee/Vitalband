#ifndef DIAGNOSTICS_H
#define DIAGNOSTICS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    VB_FAULT_NONE = 0,
    VB_FAULT_M2_COMM = 1,
    VB_FAULT_FLASH_IO = 2,
    VB_FAULT_M1_POWER = 3,
    VB_FAULT_OVERFLOW = 4,
    VB_FAULT_INTERNAL = 5
} vb_fault_code_t;

typedef struct {
    uint32_t reset_count;
    uint32_t error_count;
    vb_fault_code_t last_fault;
    uint64_t last_fault_ts_ms;
} vb_diag_snapshot_t;

/** Initialize diagnostics counters and reset reason tracking. */
void diagnostics_init(void);

/** Record a fault code with timestamp. */
void diagnostics_record_fault(vb_fault_code_t code, uint64_t timestamp_ms);

/** Clear active fault after controlled recovery. */
void diagnostics_clear_fault(void);

/** Increment reset counter (called on boot/reset recovery). */
void diagnostics_increment_reset_count(void);

/** Read current diagnostics snapshot. */
void diagnostics_get_snapshot(vb_diag_snapshot_t *snapshot);

#ifdef __cplusplus
}
#endif

#endif /* DIAGNOSTICS_H */
