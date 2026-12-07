#ifndef CLI_TASK_H
#define CLI_TASK_H
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"


void cli_task(void *pvParameters);
#endif