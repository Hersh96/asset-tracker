#include "tasks/gps_task.h"
#include "drivers/neo6m.h"
#include "tasks/watchdog_task.h"
#include "types.h"
#include "main.h"          /* huart1 extern */
#include "task.h"

QueueHandle_t xGpsQueue;

extern UART_HandleTypeDef huart1;
static Neo6mHandle_t s_gps;

/* Called from HAL_UARTEx_RxEventCallback (idle line) in main.c */
void GPS_DMA_Callback(uint16_t size) {
    neo6m_process_dma(&s_gps, size);
}

void GPS_Task(void *pvParameters) {
    neo6m_init(&s_gps, &huart1);
    GpsFix_t fix;
    for (;;) {
        if (neo6m_get_fix(&s_gps, &fix)) {
            xQueueOverwrite(xGpsQueue, &fix);
        }
        heartbeat_set(HB_GPS_TASK);
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
