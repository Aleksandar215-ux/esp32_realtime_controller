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

void LED_Task(void *pvParameters)
{
  control_queues_t *control_queues = (control_queues_t *)pvParameters;
  bool crvena = false;
  while (1)
  {
     EventBits_t dogadjaj = xEventGroupGetBits(control_queues->status_event);
    if (dogadjaj & EVENT_FAULT)
    {

      gpio_set_level(LED_CRVENA, 1);
      gpio_set_level(LED_ZELENA, 0);
      crvena = false;
      vTaskDelay(pdMS_TO_TICKS(100));
    }
    else if (dogadjaj & EVENT_WARNING)
    {
      gpio_set_level(LED_ZELENA, 0);
      if (crvena == true)
      {
        gpio_set_level(LED_CRVENA, 1);
        crvena = false;
      }
      else if (crvena == false)
      {
        gpio_set_level(LED_CRVENA, 0);
        crvena = true;
      }
      vTaskDelay(pdMS_TO_TICKS(1000));
    }
    else if (dogadjaj & EVENT_RUNNING)
    {
      gpio_set_level(LED_CRVENA, 0);
      gpio_set_level(LED_ZELENA, 1);
      crvena = false;
      vTaskDelay(pdMS_TO_TICKS(100));
    }
    else
    {
      gpio_set_level(LED_CRVENA, 0);
      gpio_set_level(LED_ZELENA, 0);
      crvena = false;
      vTaskDelay(pdMS_TO_TICKS(100));
    }
    // gpio_set_level(LED_CRVENA,1);
    // gpio_set_level(LED_ZELENA,0);
    // vTaskDelay(pdMS_TO_TICKS(2000));
    // gpio_set_level(LED_CRVENA,0);
    // gpio_set_level(LED_ZELENA,1);
    // vTaskDelay(pdMS_TO_TICKS(2000));
  }
}