#include "tasks/imu_task.h"
#include "drivers/mpu6050.h"
#include "tasks/watchdog_task.h"
#include "types.h"
#include "main.h"
#include <math.h>

TaskHandle_t xClassifierTaskHandle;
TaskHandle_t xIMUTaskHandle;
float        g_imu_window[128];

extern I2C_HandleTypeDef hi2c1;
static Mpu6050Handle_t s_imu;

void IMU_Task(void *pvParameters) {
    xIMUTaskHandle = xTaskGetCurrentTaskHandle();
    mpu6050_init(&s_imu, &hi2c1);
    uint8_t idx = 0;
    const TickType_t period = pdMS_TO_TICKS(10); /* 100Hz */
    TickType_t wake = xTaskGetTickCount();
    for (;;) {
        float ax, ay, az;
        if (mpu6050_read_accel(&s_imu, &ax, &ay, &az) == HAL_OK) {
            g_imu_window[idx++] = sqrtf(ax*ax + ay*ay + az*az);
            if (idx >= 128) {
                idx = 0;
                /* Notify classifier — do not overwrite until classifier ACKs */
                xTaskNotifyGive(xClassifierTaskHandle);
                /* Block until classifier is done with the buffer */
                ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(500));
            }
        }
        heartbeat_set(HB_IMU_TASK);
        vTaskDelayUntil(&wake, period);
    }
}
