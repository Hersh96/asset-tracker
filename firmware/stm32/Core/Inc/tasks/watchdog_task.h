#pragma once
#include "FreeRTOS.h"
#include "task.h"
#include "types.h"

extern volatile uint32_t g_heartbeat_flags;
void Watchdog_Task(void *pvParameters);

/* Each task calls this every loop iteration with its HB_* bit */
static inline void heartbeat_set(uint32_t bit) {
    __atomic_fetch_or(&g_heartbeat_flags, bit, __ATOMIC_RELAXED);
}
