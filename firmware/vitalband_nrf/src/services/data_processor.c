#include "../../include/services/data_processor.h"
#include <string.h>

/*
Nhiệm vụ: chuẩn hóa dữ liệu thô từ M2 thành mẫu đã xử lý, an toàn để đưa sang kcal_estimator và storage_manager.
*/

// Sau khi chot schema du lieu, co the them bo loc de loai bo cac gia tri ngoai le
void data_processor_init(void)
{
    /* Stateless in prototype v1; filter state can live here when sensor schema is locked */
}

// Ham static de gioi han gia tri trong khoang [lo, hi]
static int32_t clamp_i32(int32_t v, int32_t lo, int32_t hi)
{
    if (v < lo) {
        return lo;
    }
    if (v > hi) {
        return hi;
    }
    return v;
}

// Ham chinh de chuyen doi du lieu thô sang du lieu da xu ly
int data_processor_process(const vb_sensor_record_t *raw, vb_processed_sample_t *out)
{
    if (raw == NULL || out == NULL) {
        return VB_ERR_INVALID_ARG;
    }
    if (!raw->is_valid || raw->timestamp_ms == 0u) {
        return VB_ERR_INVALID_ARG;
    }

    memset(out, 0, sizeof(*out));
    out->sequence = raw->sequence;
    out->timestamp_ms = raw->timestamp_ms;
    out->data_type = raw->data_type;

    /*
     * Prototype mapping:
     * value[0] = motion magnitude (mg), value[1] = heart rate (bpm), value[2] = skin temp (0.01 C)
     */
    out->motion_magnitude_mg = clamp_i32(raw->value[0], 0, 16000);
    out->heart_rate_bpm = clamp_i32(raw->value[1], 0, 240);
    out->skin_temp_centi_c = clamp_i32(raw->value[2], 1500, 4500);
    out->is_valid = true;
    return VB_OK;
}
