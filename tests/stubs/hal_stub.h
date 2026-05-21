/* Minimal HAL type stubs so firmware modules compile on x86 */
#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef uint32_t HAL_StatusTypeDef;
#define HAL_OK      0U
#define HAL_ERROR   1U
#define HAL_BUSY    2U
#define HAL_TIMEOUT 3U

typedef struct { uint32_t Instance; } UART_HandleTypeDef;
typedef struct { uint32_t Instance; } I2C_HandleTypeDef;
