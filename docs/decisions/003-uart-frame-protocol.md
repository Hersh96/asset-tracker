# ADR-003: Binary framed UART protocol with CRC-CCITT and ACK/retry

**Status:** Accepted | **Date:** 2026-05-20

## Context
Plain newline-delimited JSON over UART offers no corruption detection. Embedded UART links experience byte drops, especially during power-on transients.

## Decision
Frame format: `[0xAA][LEN:1][TYPE:1][PAYLOAD:0-255][CRC16:2]`. CRC-CCITT (polynomial 0x1021) covers LEN+TYPE+PAYLOAD. ESP32 sends ACK within 500ms; STM32 retries up to 3 times.

## Alternatives Considered
- **SPI with CS line:** Faster but requires 3 extra wires and is overkill for 5s telemetry interval.
- **Newline-delimited JSON:** Zero overhead per frame but silent data corruption on busy UART.

## Consequences
+5 bytes overhead per frame. CRC-CCITT detects all single-burst errors up to 16 bits. Binary framing allows non-ASCII payloads (future binary telemetry). ACK/retry adds at most 1.5s extra latency on lossy links.
