# ADR-005: InfluxDB tag vs. field placement for query performance

**Status:** Accepted | **Date:** 2026-05-20

## Context
InfluxDB tags are indexed (O(log n) lookup); fields are not (full series scan). Incorrect placement causes Grafana variable dropdowns to break and queries to time out on large datasets.

## Decision
`motion`, `device_id`, and `geofence` are **tags** because they are used as Grafana variable filters. All numeric measurements (`lat`, `lon`, `speed_kmh`, `accel_rms_g`, `fft_peak_hz`, `hdop`) and `alert` (boolean) are **fields** because they are time-series aggregated.

## Alternatives Considered
- **All fields:** Simpler schema but Grafana variable queries (`SHOW TAG VALUES`) fail; filtering is O(n) scan.
- **All tags:** InfluxDB cardinality explodes on continuous float values; high-cardinality tags degrade write performance.

## Consequences
Tag cardinality is bounded (3 motion states × 2 geofence states × N devices). Grafana filters work correctly. Numeric fields support `mean()`, `max()`, and window aggregations efficiently.
