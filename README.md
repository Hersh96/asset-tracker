# IoT Asset Tracker with Edge Motion Intelligence

[![CI](https://github.com/YOUR_USERNAME/asset-tracker/actions/workflows/build.yml/badge.svg)](https://github.com/YOUR_USERNAME/asset-tracker/actions)

GPS asset tracker with on-device FFT motion classification. STM32 Nucleo F446RE + ESP32 → Mosquitto → InfluxDB → Grafana.

**[Interactive Block Diagram →](https://YOUR_USERNAME.github.io/asset-tracker/)**

## Features

- FreeRTOS 5-task architecture on STM32 (GPS, IMU, Classifier, StateMachine, Watchdog)
- CMSIS DSP FFT motion classifier — STATIONARY / WALKING / DRIVING on-device, ~200µs/window
- Binary UART protocol with CRC-CCITT between STM32 and ESP32
- OTA updates: HTTP for ESP32, ROM UART bootloader (AN3155) for STM32
- Self-hosted backend: one `docker compose up -d` starts the full stack
- Host-side unit tests (Unity) — no hardware required for CI

## Hardware

| Part | Role |
|---|---|
| STM32 Nucleo F446RE | Real-time core, FreeRTOS |
| ESP32 DevKit | WiFi gateway, MQTT, OTA |
| NEO-6M GPS | Position + speed |
| MPU-6050 | Accelerometer (100Hz) |

See [docs/hardware/cubemx-config.md](docs/hardware/cubemx-config.md) for CubeMX settings and [docs/hardware/wiring.md](docs/hardware/wiring.md) for pin assignments.

## Quick Start

```bash
# Backend
cd infra && docker compose up -d

# ESP32
cd firmware/esp32 && pio run --target upload

# STM32: open firmware/stm32/ in STM32CubeIDE and flash

# Host unit tests
cmake -S tests -B tests/build && cmake --build tests/build && ctest --test-dir tests/build

# Dashboard
open http://localhost:3000  # admin / admin
```

## Architecture Decisions

Six ADRs in [docs/decisions/](docs/decisions/) explain every major design choice:

| ADR | Decision |
|---|---|
| [001](docs/decisions/001-freertos-vs-baremetal.md) | FreeRTOS over bare-metal superloop |
| [002](docs/decisions/002-fft-edge-classifier.md) | FFT motion classifier on STM32 FPU |
| [003](docs/decisions/003-uart-frame-protocol.md) | Binary UART frame with CRC-CCITT |
| [004](docs/decisions/004-rom-bootloader-ota.md) | STM32 OTA via ST ROM bootloader |
| [005](docs/decisions/005-influxdb-tag-vs-field.md) | InfluxDB tag vs. field placement |
| [006](docs/decisions/006-geofence-on-device.md) | Geofence runs on STM32 (Haversine) |

## Tech Stack

`C` · `FreeRTOS` · `CMSIS DSP` · `STM32 HAL` · `ESP32/Arduino` · `PlatformIO` · `MQTT` · `Docker` · `InfluxDB` · `Grafana` · `GitHub Actions` · `Unity`
