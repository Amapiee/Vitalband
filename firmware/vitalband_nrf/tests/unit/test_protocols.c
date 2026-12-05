#include "test_harness.h"
#include "protocols/m1_protocol.h"
#include "protocols/m2_protocol.h"
#include "protocols/phone_protocol.h"
#include <string.h>

static void test_m2_protocol_roundtrip_and_errors(void)
{
    vb_sensor_record_t src = {
        .sequence = 42u,
        .timestamp_ms = 123456789ULL,
        .data_type = VB_DATA_TYPE_MOTION,
        .payload_length = 12u,
        .value = { 1050, 82, 3650, 0, 0, 0, 0, 0 },
        .is_valid = true
    };
    uint8_t buf[M2_MAX_FRAME_SIZE];
    size_t out_len = 0u;

    TEST_ASSERT_EQ(VB_OK, m2_protocol_encode(&src, buf, sizeof(buf), &out_len));
    TEST_ASSERT_EQ(M2_HEADER_SIZE + 12u + M2_CRC_SIZE, out_len);

    vb_sensor_record_t decoded;
    TEST_ASSERT_EQ(VB_OK, m2_protocol_decode(buf, out_len, &decoded));
    TEST_ASSERT_EQ(src.sequence, decoded.sequence);
    TEST_ASSERT_EQ(src.timestamp_ms, decoded.timestamp_ms);
    TEST_ASSERT_EQ(src.value[0], decoded.value[0]);
    TEST_ASSERT_EQ(src.value[1], decoded.value[1]);
    TEST_ASSERT_EQ(src.value[2], decoded.value[2]);

    /* Truncated length */
    TEST_ASSERT_EQ(VB_ERR_PROTOCOL, m2_protocol_decode(buf, out_len - 1u, &decoded));

    /* Corrupted CRC */
    uint8_t bad_crc[M2_MAX_FRAME_SIZE];
    memcpy(bad_crc, buf, out_len);
    bad_crc[out_len - 1u] ^= 0xFFu;
    TEST_ASSERT_EQ(VB_ERR_CRC, m2_protocol_decode(bad_crc, out_len, &decoded));

    /* Unsupported version */
    uint8_t bad_ver[M2_MAX_FRAME_SIZE];
    memcpy(bad_ver, buf, out_len);
    bad_ver[2] = 0x09u;
    TEST_ASSERT_EQ(VB_ERR_UNSUPPORTED_VERSION, m2_protocol_decode(bad_ver, out_len, &decoded));
}

static void test_m1_protocol_roundtrip_and_errors(void)
{
    vb_power_status_t st = {
        .battery_millivolt = 3720u,
        .battery_percent = 64,
        .is_charging = true,
        .is_low_battery = false
    };
    uint8_t buf[M1_FRAME_SIZE];
    size_t out_len = 0u;

    TEST_ASSERT_EQ(VB_OK, m1_protocol_encode(&st, buf, sizeof(buf), &out_len));
    TEST_ASSERT_EQ(M1_FRAME_SIZE, out_len);

    vb_power_status_t dec;
    TEST_ASSERT_EQ(VB_OK, m1_protocol_decode(buf, out_len, &dec));
    TEST_ASSERT_EQ(3720u, dec.battery_millivolt);
    TEST_ASSERT_EQ(64, dec.battery_percent);
    TEST_ASSERT(dec.is_charging);
    TEST_ASSERT(!dec.is_low_battery);

    buf[8] ^= 0x01u;
    TEST_ASSERT_EQ(VB_ERR_CRC, m1_protocol_decode(buf, out_len, &dec));
}

static void test_phone_protocol_ack_and_record(void)
{
    uint8_t ack_buf[16];
    size_t ack_len = 0u;
    TEST_ASSERT_EQ(VB_OK, phone_protocol_encode_ack(99u, ack_buf, sizeof(ack_buf), &ack_len));

    phone_msg_type_t type = PHONE_MSG_SYNC_REQ;
    phone_ack_t ack = { 0u };
    TEST_ASSERT_EQ(VB_OK, phone_protocol_decode_command(ack_buf, ack_len, &type, &ack));
    TEST_ASSERT_EQ(PHONE_MSG_ACK, type);
    TEST_ASSERT_EQ(99u, ack.acked_sequence);

    ack_buf[ack_len - 1u] ^= 0x55u;
    TEST_ASSERT_EQ(VB_ERR_CRC, phone_protocol_decode_command(ack_buf, ack_len, &type, &ack));
}

void run_protocol_tests(void)
{
    printf("Suite: Protocols\n");
    RUN_TEST(test_m2_protocol_roundtrip_and_errors);
    RUN_TEST(test_m1_protocol_roundtrip_and_errors);
    RUN_TEST(test_phone_protocol_ack_and_record);
}
