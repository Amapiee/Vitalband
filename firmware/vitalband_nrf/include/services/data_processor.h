#ifndef DATA_PROCESSOR_H
#define DATA_PROCESSOR_H

#include "../app/vitalband_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Initialize data processor state. */
void data_processor_init(void);

/**
 * Normalize a raw sensor record into a processed sample.
 * Performs range sanity checks and unit normalization without touching Flash.
 */
int data_processor_process(const vb_sensor_record_t *raw, vb_processed_sample_t *out);

#ifdef __cplusplus
}
#endif

#endif /* DATA_PROCESSOR_H */
