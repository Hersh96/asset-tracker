#include "uart_bridge.h"
#include <Arduino.h>

static FrameCallback s_cb;
static uint8_t s_buf[270];
static size_t  s_pos = 0;

static uint16_t crc16(const uint8_t *data, size_t len) {
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < len; i++) {
        crc ^= (uint16_t)data[i] << 8;
        for (int b = 0; b < 8; b++)
            crc = (crc & 0x8000) ? (crc << 1) ^ 0x1021 : (crc << 1);
    }
    return crc;
}

void uart_bridge_init() { s_pos = 0; }

void uart_bridge_set_callback(FrameCallback cb) { s_cb = cb; }

void uart_bridge_poll() {
    while (Serial2.available()) {
        uint8_t byte = Serial2.read();
        if (s_pos == 0 && byte != UART_FRAME_START) continue;
        s_buf[s_pos++] = byte;
        if (s_pos < 3) continue;
        uint8_t payload_len = s_buf[1];
        size_t  expected    = UART_FRAME_OVERHEAD + payload_len;
        if (s_pos < expected) continue;
        uint16_t calc = crc16(&s_buf[1], 2 + payload_len);
        uint16_t rcvd = ((uint16_t)s_buf[3 + payload_len] << 8) | s_buf[3 + payload_len + 1];
        if (calc == rcvd && s_cb) {
            UartFrame f;
            f.type = s_buf[2];
            f.len  = payload_len;
            memcpy(f.payload, &s_buf[3], payload_len);
            s_cb(f);
            /* Send ACK */
            UartFrame ack = { .type = UART_MSG_ACK, .len = 0 };
            uart_bridge_send(ack);
        }
        s_pos = 0;
    }
}

void uart_bridge_send(const UartFrame &frame) {
    uint8_t buf[270];
    buf[0] = UART_FRAME_START;
    buf[1] = frame.len;
    buf[2] = frame.type;
    memcpy(&buf[3], frame.payload, frame.len);
    uint16_t crc = crc16(&buf[1], 2 + frame.len);
    buf[3 + frame.len]     = (uint8_t)(crc >> 8);
    buf[3 + frame.len + 1] = (uint8_t)(crc & 0xFF);
    Serial2.write(buf, UART_FRAME_OVERHEAD + frame.len);
}
