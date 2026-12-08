#include "services/ble_manager.h"
#include "services/storage_manager.h"
#include "protocols/phone_protocol.h"
#include <stddef.h>

// tx = transmit, cb = callback, ctx = context, fn = function, t = type, err = error, seq = sequence

static ble_tx_fn_t g_tx_cb = NULL;  // Callback function to send data over BLE
static void *g_tx_ctx = NULL;       // Context pointer for the BLE send callback
static bool g_connected = false;    // Kiem tra dang co ket noi BLE khong
static bool g_transfer_active = false;  // Kiem tra phien transfer
static uint8_t g_max_retries = 3u;      // Kiem tra so lan retry toi da cho moi phien transfer
static uint8_t g_session_retries = 0u;  // So lan retry hein tai
static vb_storage_cursor_t g_cursor = { .next_sequence = 0u };  // Con tro duyet storage

// Ham khoi tao BLE manager, dat so lan retry toi da cho moi phien transfer
int ble_manager_init(uint8_t max_retries_per_session)
{
    g_max_retries = (max_retries_per_session > 0u) ? max_retries_per_session : 1u;
    g_session_retries = 0u;
    g_connected = false;
    g_transfer_active = false;
    g_cursor.next_sequence = 0u;
    return VB_OK;
}

// Ham setter 
void ble_manager_set_tx_callback(ble_tx_fn_t cb, void *ctx)
{
    g_tx_cb = cb;
    g_tx_ctx = ctx;
}

// Ham callback khi ket noi BLE thay doi trang thai
void ble_manager_on_connection_changed(bool connected)
{
    g_connected = connected;
    if (!connected) {
        /* Reset cursor so next reconnect resumes from oldest unacked record */
        g_cursor.next_sequence = 0u;
    }
}

bool ble_manager_is_connected(void)
{
    return g_connected;
}

// Ham callback khi ket noi BLE 
int ble_manager_start_transfer(void)
{
    // Mo phien moi: reset retry, cursor va bat co active
    g_session_retries = 0u;
    g_cursor.next_sequence = 0u;
    g_transfer_active = true;
    return VB_OK;
}

void ble_manager_stop_transfer(void)
{
    g_transfer_active = false;
    g_cursor.next_sequence = 0u;
}

// Ham gui du lieuqua BLE, lay du lieu tu storage va gui den phone
int ble_manager_send_pending_records(void)
{
    // Ham guard daua vao: kiem tra co ket noi BLE va co callback gui du lieu khong
    if (!g_transfer_active || !g_connected || g_tx_cb == NULL) {
        return VB_ERR_INVALID_STATE;
    }

    vb_sensor_record_t record;
    uint8_t tx_buf[80];
    int get_err = VB_OK;

    // Vong lap chinh: lay du lieu tu storage va gui den phone
    while ((get_err = storage_manager_get_next_pending(&g_cursor, &record)) == VB_OK) {
        size_t tx_len = 0u;
        int err = phone_protocol_encode_record(&record, tx_buf, sizeof(tx_buf), &tx_len);
        if (err != VB_OK) {
            return err;
        }

        err = g_tx_cb(tx_buf, tx_len, g_tx_ctx);
        if (err != VB_OK) {
            g_session_retries++;
            /* Rewind cursor so record is retried rather than skipped */
            g_cursor.next_sequence = record.sequence;
            if (g_session_retries >= g_max_retries) {
                return VB_ERR_TIMEOUT;
            }
            return err;
        }
    }

    return (get_err == VB_ERR_EMPTY) ? VB_OK : get_err;
}

// Decode frame thanh type + ack, neu la ack thi mark acked, neu la sync req thi start transfer
int ble_manager_on_rx_packet(const uint8_t *data, size_t len)
{
    phone_msg_type_t type;
    phone_ack_t ack;
    int err = phone_protocol_decode_command(data, len, &type, &ack);
    if (err != VB_OK) {
        return err;
    }

    if (type == PHONE_MSG_ACK) {
        return storage_manager_mark_acked(ack.acked_sequence);
    }

    if (type == PHONE_MSG_SYNC_REQ) {
        return ble_manager_start_transfer();
    }

    return VB_ERR_PROTOCOL;
}
