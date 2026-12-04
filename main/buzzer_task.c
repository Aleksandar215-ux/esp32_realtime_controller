#include <stdio.h>
#include "dht11.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "app_state.h"
#include <stdbool.h>
#include "gpio_utils.h"

void Buzzer_Task(void *pvParameters)
{
  QueueHandle_t red = (QueueHandle_t)pvParameters;  
  stanje_sistema primljeno_stanje = STANJE_IDLE;
  int brojac = 0;
  bool bazer = false;
  BaseType_t novo_stanje = 0;
  while (1)
  {
    brojac++;
    if (brojac >= 5)
    {
      printf("Preostalo stack memorije bazera: %u bajtova\n", (unsigned)uxTaskGetStackHighWaterMark(NULL));
      brojac = 0;
    }
    novo_stanje = xQueueReceive(red, &primljeno_stanje, pdMS_TO_TICKS(500));
    if (novo_stanje == pdPASS)
    {
      printf("Queue state buzzer je primljen\n. Stanje sistema je %d\n", primljeno_stanje);
    }
    else
    {
      printf("queue state buzzer nije primljen\n");
    }
    if (novo_stanje == pdPASS)
    { 
      if (primljeno_stanje == STANJE_IDLE)
      {
        gpio_set_level(BUZZER_PIN, 0);
        bazer = false;
      }
      else if (primljeno_stanje == STANJE_RUNNING)
      {
        gpio_set_level(BUZZER_PIN, 0);
        bazer = false;
      }
      else if (primljeno_stanje == STANJE_WARNING) //priprema za treperenje, ako nema poruke narednih 500ms upada u else if(novo_stanje==pdFalse)
      {
        gpio_set_level(BUZZER_PIN,0);
        bazer = false;
      }
      else if (primljeno_stanje == STANJE_FAULT)
      {
          gpio_set_level(BUZZER_PIN, 1);
          bazer = true;
      }
    }
    else if (novo_stanje == pdFALSE)
    {
      if(primljeno_stanje == STANJE_WARNING) //treperenje bazera
      {
        if (bazer == true)
        {
          gpio_set_level(BUZZER_PIN, 0);
          bazer = false;
        }
        else if (bazer == false)
        {
          gpio_set_level(BUZZER_PIN, 1);
          bazer = true;
        }
      }
    }
    // gpio_set_level(BUZZER_PIN,1);
    // vTaskDelay(pdMS_TO_TICKS(1000));
    // gpio_set_level(BUZZER_PIN, 0);
    // vTaskDelay(pdMS_TO_TICKS(3000));
  }
}
