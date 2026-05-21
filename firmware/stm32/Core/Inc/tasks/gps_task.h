#pragma once
#include "FreeRTOS.h"
#include "queue.h"

extern QueueHandle_t xGpsQueue;
void GPS_Task(void *pvParameters);
