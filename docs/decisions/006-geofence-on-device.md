# ADR-006: Geofence calculation on STM32 (Haversine) over server-side

**Status:** Accepted | **Date:** 2026-05-20

## Context
Geofence breach alerts need to fire even when the WiFi/MQTT connection is down. Server-side processing cannot generate alerts during connectivity outages.

## Decision
Run the Haversine great-circle distance formula on STM32 in `StateMachine_Task`. The `alert` bit is set in firmware before the telemetry frame is transmitted. The MQTT topic `tracker/status` carries the alert when connectivity is restored.

## Alternatives Considered
- **Node-RED rule on server:** Simple to implement but alert is lost if MQTT is down when the breach occurs.
- **GPS module GEOFENCE mode:** NEO-6M supports hardware geofence but only circular with limited accuracy; not programmable at runtime.

## Consequences
+~30 bytes of trigonometric code on STM32 (sinf/cosf/atan2f from newlib). Geofence center and radius are runtime-configurable via CMD message. Alert fires within one StateMachine_Task cycle (200ms) of a breach.
