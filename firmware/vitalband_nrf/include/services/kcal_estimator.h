#ifndef KCAL_ESTIMATOR_H
#define KCAL_ESTIMATOR_H

#include "../app/vitalband_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Initialize kcal estimator (resets cumulative counters). */
void kcal_estimator_init(uint32_t user_weight_grams);

/**
 * Estimate energy expenditure in millicalories (1 kcal = 1,000,000 mcal;
 * 1 cal = 1000 mcal) for a time interval delta_ms using normalized sample.
 * Placeholder prototype model; replace with validated algorithm once specified.
 */
int kcal_estimator_update(const vb_processed_sample_t *sample,
                          uint32_t delta_ms,
                          uint32_t *out_delta_cal,
                          uint32_t *out_total_cal);

/** Return cumulative estimated calories (in small calories; divide by 1000 for kcal). */
uint32_t kcal_estimator_get_total_cal(void);

#ifdef __cplusplus
}
#endif

#endif /* KCAL_ESTIMATOR_H */
