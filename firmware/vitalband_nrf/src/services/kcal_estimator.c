#include "services/kcal_estimator.h"
#include <stddef.h>

static uint32_t g_user_weight_grams = 65000u;
static uint32_t g_total_cal = 0u;

void kcal_estimator_init(uint32_t user_weight_grams)
{
    g_user_weight_grams = (user_weight_grams > 0u) ? user_weight_grams : 65000u;
    g_total_cal = 0u;
}

int kcal_estimator_update(const vb_processed_sample_t *sample,
                          uint32_t delta_ms,
                          uint32_t *out_delta_cal,
                          uint32_t *out_total_cal)
{
    if (sample == NULL || !sample->is_valid) {
        return VB_ERR_INVALID_ARG;
    }

    /*
     * Placeholder prototype energy expenditure model (not clinically validated):
     * Estimate METs in tenths (10 = 1.0 MET resting, up to 120 = 12.0 MET vigorous)
     * from motion_magnitude_mg and heart_rate_bpm, then scale by weight and time.
     *
     * Formula: cal_per_hour ~= MET * weight_kg * 1000 (small calories)
     * delta_cal = (MET_tenths * weight_kg * delta_ms) / 36000
     */
    uint32_t met_tenths = 10u;
    if (sample->motion_magnitude_mg > 0) {
        uint32_t motion_contrib = (uint32_t)sample->motion_magnitude_mg / 150u;
        met_tenths += motion_contrib;
    }
    if (sample->heart_rate_bpm > 70) {
        uint32_t hr_contrib = (uint32_t)(sample->heart_rate_bpm - 70) / 5u;
        met_tenths += hr_contrib;
    }
    if (met_tenths > 120u) {
        met_tenths = 120u;
    }

    uint64_t weight_kg = g_user_weight_grams / 1000u;
    if (weight_kg == 0u) {
        weight_kg = 1u;
    }

    uint64_t num = (uint64_t)met_tenths * weight_kg * (uint64_t)delta_ms;
    uint32_t delta_cal = (uint32_t)(num / 36000u);

    g_total_cal += delta_cal;

    if (out_delta_cal != NULL) {
        *out_delta_cal = delta_cal;
    }
    if (out_total_cal != NULL) {
        *out_total_cal = g_total_cal;
    }
    return VB_OK;
}

uint32_t kcal_estimator_get_total_cal(void)
{
    return g_total_cal;
}
