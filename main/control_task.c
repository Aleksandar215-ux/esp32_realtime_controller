#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "app_state.h"
#include <stdbool.h>
#include "gpio_utils.h"
#include "control_task.h"
#include "diagnostic_brojac.h"
#include "freertos/event_groups.h"
#include "esp_task_wdt.h"

void led_timer_callback(TimerHandle_t xTimer)
{
  EventGroupHandle_t status_event = (EventGroupHandle_t)pvTimerGetTimerID(xTimer);  //preuzima status_event

  if ((xEventGroupGetBits(status_event) & EVENT_BLINK) != 0)          //ako je event_blink 1 gasi ga, dobija se naizmenicno treperenje bez flega
    xEventGroupClearBits(status_event, EVENT_BLINK);
  else 
    xEventGroupSetBits(status_event, EVENT_BLINK);
}
void control_Task(void *pvParameters)
{
  esp_err_t err =  esp_task_wdt_add(NULL);
  ESP_ERROR_CHECK(err);
  control_queues_t *control_queues = (control_queues_t *)pvParameters;
  poruka_sistema_t primljeno_stanje_sistema_temp;
  fsm_t fsm_stanje = {STANJE_IDLE, 0};
  stanje_sistema staro_stanje = fsm_stanje.stanje;
  status_sistema_t status;
  bool ima_merenje = false;
  printf("Stanje sistema je:%s, Brojac je:%d\n", ime_stanja(fsm_stanje.stanje), fsm_stanje.brojac_gresaka);
  float poslednja_ispravna_temp = 0;
  while (1)
  {

    if (xQueueReceive(control_queues->sensor_que, &primljeno_stanje_sistema_temp, pdMS_TO_TICKS(1000)) == pdPASS)
    {

      printf("Prijem te je uspeo\n Primljena temp je %.1f\n", primljeno_stanje_sistema_temp.temperatura);
      staro_stanje = fsm_stanje.stanje;
      machine_stepSteps(&fsm_stanje, primljeno_stanje_sistema_temp.dogadjaj, primljeno_stanje_sistema_temp.temperatura);
      status.stanje = fsm_stanje.stanje;
      status.brojac_gresaka = fsm_stanje.brojac_gresaka;
      status.dogadjaj = primljeno_stanje_sistema_temp.dogadjaj;
      if (primljeno_stanje_sistema_temp.dogadjaj == DOGADJAJ_MERENJE)
      {

        poslednja_ispravna_temp = primljeno_stanje_sistema_temp.temperatura;
        ima_merenje = true;
        brojac_uvecavanje(DIAG_BROJ_MERENJA);
      }
      else if (primljeno_stanje_sistema_temp.dogadjaj == DOGADJAJ_GRESKA_SENZORA)
      {
        brojac_uvecavanje(DIAG_BROJ_GRESAKA_SENZORA);
      }

      status.temperatura = poslednja_ispravna_temp;
      status.ima_merenje = ima_merenje;

      if (xQueueOverwrite(control_queues->status_que, &status) == pdPASS)
      {

        printf("slanje status queua uspesno\n");
      }
      else
      {
        printf("slanje status queuea nije uspesno\n");
      }
      provera_i_slanje_prethodnog_stanja(control_queues, staro_stanje, fsm_stanje.stanje);
      printf("STANJE:%s, DOGADJAJ:%s, brojac:%d\n", ime_stanja(fsm_stanje.stanje), ime_dogadjaja(primljeno_stanje_sistema_temp.dogadjaj), fsm_stanje.brojac_gresaka);
    }
    else
    {

      printf("Prijem temp i vlaznosti nije uspeo iz queuea\n");
      
    }
    esp_task_wdt_reset();
  }
}
void provera_i_slanje_prethodnog_stanja(control_queues_t *control_queues, stanje_sistema staro_stanje, stanje_sistema trenutno)
{
  if (staro_stanje != trenutno)
  {
    brojac_uvecavanje(DIAG_BROJ_PRELAZA_STANJA);
    printf("Doslo je do promene stanja iz %s -> %s\n", ime_stanja(staro_stanje), ime_stanja(trenutno));
    if (trenutno == STANJE_WARNING)
      brojac_uvecavanje(DIAG_BROJ_WARNING);
    else if (trenutno == STANJE_FAULT)
      brojac_uvecavanje(DIAG_BROJ_FAULT);

    switch (trenutno)
    {
    case STANJE_IDLE:
      if (xTimerStop(control_queues->timer_handle, pdMS_TO_TICKS(0)) == pdPASS)
      {
        printf("Uspesno zaustavljen tajmer \n");
      }
      else
        printf("Nije uspesno zaustavljen tajmer\n");
      xEventGroupClearBits(control_queues->status_event, EVENT_RUNNING | EVENT_WARNING | EVENT_FAULT | EVENT_BLINK);

      break;
    case STANJE_RUNNING:
      if (xTimerStop(control_queues->timer_handle, pdMS_TO_TICKS(0)) == pdPASS)
        printf("Uspesno zaustavljen tajmer \n");
      else
        printf("Nije uspesno zaustavljen tajmer\n");
      xEventGroupSetBits(control_queues->status_event, EVENT_RUNNING);
      xEventGroupClearBits(control_queues->status_event, EVENT_WARNING | EVENT_FAULT | EVENT_BLINK);

      break;
    case STANJE_WARNING:
      xEventGroupSetBits(control_queues->status_event, EVENT_WARNING);
      xEventGroupClearBits(control_queues->status_event, EVENT_RUNNING | EVENT_FAULT | EVENT_BLINK);
      if (xTimerStart(control_queues->timer_handle, pdMS_TO_TICKS(0)) == pdPASS)
        printf("Uspesno pokrenut tajmer \n");
      else
        printf("Nije uspesno pokrenut tajmer\n");
      break;
    case STANJE_FAULT:
      if (xTimerStop(control_queues->timer_handle, pdMS_TO_TICKS(0)) == pdPASS)
        printf("Uspesno zaustavljen tajmer \n");
      else
        printf("Nije uspesno zaustavljen tajmer\n");
      xEventGroupSetBits(control_queues->status_event, EVENT_FAULT);
      xEventGroupClearBits(control_queues->status_event, EVENT_WARNING | EVENT_RUNNING | EVENT_BLINK);

      break;
    default:
      break;
    }
  }
}
