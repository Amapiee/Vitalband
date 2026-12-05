#include "test_harness.h"
#include "drivers/external_flash.h"
#include "protocols/phone_protocol.h"
#include "services/ble_manager.h"
#include "services/sensor_manager.h"
#include "services/storage_manager.h"
#include <string.h>

typedef struct {
    uint32_t sent_count;
    bool fail_on_second;
} mock_ble_tx_ctx_t;

static int mock_ble_tx(const uint8_t *data, size_t len, void *ctx)
{
    (void)data;
    (void)len;
    mock_ble_tx_ctx_t *m = (mock_ble_tx_ctx_t *)ctx;
    if (m->fail_on_second && m->sent_count == 1u) {
        return VB_ERR_IO;
    }
    m->sent_count++;
    return VB_OK;
}

static void test_sensor_manager_sequence_and_timestamp_checks(void)
{
    TEST_ASSERT_EQ(VB_OK, sensor_manager_init());
    TEST_ASSERT_EQ(VB_OK, sensor_manager_start());

    vb_sensor_record_t r1 = {
        .sequence = 1u, .timestamp_ms = 1000u, .data_type = VB_DATA_TYPE_MOTION,
        .payload_length = 4u, .value = { 100 }, .is_valid = true
    };
    vb_sensor_record_t r1_dup = r1;
    vb_sensor_record_t r3_gap = {
        .sequence = 3u, .timestamp_ms = 2000u, .data_type = VB_DATA_TYPE_MOTION,
        .payload_length = 4u, .value = { 200 }, .is_valid = true
    };
    vb_sensor_record_t r4_bad_ts = {
        .sequence = 4u, .timestamp_ms = 1500u, .data_type = VB_DATA_TYPE_MOTION,
        .payload_length = 4u, .value = { 250 }, .is_valid = true
    };

    TEST_ASSERT_EQ(VB_OK, sensor_manager_push_record(&r1));
    TEST_ASSERT_EQ(VB_ERR_PROTOCOL, sensor_manager_push_record(&r1_dup));
    TEST_ASSERT_EQ(VB_OK, sensor_manager_push_record(&r3_gap));
    TEST_ASSERT_EQ(VB_ERR_PROTOCOL, sensor_manager_push_record(&r4_bad_ts));

    vb_sensor_stats_t stats;
    sensor_manager_get_stats(&stats);
    TEST_ASSERT_EQ(2u, stats.packets_accepted);
    TEST_ASSERT_EQ(1u, stats.packets_dropped_duplicate);
    TEST_ASSERT_EQ(1u, stats.packets_dropped_invalid);
    TEST_ASSERT_EQ(1u, stats.sequence_gaps);
}

static void test_storage_queue_ack_and_power_loss_recovery(void)
{
    TEST_ASSERT_EQ(VB_OK, external_flash_erase_all());
    TEST_ASSERT_EQ(VB_OK, storage_manager_init());
    TEST_ASSERT_EQ(0u, storage_manager_pending_count());

    vb_sensor_record_t r1 = {
        .sequence = 10u, .timestamp_ms = 5000u, .data_type = VB_DATA_TYPE_MOTION,
        .payload_length = 8u, .value = { 300, 75 }, .is_valid = true
    };
    vb_sensor_record_t r2 = {
        .sequence = 11u, .timestamp_ms = 6000u, .data_type = VB_DATA_TYPE_MOTION,
        .payload_length = 8u, .value = { 450, 90 }, .is_valid = true
    };

    TEST_ASSERT_EQ(VB_OK, storage_manager_append(&r1));
    TEST_ASSERT_EQ(VB_OK, storage_manager_append(&r1)); /* duplicate append ignored */
    TEST_ASSERT_EQ(VB_OK, storage_manager_append(&r2));
    TEST_ASSERT_EQ(2u, storage_manager_pending_count());

    /* ACK only r1 */
    TEST_ASSERT_EQ(VB_OK, storage_manager_mark_acked(10u));
    TEST_ASSERT_EQ(1u, storage_manager_pending_count());

    /* Simulate power-cycle / reboot by re-initializing storage_manager from flash */
    TEST_ASSERT_EQ(VB_OK, storage_manager_init());
    TEST_ASSERT_EQ(1u, storage_manager_pending_count());

    vb_storage_cursor_t cursor = { .next_sequence = 0u };
    vb_sensor_record_t out;
    TEST_ASSERT_EQ(VB_OK, storage_manager_get_next_pending(&cursor, &out));
    TEST_ASSERT_EQ(11u, out.sequence);
    TEST_ASSERT_EQ(VB_ERR_EMPTY, storage_manager_get_next_pending(&cursor, &out));
}

static void test_ble_disconnect_and_resume_after_ack(void)
{
    TEST_ASSERT_EQ(VB_OK, external_flash_erase_all());
    TEST_ASSERT_EQ(VB_OK, storage_manager_init());
    TEST_ASSERT_EQ(VB_OK, ble_manager_init(3u));

    vb_sensor_record_t r1 = {
        .sequence = 1u, .timestamp_ms = 1000u, .data_type = VB_DATA_TYPE_MOTION,
        .payload_length = 4u, .value = { 100 }, .is_valid = true
    };
    vb_sensor_record_t r2 = {
        .sequence = 2u, .timestamp_ms = 2000u, .data_type = VB_DATA_TYPE_MOTION,
        .payload_length = 4u, .value = { 200 }, .is_valid = true
    };
    TEST_ASSERT_EQ(VB_OK, storage_manager_append(&r1));
    TEST_ASSERT_EQ(VB_OK, storage_manager_append(&r2));

    mock_ble_tx_ctx_t ctx = { .sent_count = 0u, .fail_on_second = true };
    ble_manager_set_tx_callback(mock_ble_tx, &ctx);
    ble_manager_on_connection_changed(true);
    TEST_ASSERT_EQ(VB_OK, ble_manager_start_transfer());

    /* First record sends, second fails mid-session */
    TEST_ASSERT_EQ(VB_ERR_IO, ble_manager_send_pending_records());
    TEST_ASSERT_EQ(1u, ctx.sent_count);

    /* Smartphone ACKs sequence 1 before disconnect */
    uint8_t ack_pkt[16];
    size_t ack_len = 0u;
    TEST_ASSERT_EQ(VB_OK, phone_protocol_encode_ack(1u, ack_pkt, sizeof(ack_pkt), &ack_len));
    TEST_ASSERT_EQ(VB_OK, ble_manager_on_rx_packet(ack_pkt, ack_len));
    TEST_ASSERT_EQ(1u, storage_manager_pending_count());

    /* Reconnect and resume: only sequence 2 should remain */
    ble_manager_on_connection_changed(false);
    ctx.fail_on_second = false;
    ctx.sent_count = 0u;
    ble_manager_on_connection_changed(true);
    TEST_ASSERT_EQ(VB_OK, ble_manager_start_transfer());
    TEST_ASSERT_EQ(VB_OK, ble_manager_send_pending_records());
    TEST_ASSERT_EQ(1u, ctx.sent_count);
}

void run_sensor_and_storage_tests(void)
{
    printf("Suite: Sensor & Storage & BLE\n");
    RUN_TEST(test_sensor_manager_sequence_and_timestamp_checks);
    RUN_TEST(test_storage_queue_ack_and_power_loss_recovery);
    RUN_TEST(test_ble_disconnect_and_resume_after_ack);
}
