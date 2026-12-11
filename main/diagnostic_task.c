#include <stdio.h>
#include "dht11.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "app_state.h"
#include <stdbool.h>
#include "gpio_utils.h"
#include "diagnostic_task.h"
#include "esp_heap_caps.h"
#include "diagnostic_brojac.h"

void ispis_stack(TaskHandle_t task)
{
    printf("Preostala memorija stack %s je :%u\n", pcTaskGetName(task), uxTaskGetStackHighWaterMark(task));
}
void diagnostic_task(void *pvParameters)
{  
    TickType_t last_wake = xTaskGetTickCount();
    TickType_t period = pdMS_TO_TICKS(10000);
    diagnostic_handles_t *diagnostic = (diagnostic_handles_t *)pvParameters;
    while (1)
    {  
        status_brojaca();
        printf("DIJAGNOSTIKA SISTEMA:\n");
        ispis_stack(diagnostic->buzzer_handle);
        ispis_stack(diagnostic->sensor_handle);
        ispis_stack(diagnostic->led_dioda_handle);
        ispis_stack(diagnostic->control_handle);
        ispis_stack(diagnostic->cli_handle);
        ispis_stack(diagnostic->button_handle);
        printf("Trenutno slobodan heap:%u\n", (unsigned)esp_get_free_heap_size());
        printf("Najmanji slobodan heap:%u\n",(unsigned)esp_get_minimum_free_heap_size());
        vTaskDelayUntil(&last_wake,period);
    }
}

void status_brojaca(void)
{   diagnostics_t statistika;
    if(diagnostic_snimak(&statistika)==true)
    {
      printf("STANJE BROJACA:\n");
      printf("Stanje broj_merenja: %lu\n",statistika.broj_merenja);
      printf("Stanje broj_fault: %lu\n",statistika.broj_fault);
      printf("Stanje broj_gresaka_komunikacije: %lu\n",statistika.broj_gresaka_komunikacije);
      printf("Stanje broj_gresaka_senzora: %lu\n",statistika.broj_gresaka_senzora);
      printf("Stanje broj_prelaza_stanja: %lu\n",statistika.broj_prelaza_stanja);
      printf("Stanje broj_warning: %lu\n",statistika.broj_warning);
    }
    else
    {
        printf("Preuzimanje statistike nije uspelo\n");
    }
}
