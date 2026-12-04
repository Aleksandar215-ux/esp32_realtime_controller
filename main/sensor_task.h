#ifndef SENSOR_TASK_H
#define SENSOR_TASK_H
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

void sensor_task(void *pvParameters);

#endif