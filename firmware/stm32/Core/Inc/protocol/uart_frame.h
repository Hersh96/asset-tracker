#pragma once
#include <stdint.h>
#include <stddef.h>

#define UART_FRAME_START    0xAAU
#define UART_FRAME_OVERHEAD 5U   /* START + LEN + TYPE + CRC16 */

#define UART_MSG_TELEMETRY  0x01U
#define UART_MSG_ACK        0x02U
#define UART_MSG_CMD        0x03U
#define UART_MSG_HEARTBEAT  0x04U
#define UART_MSG_OTA_READY  0x05U

typedef enum {
    UART_FRAME_OK = 0,
    UART_FRAME_ERR_START,
    UART_FRAME_ERR_CRC,
    UART_FRAME_ERR_LEN,
} UartFrameError_t;

typedef struct {
    uint8_t type;
    uint8_t len;
    uint8_t payload[255];
} UartFrame_t;

UartFrameError_t uart_frame_encode(const UartFrame_t *frame, uint8_t *buf, size_t *out_len);
UartFrameError_t uart_frame_decode(const uint8_t *buf, size_t len, UartFrame_t *out);
uint16_t         uart_frame_crc16(const uint8_t *data, size_t len);
