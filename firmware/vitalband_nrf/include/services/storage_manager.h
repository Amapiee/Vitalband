#ifndef STORAGE_MANAGER_H
#define STORAGE_MANAGER_H

#include "../app/vitalband_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Initialize storage manager and recover queue metadata from external flash. */
int storage_manager_init(void);

/** Append a sensor record into persistent flash queue (idempotent on duplicate sequence). */
int storage_manager_append(const vb_sensor_record_t *record);

/** Read the next unacknowledged record starting from cursor. */
int storage_manager_get_next_pending(vb_storage_cursor_t *cursor,
                                     vb_sensor_record_t *record);

/** Mark records up to and including `sequence` (or matching `sequence`) as ACKed. */
int storage_manager_mark_acked(uint32_t sequence);

/** Flush metadata safely before entering SLEEP or LOW_BATTERY. */
int storage_manager_flush(void);

/** Return count of records still awaiting smartphone ACK. */
uint32_t storage_manager_pending_count(void);

#ifdef __cplusplus
}
#endif

#endif /* STORAGE_MANAGER_H */
