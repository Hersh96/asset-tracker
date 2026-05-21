#pragma once
#include "types.h"
#include "stm32f4xx_hal.h"

#define NEO6M_DMA_BUF_SIZE 256

typedef struct {
    UART_HandleTypeDef *huart;
    uint8_t             dma_buf[NEO6M_DMA_BUF_SIZE];
    char                line_buf[128];
    uint8_t             line_pos;
    GpsFix_t            latest;
    bool                fix_ready;
} Neo6mHandle_t;

void neo6m_init(Neo6mHandle_t *dev, UART_HandleTypeDef *huart);
/* Call from HAL_UARTEx_RxEventCallback (idle line) to process new bytes */
void neo6m_process_dma(Neo6mHandle_t *dev, uint16_t dma_pos);
/* Returns true and fills out if a new valid fix is available */
bool neo6m_get_fix(Neo6mHandle_t *dev, GpsFix_t *out);
