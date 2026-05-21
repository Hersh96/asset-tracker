/*
 * Reference main.c — shows exactly what to add in STM32CubeIDE USER CODE sections.
 * CubeMX regenerates main.c; add each block in the matching USER CODE BEGIN/END pair.
 */

/* USER CODE BEGIN Includes */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "tasks/gps_task.h"
#include "tasks/imu_task.h"
#include "tasks/classifier_task.h"
#include "tasks/state_machine_task.h"
#include "tasks/watchdog_task.h"
/* USER CODE END Includes */

/* USER CODE BEGIN RTOS_QUEUES */
/* Add before osKernelStart(): */
/* xGpsQueue    = xQueueCreate(1, sizeof(GpsFix_t));     */
/* xMotionQueue = xQueueCreate(1, sizeof(MotionResult_t));*/
/* USER CODE END RTOS_QUEUES */

/* USER CODE BEGIN RTOS_TASKS */
/* Add before osKernelStart(): */
/* xTaskCreate(GPS_Task,          "GPS", 256, NULL, 2, NULL);                    */
/* xTaskCreate(IMU_Task,          "IMU", 128, NULL, 3, &xIMUTaskHandle);         */
/* xTaskCreate(Classifier_Task,   "CLF", 512, NULL, 2, &xClassifierTaskHandle);  */
/* xTaskCreate(StateMachine_Task, "SM",  256, NULL, 2, NULL);                    */
/* xTaskCreate(Watchdog_Task,     "WDG",  64, NULL, 3, NULL);                    */
/* USER CODE END RTOS_TASKS */

/* USER CODE BEGIN 4 */
/* UART idle-line callback for GPS DMA: */
/*
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size) {
    if (huart->Instance == USART1) {
        GPS_DMA_Callback(Size);
        HAL_UARTEx_ReceiveToIdle_DMA(&huart1, s_gps.dma_buf, NEO6M_DMA_BUF_SIZE);
    }
}
*/
/* USER CODE END 4 */
