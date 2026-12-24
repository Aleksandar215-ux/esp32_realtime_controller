#include <stdio.h>
#include "dht11.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "app_state.h"
#include <stdbool.h>
#include "gpio_utils.h"
#include "freertos/event_groups.h"
#include "control_task.h"
#include "esp_task_wdt.h"

void LED_Task(void *pvParameters)
{
  esp_err_t err = esp_task_wdt_add(NULL);
  ESP_ERROR_CHECK(err);
  control_queues_t *control_queues = (control_queues_t *)pvParameters;
  while (1)
  {
    EventBits_t dogadjaj = xEventGroupGetBits(control_queues->status_event);
    if (dogadjaj & EVENT_FAULT)
    {

      gpio_set_level(LED_CRVENA, 1);
      gpio_set_level(LED_ZELENA, 0);
    }
    else if (dogadjaj & EVENT_WARNING)
    {
      if(dogadjaj & EVENT_BLINK)
      {
        gpio_set_level(LED_CRVENA,1);
        gpio_set_level(LED_ZELENA,0);
      }
      else 
      {
        gpio_set_level(LED_CRVENA,0);
        gpio_set_level(LED_ZELENA,0);
      }
    }
    else if (dogadjaj & EVENT_RUNNING)
    {
      gpio_set_level(LED_CRVENA, 0);
      gpio_set_level(LED_ZELENA, 1);
     
    }
    else
    {
      gpio_set_level(LED_CRVENA, 0);
      gpio_set_level(LED_ZELENA, 0);
  
    }
    vTaskDelay(pdMS_TO_TICKS(100));
    esp_task_wdt_reset(); 
  }
}