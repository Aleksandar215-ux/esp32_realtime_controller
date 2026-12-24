#include <stdio.h>
#include "dht11.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "app_state.h"
#include <stdbool.h>
#include "gpio_utils.h"
#include "control_task.h"
#include <string.h>
#include "cli_task.h"
#include "diagnostic_brojac.h"
#include "sensor_task.h"

void cli_task(void *pvParameters)
{
  control_queues_t *control_queues = (control_queues_t *)pvParameters;
  poruka_sistema_t poruka_sistema;
  status_sistema_t status_sistema;
  int procitan_karakter;
  char array[20];
  int i = 0;
  while (1)
  {
    procitan_karakter = getchar();
    if (procitan_karakter == EOF)
    {
      vTaskDelay(pdMS_TO_TICKS(10));
      continue;
    }
    if (procitan_karakter == '\n' || procitan_karakter == '\r')
    {
      array[i] = '\0';
      if (strcmp(array, "START") == 0)
      {
        poruka_sistema.temperatura = 0;
        poruka_sistema.dogadjaj = DOGADJAJ_START;
        if (xQueueSend(control_queues->sensor_que, &poruka_sistema, pdMS_TO_TICKS(1000)) == pdPASS)
        {
          printf("Slanje queua sistema dogadjaja je uspelo\n");
        }
        else
        {
          printf("Slanje queuea sistema dogadjaja nije uspelo");
          brojac_uvecavanje(DIAG_BROJ_GRESAKA_KOMUNIKACIJE);
        }
      }
      else if (strcmp(array, "RESET") == 0)
      {
        poruka_sistema.temperatura = 0;
        poruka_sistema.dogadjaj = DOGADJAJ_RESET;
        if (xQueueSend(control_queues->sensor_que, &poruka_sistema, pdMS_TO_TICKS(1000)) == pdPASS)
        {
          printf("Slanje queua sistema dogadjaja je uspelo\n");
        }
        else
        {
          brojac_uvecavanje(DIAG_BROJ_GRESAKA_KOMUNIKACIJE);
          printf("Slanje queuea sistema dogadjaja nije uspelo\n");
        }
      }
      else if (strcmp(array, "STATUS") == 0)
      {
        if (xQueuePeek(control_queues->status_que, &status_sistema, 0) == pdPASS) // nema potrebe da ceka jer samo gleda podatak, ne menja ga
        {

          if (status_sistema.ima_merenje)
          {
            printf("Status sistema je:Stanje:%s, Dogadjaj:%s, Temperatura: %.1f, Brojac: %d \n",
                   ime_stanja(status_sistema.stanje), ime_dogadjaja(status_sistema.dogadjaj), status_sistema.temperatura, status_sistema.brojac_gresaka);
          }
          else
          {
            printf("Nema trenutnih merenja\n");
          }
        }
        else
        {
          printf("Status sistema: Jos nema dostupnih podataka\n");
        }
      }
      else if(strcmp(array, "KVAR") ==0)
      {
        simulacija_kvara(true);
        printf("Komanda za simulaciju kvara je ubacena\n");
      }
      else
      {
        printf("Komanda za pokretanje nije prepoznata\n");
      }
      i = 0;
    }
    else if (i < 19)
    {
      array[i] = procitan_karakter;
      i++;
    }
  }
}
