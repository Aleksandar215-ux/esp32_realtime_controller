#include <stdio.h>
#include "dht11.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "app_state.h"
#include <stdbool.h>
#include "gpio_utils.h"

void LED_Task(void *pvParameters)
{
  QueueHandle_t red = (QueueHandle_t)pvParameters;
  stanje_sistema primljeno_stanje = STANJE_IDLE;
  int brojac = 0;
  bool crvena = false;
  while (1)
  {

    brojac++;
    if (brojac >= 5)
    {
      printf("Preostalo stacka led_taska je : %u u bajtovima\n", (unsigned)uxTaskGetStackHighWaterMark(NULL));
      brojac = 0;
    }
    if (xQueueReceive(red, &primljeno_stanje, pdMS_TO_TICKS(1000)) == pdPASS)
    {
      printf("Queue-e state_machine je primljen.\n Stanje sistema je:%d\n", primljeno_stanje);
    }
    else
    {
      printf("Queue- state machine nije primljen \n");
    }

    if (primljeno_stanje == STANJE_IDLE)
    {
      gpio_set_level(LED_CRVENA, 0);
      gpio_set_level(LED_ZELENA, 0);
      crvena = false;
    }
    else if (primljeno_stanje == STANJE_RUNNING)
    {
      gpio_set_level(LED_CRVENA, 0);
      gpio_set_level(LED_ZELENA, 1);
      crvena = false;
    }
    else if (primljeno_stanje == STANJE_FAULT)
    {

      gpio_set_level(LED_CRVENA, 1);
      gpio_set_level(LED_ZELENA, 0);
      crvena = false;
    }
    else if (primljeno_stanje == STANJE_WARNING)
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
    // gpio_set_level(LED_CRVENA,1);
    // gpio_set_level(LED_ZELENA,0);
    // vTaskDelay(pdMS_TO_TICKS(2000));
    // gpio_set_level(LED_CRVENA,0);
    // gpio_set_level(LED_ZELENA,1);
    // vTaskDelay(pdMS_TO_TICKS(2000));
  }
}