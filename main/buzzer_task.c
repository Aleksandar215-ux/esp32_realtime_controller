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

void Buzzer_Task(void *pvParameters)
{
  control_queues_t *control = (control_queues_t *)pvParameters;
  bool bazer = false;
  TickType_t poslednja_promena = 0;
  bool prethodno_stanje_warning = false;
  while (1)
  {
    TickType_t trenutno = xTaskGetTickCount();
    EventBits_t dogadjaj = xEventGroupGetBits(control->status_event);
    if (dogadjaj & EVENT_FAULT)
    {
      gpio_set_level(BUZZER_PIN, 1);
      bazer = true;
      prethodno_stanje_warning = false;
    }
    else if (dogadjaj & EVENT_RUNNING)
    {
      gpio_set_level(BUZZER_PIN, 0);
      bazer = false;
      prethodno_stanje_warning = false;
    }
    else if (dogadjaj & EVENT_WARNING)
    {
      if (prethodno_stanje_warning == false)
      {
        poslednja_promena = trenutno;
        prethodno_stanje_warning = true;
      }
      else if (trenutno - poslednja_promena >= pdMS_TO_TICKS(500))
      {
        if (bazer == false)
        {
          gpio_set_level(BUZZER_PIN, 1);
          bazer = true;
        }
        else if (bazer == true)
        {
          gpio_set_level(BUZZER_PIN, 0);
          bazer = false;
        }
        poslednja_promena = trenutno;
      }
    }

    else
    {
      gpio_set_level(BUZZER_PIN, 0);
      bazer = false;
      prethodno_stanje_warning = false;
    }
    vTaskDelay(pdMS_TO_TICKS(100));
    // gpio_set_level(BUZZER_PIN,1);
    // vTaskDelay(pdMS_TO_TICKS(1000));
    // gpio_set_level(BUZZER_PIN, 0);
    // vTaskDelay(pdMS_TO_TICKS(3000));
  }
}
