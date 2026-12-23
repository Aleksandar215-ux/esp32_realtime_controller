#ifndef CONTROL_TASK_H
#define CONTROL_TASK_H
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "app_state.h"
#include "freertos/timers.h" 

typedef struct
{
    QueueHandle_t sensor_que;
    QueueHandle_t status_que;
    QueueHandle_t state_que;
    QueueHandle_t state_buzzer_que;
    QueueHandle_t state_button;
    EventGroupHandle_t status_event;
    TimerHandle_t timer_handle;

} control_queues_t;
void led_timer_callback(TimerHandle_t xTimer);
void control_Task(void *pvParameters);
void provera_i_slanje_prethodnog_stanja(control_queues_t *control_queues_t, stanje_sistema staro_stanje, stanje_sistema trenutno);
#endif