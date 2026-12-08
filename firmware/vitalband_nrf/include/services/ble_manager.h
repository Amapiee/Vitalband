#ifndef BLE_MANAGER_H
#define BLE_MANAGER_H

#include "../app/vitalband_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Transport hook called when BLE manager emits an encoded packet to smartphone. */
typedef int (*ble_tx_fn_t)(const uint8_t *data, size_t len, void *ctx);

/** Initialize BLE manager state and retry budget. */
int ble_manager_init(uint8_t max_retries_per_session);

/** Register a transport callback (Zephyr GATT notify or test mock). */
void ble_manager_set_tx_callback(ble_tx_fn_t cb, void *ctx);

/** Notify BLE manager of connection state change. */
void ble_manager_on_connection_changed(bool connected);

/** Query whether smartphone BLE link is connected. */
bool ble_manager_is_connected(void);

/** Start a BLE transfer session (resets session retry counter & cursor). */
int ble_manager_start_transfer(void);

/** Stop/suspend BLE transfer session cleanly. */
void ble_manager_stop_transfer(void);

/** Send pending unacknowledged records from storage_manager over BLE. */
int ble_manager_send_pending_records(void);

/** Handle incoming encoded command/ACK packet from smartphone. */
int ble_manager_on_rx_packet(const uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* BLE_MANAGER_H */
