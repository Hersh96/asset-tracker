#include "tasks/classifier_task.h"
#include "tasks/imu_task.h"
#include "tasks/gps_task.h"
#include "tasks/watchdog_task.h"
#include "classifier/motion_classifier.h"
#include "types.h"
#include "task.h"

QueueHandle_t xMotionQueue;

void Classifier_Task(void *pvParameters) {
    xClassifierTaskHandle = xTaskGetCurrentTaskHandle();
    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        /* g_imu_window is now stable — IMU_Task is blocked waiting for us */
        GpsFix_t gps;
        float speed_kmh = 0.0f;
        if (xQueuePeek(xGpsQueue, &gps, 0) == pdTRUE) speed_kmh = gps.speed_kmh;

        MotionResult_t result = motion_classify(g_imu_window, speed_kmh);
        xQueueOverwrite(xMotionQueue, &result);
        /* Release IMU_Task */
        xTaskNotifyGive(xIMUTaskHandle);
        heartbeat_set(HB_CLASSIFIER_TASK);
    }
}
