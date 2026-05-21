#include "tasks/state_machine_task.h"
#include "tasks/gps_task.h"
#include "tasks/classifier_task.h"
#include "tasks/watchdog_task.h"
#include "protocol/uart_frame.h"
#include "types.h"
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

float g_geofence_lat      = 42.3601f;
float g_geofence_lon      = -71.0589f;
float g_geofence_radius_m = 200.0f;

extern UART_HandleTypeDef huart3; /* ESP32 link */

static float haversine_m(float lat1, float lon1, float lat2, float lon2) {
    const float R = 6371000.0f;
    float dlat = (lat2 - lat1) * (float)M_PI / 180.0f;
    float dlon = (lon2 - lon1) * (float)M_PI / 180.0f;
    float a = sinf(dlat/2)*sinf(dlat/2) +
              cosf(lat1*(float)M_PI/180.0f) * cosf(lat2*(float)M_PI/180.0f) *
              sinf(dlon/2)*sinf(dlon/2);
    return R * 2.0f * atan2f(sqrtf(a), sqrtf(1.0f - a));
}

static void send_telemetry(const Telemetry_t *t) {
    char json[300];
    int n = snprintf(json, sizeof(json),
        "{\"lat\":%.6f,\"lon\":%.6f,\"speed_kmh\":%.1f,"
        "\"hdop\":%.1f,\"sats\":%u,\"motion\":\"%s\","
        "\"accel_rms_g\":%.3f,\"fft_peak_hz\":%.2f,"
        "\"geofence\":\"%s\",\"alert\":%s}",
        t->gps.lat, t->gps.lon, t->gps.speed_kmh,
        t->gps.hdop, t->gps.sats,
        t->motion.state == MOTION_STATIONARY ? "STATIONARY" :
        t->motion.state == MOTION_WALKING    ? "WALKING"    :
        t->motion.state == MOTION_DRIVING    ? "DRIVING"    : "UNKNOWN",
        t->motion.accel_rms_g, t->motion.fft_peak_hz,
        t->geofence_inside ? "INSIDE" : "OUTSIDE",
        t->alert ? "true" : "false");

    UartFrame_t frame = { .type = UART_MSG_TELEMETRY, .len = (uint8_t)n };
    memcpy(frame.payload, json, n);
    uint8_t buf[300];
    size_t  out_len;
    uart_frame_encode(&frame, buf, &out_len);
    HAL_UART_Transmit(&huart3, buf, (uint16_t)out_len, 100);
}

void StateMachine_Task(void *pvParameters) {
    GpsFix_t       gps    = {0};
    MotionResult_t motion = {0};
    MotionState_t  prev_state = MOTION_UNKNOWN;
    TickType_t     last_send  = 0;

    for (;;) {
        xQueuePeek(xGpsQueue,    &gps,    pdMS_TO_TICKS(50));
        xQueuePeek(xMotionQueue, &motion, pdMS_TO_TICKS(50));

        float dist   = haversine_m(gps.lat, gps.lon, g_geofence_lat, g_geofence_lon);
        bool  inside = (dist <= g_geofence_radius_m);
        bool  alert  = (!inside) || (!gps.valid);

        Telemetry_t t = { .gps = gps, .motion = motion,
                          .geofence_inside = inside, .alert = alert };

        TickType_t now          = xTaskGetTickCount();
        bool       state_changed = (motion.state != prev_state);
        prev_state = motion.state;

        if ((now - last_send) >= pdMS_TO_TICKS(5000) || state_changed || alert) {
            send_telemetry(&t);
            last_send = now;
        }
        heartbeat_set(HB_SM_TASK);
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}
