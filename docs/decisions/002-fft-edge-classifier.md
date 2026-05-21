# ADR-002: FFT-based motion classification on STM32 (edge, not cloud)

**Status:** Accepted | **Date:** 2026-05-20

## Context
Sending 100Hz raw IMU data over WiFi wastes bandwidth and requires always-on cloud connectivity. Motion state needs to be determined with ~1s latency for geofence alerting.

## Decision
Run `arm_rfft_fast_f32` (CMSIS DSP) on the Cortex-M4 FPU over 128-sample windows. Peak FFT bin and RMS classify STATIONARY/WALKING/DRIVING on-device. Only the 3-value result leaves the STM32.

## Alternatives Considered
- **Cloud-side ML model:** Requires permanent connectivity, adds latency, and sends raw sensor data.
- **Simple threshold on RMS only:** Cannot distinguish WALKING from low-amplitude DRIVING vibration.

## Consequences
~200µs per 128-sample window on the Cortex-M4 FPU. Extra 1KB stack for FFT buffers. Bandwidth reduction ~99% (3 floats instead of 100×3 floats per second). No raw sensor data leaves the device.
