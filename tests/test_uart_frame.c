#include "unity.h"
#include "protocol/uart_frame.h"
#include <string.h>

void setUp(void) {}
void tearDown(void) {}

void test_encode_decode_roundtrip(void) {
    UartFrame_t tx = { .type = UART_MSG_TELEMETRY, .len = 5 };
    memcpy(tx.payload, "hello", 5);

    uint8_t buf[270];
    size_t out_len;
    TEST_ASSERT_EQUAL(UART_FRAME_OK, uart_frame_encode(&tx, buf, &out_len));
    TEST_ASSERT_EQUAL(5 + UART_FRAME_OVERHEAD, out_len);

    UartFrame_t rx;
    TEST_ASSERT_EQUAL(UART_FRAME_OK, uart_frame_decode(buf, out_len, &rx));
    TEST_ASSERT_EQUAL(UART_MSG_TELEMETRY, rx.type);
    TEST_ASSERT_EQUAL(5, rx.len);
    TEST_ASSERT_EQUAL_MEMORY("hello", rx.payload, 5);
}

void test_decode_bad_start_byte_returns_error(void) {
    uint8_t buf[10] = { 0x00, 0x01, 0x01, 'A', 0x00, 0x00 };
    UartFrame_t rx;
    TEST_ASSERT_EQUAL(UART_FRAME_ERR_START, uart_frame_decode(buf, 6, &rx));
}

void test_decode_crc_mismatch_returns_error(void) {
    UartFrame_t tx = { .type = UART_MSG_HEARTBEAT, .len = 0 };
    uint8_t buf[270];
    size_t out_len;
    uart_frame_encode(&tx, buf, &out_len);
    buf[out_len - 1] ^= 0xFF; /* corrupt CRC */
    UartFrame_t rx;
    TEST_ASSERT_EQUAL(UART_FRAME_ERR_CRC, uart_frame_decode(buf, out_len, &rx));
}

void test_encode_max_payload(void) {
    UartFrame_t tx = { .type = UART_MSG_TELEMETRY, .len = 255 };
    memset(tx.payload, 0xAB, 255);
    uint8_t buf[270];
    size_t out_len;
    TEST_ASSERT_EQUAL(UART_FRAME_OK, uart_frame_encode(&tx, buf, &out_len));
    TEST_ASSERT_EQUAL(255 + UART_FRAME_OVERHEAD, out_len);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_encode_decode_roundtrip);
    RUN_TEST(test_decode_bad_start_byte_returns_error);
    RUN_TEST(test_decode_crc_mismatch_returns_error);
    RUN_TEST(test_encode_max_payload);
    return UNITY_END();
}
