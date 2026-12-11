#ifndef BUTTON_TASK_H
#define BUTTON_TASK_H
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"


void button_task(void *pvParameters);
esp_err_t button_init(TaskHandle_t button_handle);
#endif