# ADR-004: STM32 OTA via ROM UART bootloader (AN3155) over custom bootloader

**Status:** Accepted | **Date:** 2026-05-20

## Context
Remote STM32 firmware updates are required. Custom bootloaders live in Flash sector 0 and can be overwritten, permanently bricking the device.

## Decision
Use the ST factory ROM UART bootloader (documented in AN3155) that ships on every STM32F4. ESP32 controls BOOT0 (GPIO4) and NRST (GPIO5) to enter bootloader mode, then runs the AN3155 protocol.

## Alternatives Considered
- **Custom Flash-resident bootloader:** Full control but risk of self-erase; adds ~8KB Flash overhead.
- **SWD OTA via debug port:** Requires J-Link or similar hardware; not practical for field updates.

## Consequences
Zero custom bootloader code on STM32. Risk: power loss during Flash erase leaves STM32 unbootable. Mitigation: bulk capacitor on power rail recommended for production. Full erase+write takes ~30s for a 256KB binary.
