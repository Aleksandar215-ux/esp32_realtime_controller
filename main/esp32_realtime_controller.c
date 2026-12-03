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

QueueHandle_t state_que;
QueueHandle_t sensor_que;
QueueHandle_t state_buzzer_que;
QueueHandle_t status_que;

void provera_i_slanje_prethodnog_stanja(stanje_sistema staro_stanje, stanje_sistema trenutno)
{
  if (staro_stanje != trenutno)
  {
    printf("Doslo je do promene stanja iz %s -> %s\n", ime_stanja(staro_stanje), ime_stanja(trenutno));
    if(xQueueOverwrite(state_buzzer_que,&trenutno)==pdPASS)
    {
      printf("slanje Queuea bazera je uspesno\n");
    }
    else
    {
      printf("Slanje queuea bazera nije uspesno\n");
    }
    if (xQueueOverwrite(state_que, &trenutno) == pdPASS)
    {
      printf("slanje Queuea status je uspesno\n");
    }
    else
    {
      printf("Slanje Queuea status je nesupesno\n");
    }
  }
}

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
void control_Task(void *pvParameters)
{
  int brojac = 0;
  poruka_sistema_t primljeno_stanje_sistema_temp;
  fsm_t fsm_stanje = {STANJE_IDLE, 0};
  stanje_sistema staro_stanje = fsm_stanje.stanje;
  status_sistema_t status;
  printf("Stanje sistema je:%s, Brojac je:%d\n", ime_stanja(fsm_stanje.stanje), fsm_stanje.brojac_gresaka);
  while (1)
  {
    brojac++;
    if (brojac >= 5)
    {
      printf("Preostalo stack memorije control taska: %u bajtova\n", (unsigned)uxTaskGetStackHighWaterMark(NULL));
      brojac = 0;
    }
    if (xQueueReceive(sensor_que, &primljeno_stanje_sistema_temp, pdMS_TO_TICKS(5000)) == pdPASS)
    {

      printf("Prijem te je uspeo\n Primljena temp je %.1f\n", primljeno_stanje_sistema_temp.temperatura);
      staro_stanje = fsm_stanje.stanje;
      machine_stepSteps(&fsm_stanje, primljeno_stanje_sistema_temp.dogadjaj, primljeno_stanje_sistema_temp.temperatura);
      status.stanje = fsm_stanje.stanje;
      status.brojac_gresaka = fsm_stanje.brojac_gresaka;
      status.dogadjaj = primljeno_stanje_sistema_temp.dogadjaj;
      status.temperatura = primljeno_stanje_sistema_temp.temperatura;
      if(xQueueOverwrite(status_que,&status) == pdPASS)
      {
        printf("slanje status queua uspesno\n");
      }
      else
      {
        printf("slanje status queuea nije uspesno\n");
      }
      provera_i_slanje_prethodnog_stanja(staro_stanje, fsm_stanje.stanje);
      printf("STANJE:%s, DOGADJAJ:%s, brojac:%d\n", ime_stanja(fsm_stanje.stanje), ime_dogadjaja(primljeno_stanje_sistema_temp.dogadjaj), fsm_stanje.brojac_gresaka);
    }
    else
    {

      printf("Prijem temp i vlaznosti nije uspeo iz queuea\n");
    }
  }
}
void Buzzer_Task(void *pvParameters)
{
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
    novo_stanje = xQueueReceive(state_buzzer_que, &primljeno_stanje, pdMS_TO_TICKS(500));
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
void LED_Task(void *pvParameters)
{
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
    if (xQueueReceive(state_que, &primljeno_stanje, pdMS_TO_TICKS(1000)) == pdPASS)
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
void sensor_task(void *pvParameters)
{
  float vlaznost = 0;
  poruka_sistema_t poruka_sistema;
  TickType_t lastWake = xTaskGetTickCount();
  const TickType_t period = pdMS_TO_TICKS(2000);
  int brojac = 0;
  while (1)
  {
    brojac++;
    if (brojac >= 5)
    {
      printf("Slobodan stack sensor_taska u bajtovima je : %u u bajtovima\n", (unsigned)uxTaskGetStackHighWaterMark(NULL));
      brojac = 0;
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
    if (xQueueSend(sensor_que, &poruka_sistema, pdMS_TO_TICKS(1000)) == pdPASS)
      printf("Slanje queuea je uspelo\n");
    else
      printf("Slanje queuea nije uspelo\n");
    vTaskDelayUntil(&lastWake, period);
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
  BaseType_t stauts_cli = xTaskCreate(cli_task, "CLI_task", 2048, NULL, 2, &cli_handle);
  if (stauts_cli == pdPASS)
  {
    printf("Task cli je kreiran\n");
  }
  else
  {
    printf("Task cli nije kreiran\n");
  }
  BaseType_t status_buzzer = xTaskCreate(Buzzer_Task, "buzzer_task", 2048, NULL, 6, &buzzer_handle);
  if (status_buzzer == pdPASS)
  {
    printf("Task bazzer je kreiran\n");
  }
  else
  {
    printf("taks bazer nije kreiran\n");
  }
  BaseType_t status_led = xTaskCreate(LED_Task, "led_dioda", 2048, NULL, 4, &led_dioda_handle);
  if (status_led == pdPASS)
  {
    printf("Task led_dioda kreiran\n");
  }
  else
  {
    printf("Task led_dioda nije kreiran\n");
  }
  BaseType_t status_senzor = xTaskCreate(sensor_task, "temp and humidity sensor", 2048, NULL, 5, &sensor_handle);
  if (status_senzor == pdPASS)
  {
    printf("Task sensor je kreiran\n");
  }
  else
  {
    printf("task sensor nije kreiran\n");
  }
  BaseType_t status_control = xTaskCreate(control_Task, "control queue task", 2048, NULL, 3, &control_handle);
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
