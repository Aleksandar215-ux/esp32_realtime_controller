#include <stdio.h>
#include "dht11.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "freertos/queue.h"
#include "app_state.h"
#include <stdbool.h>
#include "gpio_utils.h"
#include "control_task.h"
#include "esp_task_wdt.h"

void Buzzer_Task(void *pvParameters)
{
  esp_err_t err = esp_task_wdt_add(NULL);
  ESP_ERROR_CHECK(err);
  control_queues_t *control = (control_queues_t *)pvParameters;

  while (1)
  {
    EventBits_t dogadjaj = xEventGroupGetBits(control->status_event);
    if (dogadjaj & EVENT_FAULT)
    {
      gpio_set_level(BUZZER_PIN, 1);     
    }

     else if (dogadjaj & EVENT_WARNING)
    {
      if(dogadjaj & EVENT_BLINK)
      gpio_set_level(BUZZER_PIN,1);
      else
      gpio_set_level(BUZZER_PIN,0);
        
    }
    else if (dogadjaj & EVENT_RUNNING)
    {
      gpio_set_level(BUZZER_PIN, 0);
      
    }
   
    else
    {
      gpio_set_level(BUZZER_PIN, 0);
  
    }
    vTaskDelay(pdMS_TO_TICKS(100));
    esp_task_wdt_reset();
  }
}
