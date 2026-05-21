#include "tasks/watchdog_task.h"
#include "stm32f4xx_hal.h"

volatile uint32_t g_heartbeat_flags = 0;

extern IWDG_HandleTypeDef hiwdg;

void Watchdog_Task(void *pvParameters) {
    for (;;) {
        if ((g_heartbeat_flags & HB_ALL_TASKS) == HB_ALL_TASKS) {
            HAL_IWDG_Refresh(&hiwdg);
        }
        /* Clear flags each check period */
        __atomic_store_n(&g_heartbeat_flags, 0, __ATOMIC_RELAXED);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
