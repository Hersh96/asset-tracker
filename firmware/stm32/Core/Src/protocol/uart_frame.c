#include "protocol/uart_frame.h"
#include <string.h>

/* CRC-CCITT, polynomial 0x1021 */
uint16_t uart_frame_crc16(const uint8_t *data, size_t len) {
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < len; i++) {
        crc ^= (uint16_t)data[i] << 8;
        for (int b = 0; b < 8; b++)
            crc = (crc & 0x8000) ? (crc << 1) ^ 0x1021 : (crc << 1);
    }
    return crc;
}

UartFrameError_t uart_frame_encode(const UartFrame_t *frame, uint8_t *buf, size_t *out_len) {
    if (!frame || !buf || !out_len) return UART_FRAME_ERR_LEN;
    buf[0] = UART_FRAME_START;
    buf[1] = frame->len;
    buf[2] = frame->type;
    memcpy(&buf[3], frame->payload, frame->len);
    uint16_t crc = uart_frame_crc16(&buf[1], 2 + frame->len);
    buf[3 + frame->len]     = (uint8_t)(crc >> 8);
    buf[3 + frame->len + 1] = (uint8_t)(crc & 0xFF);
    *out_len = UART_FRAME_OVERHEAD + frame->len;
    return UART_FRAME_OK;
}

UartFrameError_t uart_frame_decode(const uint8_t *buf, size_t len, UartFrame_t *out) {
    if (!buf || !out || len == 0) return UART_FRAME_ERR_LEN;
    if (buf[0] != UART_FRAME_START) return UART_FRAME_ERR_START;
    uint8_t payload_len = buf[1];
    if (len < (size_t)(UART_FRAME_OVERHEAD + payload_len)) return UART_FRAME_ERR_LEN;
    uint16_t expected = uart_frame_crc16(&buf[1], 2 + payload_len);
    uint16_t actual   = ((uint16_t)buf[3 + payload_len] << 8) | buf[3 + payload_len + 1];
    if (expected != actual) return UART_FRAME_ERR_CRC;
    out->type = buf[2];
    out->len  = payload_len;
    memcpy(out->payload, &buf[3], payload_len);
    return UART_FRAME_OK;
}
