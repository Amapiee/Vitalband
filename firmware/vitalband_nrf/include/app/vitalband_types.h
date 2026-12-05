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
    VB_ERR_INVALID_ARG = -1,
    VB_ERR_INVALID_STATE = -2,
    VB_ERR_NO_MEM = -3,
    VB_ERR_EMPTY = -4,
    VB_ERR_FULL = -5,
    VB_ERR_CRC = -6,
    VB_ERR_UNSUPPORTED_VERSION = -7,
    VB_ERR_PROTOCOL = -8,
    VB_ERR_TIMEOUT = -9,
    VB_ERR_IO = -10,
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

/** Sensor data type tags (prototype). */
typedef enum {
    VB_DATA_TYPE_UNKNOWN = 0,
    VB_DATA_TYPE_MOTION = 1,
    VB_DATA_TYPE_BIOSIGNAL = 2,
    VB_DATA_TYPE_KCAL_SUMMARY = 3
} vb_data_type_t;

/** Core sensor & processed record exchanged across services and storage. */
typedef struct {
    uint32_t sequence;
    uint64_t timestamp_ms;
    uint16_t data_type;
    uint16_t payload_length;
    int32_t value[8]; /**< Placeholder schema until M2 sensors are finalized. */
    bool is_valid;
} vb_sensor_record_t;

/** Normalized data produced by data_processor for kcal_estimator & storage. */
typedef struct {
    uint32_t sequence;
    uint64_t timestamp_ms;
    uint16_t data_type;
    int32_t motion_magnitude_mg;
    int32_t heart_rate_bpm;
    int32_t skin_temp_centi_c;
    bool is_valid;
} vb_processed_sample_t;

/** Power & battery status reported by M1 / battery_monitor. */
typedef struct {
    uint16_t battery_millivolt;
    int8_t battery_percent; /**< -1 if valid percentage is not yet available. */
    bool is_charging;
    bool is_low_battery;
} vb_power_status_t;

/** Cursor used by BLE transfer to iterate pending records in storage. */
typedef struct {
    uint32_t next_sequence;
} vb_storage_cursor_t;

#ifdef __cplusplus
}
#endif

#endif /* VITALBAND_TYPES_H */
