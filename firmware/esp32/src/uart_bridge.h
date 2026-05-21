#pragma once
#include <stdint.h>
#include <stddef.h>
#include <functional>

#define UART_FRAME_START    0xAAU
#define UART_FRAME_OVERHEAD 5U
#define UART_MSG_TELEMETRY  0x01U
#define UART_MSG_ACK        0x02U
#define UART_MSG_CMD        0x03U
#define UART_MSG_HEARTBEAT  0x04U
#define UART_MSG_OTA_READY  0x05U

struct UartFrame {
    uint8_t type;
    uint8_t len;
    uint8_t payload[255];
};

using FrameCallback = std::function<void(const UartFrame &)>;

void uart_bridge_init();
void uart_bridge_poll();
void uart_bridge_set_callback(FrameCallback cb);
void uart_bridge_send(const UartFrame &frame);
