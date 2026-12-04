#include <stdio.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include "gpio_utils.h"
#include "dht11.h"
#include "app_state.h"
#include <string.h>
#include "sensor_task.h"
#include "led_task.h"
#include "buzzer_task.h"
#include "control_task.h"

QueueHandle_t state_que;
QueueHandle_t sensor_que;
QueueHandle_t state_buzzer_que;
QueueHandle_t status_que;


void cli_task(void *pvParameters)
{
  poruka_sistema_t poruka_sistema;
  status_sistema_t status_sistema;
  float poslednja_ispravna_temperatura = 0;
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
        if (xQueueSend(sensor_que, &poruka_sistema, pdMS_TO_TICKS(1000)) == pdPASS)
        {
          printf("Slanje queua sistema dogadjaja je uspelo\n");
        }
        else
        {
          printf("Slanje queuea sistema dogadjaja nije uspelo");
        }
      }
      else if (strcmp(array, "RESET") == 0)
      {
        poruka_sistema.temperatura = 0;
        poruka_sistema.dogadjaj = DOGADJAJ_RESET;
        if (xQueueSend(sensor_que, &poruka_sistema, pdMS_TO_TICKS(1000)) == pdPASS)
        {
          printf("Slanje queua sistema dogadjaja je uspelo\n");
        }
        else
        {
          printf("Slanje queuea sistema dogadjaja nije uspelo\n");
        }
      }
      else if(strcmp(array,"STATUS")==0)
      {
        if(xQueuePeek(status_que,&status_sistema,0)==pdPASS) //nema potrebe da ceka jer samo gleda podatak, ne menja ga
        {
          if(status_sistema.dogadjaj==DOGADJAJ_GRESKA_SENZORA)
          {
            status_sistema.temperatura = poslednja_ispravna_temperatura;
          }
        poslednja_ispravna_temperatura = status_sistema.temperatura;
        printf("Status sistema je:Stanje:%s, Dogadjaj:%s, Temperatura: %.1f, Brojac: %d \n", 
        ime_stanja(status_sistema.stanje),ime_dogadjaja(status_sistema.dogadjaj),status_sistema.temperatura,status_sistema.brojac_gresaka);
        
        }
        else
        {
          printf("Status sistema: Jos nema dostupnih podataka\n");
        }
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


void app_main(void)
{
  esp_err_t bazer = init_gpio(BUZZER_PIN);
  esp_err_t zelena = init_gpio(LED_ZELENA);
  esp_err_t crvena = init_gpio(LED_CRVENA);
  TaskHandle_t sensor_handle = NULL;
  TaskHandle_t led_dioda_handle = NULL;
  TaskHandle_t buzzer_handle = NULL;
  TaskHandle_t control_handle = NULL;
  TaskHandle_t cli_handle = NULL;
  TaskHandle_t status_handle = NULL;
  if (zelena != ESP_OK || crvena != ESP_OK || bazer != ESP_OK)
  {
    printf("Inicijalizacija neuspesna \n");
    return;
  }
  else
    printf("Inicijalizacija uspesna \n");
  status_que = xQueueCreate(1,sizeof(status_sistema_t));
  if(status_que ==NULL)
  {
    printf("Kreiranje statusa queua nije uspelo\n");
    return;
  }
  else
  {
    printf("Kreiranje status queua je uspelo\n");
  }
  state_buzzer_que = xQueueCreate(1, sizeof(stanje_sistema));
  if (state_buzzer_que == NULL)
  {
    printf("Kreiranje buzzer state que-a nije uspelo\n");
    return;
  }
  state_que = xQueueCreate(1, sizeof(stanje_sistema));
  if (state_que == NULL)
  {
    printf("Kreiranje state que-a nije uspelo\n");
    return;
  }
  sensor_que = xQueueCreate(5, sizeof(poruka_sistema_t));
  if (sensor_que == NULL)
  {
    printf("Kreiranje sensor queua-a nije uspelo\n");
    return;
  }
  static control_queues_t control_queues;

  control_queues.sensor_que = sensor_que;
  control_queues.status_que = status_que;
  control_queues.state_que = state_que;
  control_queues.state_buzzer_que = state_buzzer_que;
  BaseType_t stauts_cli = xTaskCreate(cli_task, "CLI_task", 2048, &control_queues, 2, &cli_handle);
  if (stauts_cli == pdPASS)
  {
    printf("Task cli je kreiran\n");
  }
  else
  {
    printf("Task cli nije kreiran\n");
  }
  BaseType_t status_buzzer = xTaskCreate(Buzzer_Task, "buzzer_task", 2048, state_buzzer_que, 6, &buzzer_handle);
  if (status_buzzer == pdPASS)
  {
    printf("Task bazzer je kreiran\n");
  }
  else
  {
    printf("taks bazer nije kreiran\n");
  }
  BaseType_t status_led = xTaskCreate(LED_Task, "led_dioda", 2048, state_que, 4, &led_dioda_handle);
  if (status_led == pdPASS)
  {
    printf("Task led_dioda kreiran\n");
  }
  else
  {
    printf("Task led_dioda nije kreiran\n");
  }
  BaseType_t status_senzor = xTaskCreate(sensor_task, "temp and humidity sensor", 2048, sensor_que, 5, &sensor_handle);
  if (status_senzor == pdPASS)
  {
    printf("Task sensor je kreiran\n");
  }
  else
  {
    printf("task sensor nije kreiran\n");
  }
  BaseType_t status_control = xTaskCreate(control_Task, "control queue task", 2048, &control_queues, 3, &control_handle);
  {
    if (status_control == pdPASS)
    {
      printf("Control task je kreiran\n");
    }
    else
    {
      printf("control task nije kreiran\n");
    }
  }

  while (1)
  {
    // gpio_set_level(BUZZER_PIN,1);
    // vTaskDelay(pdMS_TO_TICKS(200));
    // gpio_set_level(BUZZER_PIN,0);
    // gpio_set_level(LED_ZELENA,1);
    // gpio_set_level(LED_CRVENA,0);
    // vTaskDelay(pdMS_TO_TICKS(500));
    // gpio_set_level(LED_ZELENA,0);
    // gpio_set_level(LED_CRVENA,1);
    // vTaskDelay(pdMS_TO_TICKS(500));
    vTaskDelay(pdMS_TO_TICKS(1000));
  }
}
