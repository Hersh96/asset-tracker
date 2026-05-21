#pragma once
#include "FreeRTOS.h"
#include "task.h"

/* Notified by IMU_Task when a 128-sample window is ready */
extern TaskHandle_t xClassifierTaskHandle;
/* Handle for IMU_Task — used by Classifier_Task to ACK buffer release */
extern TaskHandle_t xIMUTaskHandle;
/* Shared sample buffer — written by IMU_Task, read by Classifier_Task.
   Protected by task notification handshake (no mutex needed). */
extern float g_imu_window[128];

void IMU_Task(void *pvParameters);
