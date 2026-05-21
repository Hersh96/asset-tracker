#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    float    lat;
    float    lon;
    float    speed_kmh;
    float    hdop;
    uint8_t  sats;
    uint32_t timestamp;   /* Unix epoch from GPS */
    bool     valid;
} GpsFix_t;

typedef enum {
    MOTION_STATIONARY = 0,
    MOTION_WALKING,
    MOTION_DRIVING,
    MOTION_UNKNOWN
} MotionState_t;

typedef struct {
    MotionState_t state;
    float         accel_rms_g;
    float         fft_peak_hz;
} MotionResult_t;

typedef struct {
    GpsFix_t       gps;
    MotionResult_t  motion;
    bool            geofence_inside;
    bool            alert;
} Telemetry_t;

/* Heartbeat bitmask — one bit per FreeRTOS task */
#define HB_GPS_TASK         (1U << 0)
#define HB_IMU_TASK         (1U << 1)
#define HB_CLASSIFIER_TASK  (1U << 2)
#define HB_SM_TASK          (1U << 3)
#define HB_ALL_TASKS        (0x0FU)
