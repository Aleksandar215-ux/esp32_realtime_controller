#ifndef DIAGNOSTIC_TASK_H
#define DIAGNOSTIC_TASK_H
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "app_state.h"
#include "esp_heap_caps.h"

typedef struct
{
    TaskHandle_t sensor_handle;
    TaskHandle_t led_dioda_handle;
    TaskHandle_t buzzer_handle;
    TaskHandle_t control_handle;
    TaskHandle_t cli_handle;
    TaskHandle_t button_handle;
} diagnostic_handles_t;

void diagnostic_task(void *pvParameters);
void status_brojaca(void);
void ispis_stack(TaskHandle_t task);
#endif