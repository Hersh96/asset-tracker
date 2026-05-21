#pragma once
#include "FreeRTOS.h"
#include "queue.h"

extern QueueHandle_t xMotionQueue;
void Classifier_Task(void *pvParameters);
