#include <stdio.h>
#include <stdbool.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include "gpio_utils.h"
#include "dht11.h"
#include "app_state.h"

 QueueHandle_t state_que;
 QueueHandle_t sensor_que;
 struct podaci_sa_senzora{
  float temp ;
  float vlaznost;
  bool ocitavanje;
  }; 
  struct podaci_sa_senzora senzor;

void control_Task(void *pvParameters)
 {
   struct podaci_sa_senzora primljeno;
   int brojac = 0;
   fsm_t fsm_stanje = {STANJE_IDLE,0};
   int staro_stanje = fsm_stanje.stanje;
   dogadaj_sistema dogadjaj = DOGADJAJ_START;
   machine_stepSteps(&fsm_stanje,dogadjaj,0);
   if(staro_stanje !=fsm_stanje.stanje)
   {
     printf("Doslo je do promene stanja iz %s -> %s\n", ime_stanja(staro_stanje), ime_stanja(fsm_stanje.stanje));
     if(xQueueOverwrite(state_que,&fsm_stanje.stanje) ==pdPASS)
     {
      printf("slanje Queuea status je uspesno\n");
     }
     else
     {
      printf("Slanje Queuea status je nesupesno\n");
     }
   }
   printf("Stanje sistema je:%s,Dogadjaj sistema je:%s, Brojac je:%d\n",ime_stanja(fsm_stanje.stanje),ime_dogadjaja(dogadjaj),fsm_stanje.brojac_gresaka);
   while(1)
   {
    brojac++;
    if(brojac>=5)
    {
      printf("Preostalo stack memorije control taska: %u bajtova\n",(unsigned)uxTaskGetStackHighWaterMark(NULL));
      brojac=0;
    }
    if(xQueueReceive(sensor_que,&primljeno,pdMS_TO_TICKS(5000))==pdPASS)
    {
      
      printf("Prijem temp i vlaznosti je uspeo\n Primljena temp i vlaznost su %.1f %.1f\n", primljeno.temp,
        primljeno.vlaznost);
      if(primljeno.ocitavanje==true)
      {
        staro_stanje = fsm_stanje.stanje;
        dogadjaj = DOGADJAJ_MERENJE;
        machine_stepSteps(&fsm_stanje,dogadjaj,primljeno.temp);
           if(staro_stanje!= fsm_stanje.stanje)
        {
            printf("Doslo je do promene stanja iz %s -> %s\n", ime_stanja(staro_stanje), ime_stanja(fsm_stanje.stanje));
              if(xQueueOverwrite(state_que,&fsm_stanje.stanje) ==pdPASS)
             {
             printf("slanje Queuea status je uspesno\n");
             }
            else
             {
               printf("Slanje Queuea status je nesupesno\n");
               }
        }
        printf("STANJE:%s, DOGADJAJ:%s, brojac:%d\n", ime_stanja(fsm_stanje.stanje),ime_dogadjaja(dogadjaj),fsm_stanje.brojac_gresaka);
      }
      else
      {
        staro_stanje = fsm_stanje.stanje;
        dogadjaj = DOGADJAJ_GRESKA_SENZORA;
        machine_stepSteps(&fsm_stanje,dogadjaj,0);
           if(staro_stanje!= fsm_stanje.stanje)
        {
             printf("Doslo je do promene stanja iz %s -> %s\n", ime_stanja(staro_stanje), ime_stanja(fsm_stanje.stanje));
               if(xQueueOverwrite(state_que,&fsm_stanje.stanje) ==pdPASS)
              {
                 printf("slanje Queuea status je uspesno\n");
              }
             else
              {
               printf("Slanje Queuea status je nesupesno\n");
               }
        }
        printf("STANJE:%s, DOGADJAJ:%s, brojac:%d\n",ime_stanja(fsm_stanje.stanje),ime_dogadjaja(dogadjaj),fsm_stanje.brojac_gresaka);
      }
      
    }
    else
    {
      
      printf("Prijem temp i vlaznosti nije uspeo iz queuea\n");
    }
 
   }
     
 } 
void Buzzer_Task(void *pvParameters)
{
  int brojac = 0;
  while(1)
  {
   brojac++;
   if(brojac>=5)
   {
    printf("Preostalo stack memorije bazera: %u bajtova\n",(unsigned)uxTaskGetStackHighWaterMark(NULL));
    brojac =0;
   }
   //gpio_set_level(BUZZER_PIN,1);
   vTaskDelay(pdMS_TO_TICKS(1000));
   gpio_set_level(BUZZER_PIN,0);
   vTaskDelay(pdMS_TO_TICKS(3000));
  }

}
void LED_Task(void *pvParameters)
{
   stanje_sistema primljeno_stanje = STANJE_IDLE;
  int brojac = 0;
  bool crvena = false;
  while(1)
  { 
   
  
    brojac++;
    if(brojac>=5)
    {
      printf("Preostalo stacka led_taska je : %u u bajtovima\n",(unsigned)uxTaskGetStackHighWaterMark(NULL));
      brojac=0;
    }
    if(xQueueReceive(state_que,&primljeno_stanje,pdMS_TO_TICKS(1000))==pdPASS)
    {
      printf("Queue-e state_machine je primljen.\n Stanje sistema je:%d",primljeno_stanje);
    }
     else
    {
      printf("Queue- state machine nije primljen \n");
    }
   
      if(primljeno_stanje==STANJE_IDLE)
      {
        gpio_set_level(LED_CRVENA,0);
        gpio_set_level(LED_ZELENA,0);
        crvena = false;

      }
      else if(primljeno_stanje==STANJE_RUNNING)
      {
       gpio_set_level(LED_CRVENA,0);
       gpio_set_level(LED_ZELENA,1);
       crvena = false;
      }
      else if(primljeno_stanje==STANJE_FAULT)
      {
      
      gpio_set_level(LED_CRVENA,1);
      gpio_set_level(LED_ZELENA,0);
      crvena = false;
      }
      else if(primljeno_stanje==STANJE_WARNING)
      {
      gpio_set_level(LED_ZELENA,0);
        if(crvena==true)
        {
          gpio_set_level(LED_CRVENA,1);
          crvena = false;
        }
        else if(crvena==false)
        {
          gpio_set_level(LED_CRVENA,0);
          crvena = true;
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
      }   
    //gpio_set_level(LED_CRVENA,1);
    //gpio_set_level(LED_ZELENA,0);
    //vTaskDelay(pdMS_TO_TICKS(2000));
    //gpio_set_level(LED_CRVENA,0);
    //gpio_set_level(LED_ZELENA,1);
    //vTaskDelay(pdMS_TO_TICKS(2000));
  }
}
void sensor_task(void *pvParameters)
{
  TickType_t lastWake = xTaskGetTickCount();
  const TickType_t period = pdMS_TO_TICKS(2000);
  int brojac = 0;
  while(1)
  {
    brojac++;
    if(brojac>=5){
    printf("Slobodan stack sensor_taska u bajtovima je : %u u bajtovima\n", (unsigned)uxTaskGetStackHighWaterMark(NULL));
    brojac = 0;
    }
    esp_err_t vrednost = dht11_read_sensor(&senzor.temp, &senzor.vlaznost);
    if(vrednost !=ESP_OK)
    { 
      senzor.ocitavanje = false;
      printf("Citanje senzora nije uspelo\n");
    }

   else{
    printf("Vrednost temperature i vlaznost vazduha je : %.1f %.1f\n", senzor.temp,
      senzor.vlaznost);
      senzor.ocitavanje = true;
    }
    if(xQueueOverwrite(sensor_que,&senzor)==pdPASS)
      printf("Slanje queuea je uspelo\n");
      else
      printf("Slanje queuea nije uspelo\n");
      vTaskDelayUntil(&lastWake,period);
  }

}
void app_main(void)
{
  esp_err_t bazer = init_gpio(BUZZER_PIN);
  esp_err_t zelena =  init_gpio(LED_ZELENA);
  esp_err_t crvena = init_gpio(LED_CRVENA);
  TaskHandle_t sensor_handle = NULL;
  TaskHandle_t led_dioda_handle = NULL;
  TaskHandle_t buzzer_handle = NULL;
  TaskHandle_t control_handle = NULL;
  if(zelena != ESP_OK || crvena != ESP_OK || bazer != ESP_OK)
  {
    printf("Inicijalizacija neuspesna \n");
    return;
  }
  else
    printf("Inicijalizacija uspesna \n");
  state_que = xQueueCreate(1,sizeof(stanje_sistema));
  if(state_que==NULL)
  {
    printf("Kreiranje state que-a nije uspelo\n");
    return;
  }
  sensor_que = xQueueCreate(1,sizeof(struct podaci_sa_senzora));
  if(sensor_que==NULL)
  {
    printf("Kreiranje sensor queua-a nije uspelo\n");
    return;
  }
  BaseType_t status_buzzer = xTaskCreate(Buzzer_Task,"buzzer_task",2048,NULL,6,&buzzer_handle);
  if(status_buzzer ==pdPASS)
  {
    printf("Task bazzer je kreiran\n");
  }
  else
  {
    printf("taks bazer nije kreiran\n");
  }
  BaseType_t status_led = xTaskCreate(LED_Task,"led_dioda",2048,NULL,4,&led_dioda_handle);
  if(status_led ==pdPASS)
  {
    printf("Task led_dioda kreiran\n");
  }
  else
  {
    printf("Task led_dioda nije kreiran\n");
  }
  BaseType_t status_senzor = xTaskCreate(sensor_task,"temp and humidity sensor", 2048, NULL, 5, &sensor_handle);
  if(status_senzor ==pdPASS)
  {
    printf("Task sensor je kreiran\n");
  }
  else
  {
    printf("task sensor nije kreiran\n");
  }
  BaseType_t status_control = xTaskCreate(control_Task,"control queue task", 2048,NULL,3,&control_handle);
  {
    if(status_control==pdPASS)
    {
      printf("Control task je kreiran\n");
    }
    else
    {
      printf("control task nije kreiran\n");
    }

  }


 while(1)
 {
  //gpio_set_level(BUZZER_PIN,1);
  //vTaskDelay(pdMS_TO_TICKS(200));
  //gpio_set_level(BUZZER_PIN,0);
  //gpio_set_level(LED_ZELENA,1);
  //gpio_set_level(LED_CRVENA,0);
  //vTaskDelay(pdMS_TO_TICKS(500));
  //gpio_set_level(LED_ZELENA,0);
  //gpio_set_level(LED_CRVENA,1);
  //vTaskDelay(pdMS_TO_TICKS(500));
  vTaskDelay(pdMS_TO_TICKS(1000));

 }
}
