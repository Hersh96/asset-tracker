# ADR-001: FreeRTOS task-based architecture over bare-metal superloop

**Status:** Accepted | **Date:** 2026-05-20

## Context
GPS and IMU need deterministic independent timing. GPS idle-line events arrive asynchronously; IMU must sample at exactly 100Hz. A single superloop cannot meet both without timing interference.

## Decision
Use FreeRTOS with 5 single-responsibility tasks communicating via queues. Tasks block on queue reads; no polling, no shared globals.

## Alternatives Considered
- **Bare-metal ISR + superloop:** Simpler but GPS parsing in ISR context causes stack pressure; no clean way to prioritize IMU sampling.
- **CMSIS-RTOS2:** More portable abstraction but adds indirection with no benefit for a single-MCU project.

## Consequences
~4KB RAM overhead for FreeRTOS kernel + task stacks. Gains: clean task isolation, priority-based scheduling, deterministic 100Hz IMU sampling, and natural ACK/retry structure for UART comms.
