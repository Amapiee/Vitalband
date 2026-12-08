#ifndef VITALBAND_TYPES_H
#define VITALBAND_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Standard status / error codes used across VitalBand layers. */
typedef enum {
    VB_OK = 0,
    VB_ERR_INVALID_ARG = -1,    // Loi tham so khong hop le
    VB_ERR_INVALID_STATE = -2,  // Loi trang thai khong hop le
    VB_ERR_NO_MEM = -3,         // Khong du bo nho
    VB_ERR_EMPTY = -4,          // Rong
    VB_ERR_FULL = -5,           // Day
    VB_ERR_CRC = -6,            // Loi CRC
    VB_ERR_UNSUPPORTED_VERSION = -7,  // Version khong duoc ho tro
    VB_ERR_PROTOCOL = -8,       // Loi giao thuc
    VB_ERR_TIMEOUT = -9,        // Loi timeout
    VB_ERR_IO = -10,            // Loi IO
    VB_ERR_NOT_FOUND = -11
} vb_err_t;

/** Device operating states defined by the VitalBand FSM. */
typedef enum {
    VB_STATE_SHIP = 0,
    VB_STATE_SLEEP,
    VB_STATE_READY,
    VB_STATE_MEASUREMENT,
    VB_STATE_REST,
    VB_STATE_TRANSFER,
    VB_STATE_LOW_BATTERY,
    VB_STATE_FAULT,
    VB_STATE_COUNT
} vb_state_t;

// Loai du lieu cam bien
typedef enum {
    VB_DATA_TYPE_UNKNOWN = 0,       
    VB_DATA_TYPE_MOTION = 1,
    VB_DATA_TYPE_BIOSIGNAL = 2,
    VB_DATA_TYPE_KCAL_SUMMARY = 3
} vb_data_type_t;

// Ban ghi tho tu driver cam bien
typedef struct {
    uint32_t sequence;          // So thu tu cua ban ghi, tang dan theo thoi gian
    uint64_t timestamp_ms;      // Thoi gian ghi du lieu, tinh bang ms tu epoch
    uint16_t data_type;         // Loai du lieu cam bien, tuong ung voi vb_data_type_t
    uint16_t payload_length;    // Do dai du lieu cam bien, tinh bang byte
    int32_t value[8];           // Mang du lieu cam bien, co the chua nhieu gia tri tuong ung voi data_type     
    bool is_valid;
} vb_sensor_record_t;

// Ban ghi du lieu da xu ly tu du lieu cam bien
typedef struct {
    uint32_t sequence;          // So thu tu cua ban ghi, tang dan theo thoi gian
    uint64_t timestamp_ms;      // Thoi gian ghi du lieu, tinh bang ms tu epoch
    uint16_t data_type;         // Loai du lieu da xu ly, tuong ung voi vb_data_type_t
    int32_t motion_magnitude_mg; // Do lon chuyen dong, tinh bang mg
    int32_t heart_rate_bpm;     // Nhip do tim, tinh bang bpm
    int32_t skin_temp_centi_c;  // Nhiet do, tinh bang centi-celsius
    bool is_valid;
} vb_processed_sample_t;

// Trang thai nguon pin cua thiet bi
typedef struct {
    uint16_t battery_millivolt; // Ap suat nguon pin, tinh bang mV
    int8_t battery_percent;     // Phan tram nguon pin, tu -1 (khong biet) den 100 (day)
    bool is_charging;           // Trang thai sac pin, true neu dang sac, false neu khong sac
    bool is_low_battery;        // Trang thai pin thap, true neu nguon pin thap hon nguong, false neu nguon pin tren nguong
} vb_power_status_t;

// Cursor used by BLE transfer to iterate pending records in storage
typedef struct {
    uint32_t next_sequence;
} vb_storage_cursor_t;

#ifdef __cplusplus
}
#endif

#endif /* VITALBAND_TYPES_H */
