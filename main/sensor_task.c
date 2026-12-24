#include <stdio.h>
#include "dht11.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "app_state.h"
#include "diagnostic_brojac.h"
#include "esp_task_wdt.h"

static volatile bool simulacija_kvar = false;
void simulacija_kvara(bool simulacija)
{
  simulacija_kvar = simulacija;
}

void sensor_task(void *pvParameters)
{

  esp_err_t err = esp_task_wdt_add(NULL);
  ESP_ERROR_CHECK(err);
  QueueHandle_t red = (QueueHandle_t)pvParameters;
  float vlaznost = 0;
  poruka_sistema_t poruka_sistema;
  TickType_t lastWake = xTaskGetTickCount();
  const TickType_t period = pdMS_TO_TICKS(2000);

  while (1)
  {
    if (simulacija_kvar == true)
    {
      while (1)
      {
      }
    }
    esp_err_t vrednost = dht11_read_sensor(&poruka_sistema.temperatura, &vlaznost);
    if (vrednost != ESP_OK)
    {
      poruka_sistema.dogadjaj = DOGADJAJ_GRESKA_SENZORA;
      printf("Citanje senzora nije uspelo\n");
      poruka_sistema.temperatura = 0;
    }

    else
    {
      poruka_sistema.dogadjaj = DOGADJAJ_MERENJE;
      printf("Vrednost temperature i vlaznost vazduha je : %.1f %.1f,dogadjaj_sistema:%s\n", poruka_sistema.temperatura,
             vlaznost, ime_dogadjaja(poruka_sistema.dogadjaj));
    }
    if (xQueueSend(red, &poruka_sistema, pdMS_TO_TICKS(1000)) == pdPASS)
      printf("Slanje queuea je uspelo\n");
    else
    {
      brojac_uvecavanje(DIAG_BROJ_GRESAKA_KOMUNIKACIJE);
      printf("Slanje queuea nije uspelo\n");
    }
    vTaskDelayUntil(&lastWake, period);
    esp_task_wdt_reset();
  }
}