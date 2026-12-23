#include <stdio.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include "gpio_utils.h"
#include "dht11.h"
#include "app_state.h"
#include <string.h>
#include "sensor_task.h"
#include "led_task.h"
#include "buzzer_task.h"
#include "control_task.h"
#include "cli_task.h"
#include "diagnostic_task.h"
#include "diagnostic_brojac.h"
#include "freertos/event_groups.h"
#include "button_task.h"


QueueHandle_t state_que;
QueueHandle_t sensor_que;
QueueHandle_t state_buzzer_que;
QueueHandle_t status_que;
QueueHandle_t state_button;



void app_main(void)
{
  esp_err_t bazer = init_gpio(BUZZER_PIN);
  esp_err_t zelena = init_gpio(LED_ZELENA);
  esp_err_t crvena = init_gpio(LED_CRVENA);
  TaskHandle_t sensor_handle = NULL;
  TaskHandle_t led_dioda_handle = NULL;
  TaskHandle_t buzzer_handle = NULL;
  TaskHandle_t control_handle = NULL;
  TaskHandle_t cli_handle = NULL;
  TaskHandle_t diagnostic_handle = NULL;
  TaskHandle_t button_handle = NULL;
  TimerHandle_t timer_handle = NULL;
  if (zelena != ESP_OK || crvena != ESP_OK || bazer != ESP_OK)
  {
    printf("Inicijalizacija neuspesna \n");
    return;
  }
  else
    printf("Inicijalizacija uspesna \n");

  EventGroupHandle_t status_event = xEventGroupCreate();
  if(status_event==NULL)
  {
    printf("Kreiranje eventa nije uspeolo\n");
    return;
  }
  else
  {
    printf("Kreiranje eventa je uspelo\n");
  }
  status_que = xQueueCreate(1,sizeof(status_sistema_t));
  if(status_que ==NULL)
  {
    printf("Kreiranje statusa queua nije uspelo\n");
    return;
  }
  else
  {
    printf("Kreiranje status queua je uspelo\n");
  }
  state_buzzer_que = xQueueCreate(1, sizeof(stanje_sistema));
  if (state_buzzer_que == NULL)
  {
    printf("Kreiranje buzzer state que-a nije uspelo\n");
    return;
  }
  state_que = xQueueCreate(1, sizeof(stanje_sistema));
  if (state_que == NULL)
  {
    printf("Kreiranje state que-a nije uspelo\n");
    return;
  }
  sensor_que = xQueueCreate(5, sizeof(poruka_sistema_t));
  if (sensor_que == NULL)
  {
    printf("Kreiranje sensor queua-a nije uspelo\n");
    return;
  }
  if(diagnostic_init() == true)
  {
    printf("Semafor je pravilno kreiran\n");
  }
  else
  {
    printf("Semafor nije uspesno kreiran\n");
    return;
  }
   timer_handle = xTimerCreate("tajmer", pdMS_TO_TICKS(500),pdTRUE,(void*) status_event, led_timer_callback);
  if(timer_handle ==NULL)
  {
    printf("tajmer nije uspesno kreiran\n");
    return;
  }
  else
  {
    printf("Tajmer je uspesno kreiran\n");
  }
  static control_queues_t control_queues;   // static zato sto kad je funkcija app_main zavrsi lokalna promenljiva nema zagarntovan zivotni vek, a treba da radi u drugim taskovima
  control_queues.sensor_que = sensor_que;
  control_queues.status_que = status_que;
  control_queues.state_que = state_que;
  control_queues.state_buzzer_que = state_buzzer_que;
  control_queues.status_event = status_event;
  control_queues.timer_handle = timer_handle;
  
 
  BaseType_t status_button_ = xTaskCreate(button_task, "button_task",2048, &control_queues,7,&button_handle);
  if(status_button_ ==pdPASS)
  {
    printf("Task button je kreiran\n");
  }
  else
  {
    printf("Task button nije kreiran\n");
  }
  BaseType_t status_buzzer = xTaskCreate(Buzzer_Task, "buzzer_task", 2048, &control_queues, 6, &buzzer_handle);  //bice &control_queues
  if (status_buzzer == pdPASS)
  {
    printf("Task bazzer je kreiran\n");
  }
  else
  {
    printf("taks bazer nije kreiran\n");
    return;
  }
  BaseType_t stauts_cli = xTaskCreate(cli_task, "CLI_task", 2048, &control_queues, 2, &cli_handle);
  if (stauts_cli == pdPASS)
  {
    printf("Task cli je kreiran\n");
  }
  else
  {
    printf("Task cli nije kreiran\n");
    return;
  }
  BaseType_t status_led = xTaskCreate(LED_Task, "led_dioda_task", 2048, &control_queues, 4, &led_dioda_handle);
  if (status_led == pdPASS)
  {
    printf("Task led_dioda kreiran\n");
  }
  else
  {
    printf("Task led_dioda nije kreiran\n");
    return;
  }
  BaseType_t status_senzor = xTaskCreate(sensor_task, "sensor_task", 2048, sensor_que, 5, &sensor_handle);
  if (status_senzor == pdPASS)
  {
    printf("Task sensor je kreiran\n");
  }
  else
  {
    printf("task sensor nije kreiran\n");
    return;
  }
  BaseType_t status_control = xTaskCreate(control_Task, "control_task", 2048, &control_queues, 3, &control_handle);
  {
    if (status_control == pdPASS)
    {
      printf("Control task je kreiran\n");
    }
    else
    {
      printf("control task nije kreiran\n");
      return;
    }
  }
  button_init(button_handle);
  static diagnostic_handles_t diagnostic_handles;
  diagnostic_handles.sensor_handle = sensor_handle;
  diagnostic_handles.buzzer_handle = buzzer_handle;
  diagnostic_handles.cli_handle = cli_handle;
  diagnostic_handles.led_dioda_handle = led_dioda_handle;
  diagnostic_handles.control_handle = control_handle;
  diagnostic_handles.button_handle = button_handle;
  BaseType_t diagnostic_control = xTaskCreate(diagnostic_task,"diagnostic control task",2048, &diagnostic_handles,1,&diagnostic_handle);
  {
    if(diagnostic_control==pdPASS)
    {
      printf("Diagnostic task je kreiran\n");
    }
    else
    {
      printf("Diagnostic task nije kreiran\n");
    }
  }
  


  while (1)
  {
    // gpio_set_level(BUZZER_PIN,1);
    // vTaskDelay(pdMS_TO_TICKS(200));
    // gpio_set_level(BUZZER_PIN,0);
    // gpio_set_level(LED_ZELENA,1);
    // gpio_set_level(LED_CRVENA,0);
    // vTaskDelay(pdMS_TO_TICKS(500));
    // gpio_set_level(LED_ZELENA,0);
    // gpio_set_level(LED_CRVENA,1);
    // vTaskDelay(pdMS_TO_TICKS(500));
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
