#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "app_state.h"
#include "control_task.h"
#include "diagnostic_brojac.h"
#include <stdio.h>
#include "driver/gpio.h"
#include "gpio_utils.h"
#include "esp_attr.h"
static void  taster_isr(void *arg);
void button_task(void *pvParameters)
{
  control_queues_t *control  =(control_queues_t*)pvParameters;
  poruka_sistema_t poruka;
  while (1)
  {
  
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    vTaskDelay(pdMS_TO_TICKS(50));
    poruka.dogadjaj = DOGADJAJ_RESET;
    poruka.temperatura = 0.0f;
    if(xQueueSend(control->sensor_que, &poruka,pdMS_TO_TICKS(500)) == pdPASS)  //pvi parametar kom queu salje pdoatke, drugi na kojoj adresi queue cita podatke
    {
      printf("Slanje queu-ja tastera je uspelo\n");
    }
    else
    {
      printf("Slanje queu-ja tastera nije uspeolo\n");
      brojac_uvecavanje(DIAG_BROJ_GRESAKA_KOMUNIKACIJE);
    }
   
  }
}
esp_err_t button_init(TaskHandle_t button_handle)
{
 gpio_config_t button_config = {
    .pin_bit_mask = (1ULL << BUTTON_PIN),
    .mode = GPIO_MODE_INPUT,
    .pull_up_en = GPIO_PULLUP_ENABLE,
    .pull_down_en = GPIO_PULLDOWN_DISABLE,
    .intr_type = GPIO_INTR_NEGEDGE
};

  esp_err_t err = (gpio_config(&button_config));
  if(err != ESP_OK)
  return err;
  err = (gpio_install_isr_service(0));
  if(err !=ESP_OK)
  return err;
  return gpio_isr_handler_add(BUTTON_PIN, taster_isr,(void *)button_handle);
  
}

static void IRAM_ATTR taster_isr(void *arg)  //iram smesti u internu ram memoriju, da bude dostupno kad i flash memorija nije aktivna 
{
  TaskHandle_t handle = (TaskHandle_t)arg;
  BaseType_t probudjen = pdFALSE;
  vTaskNotifyGiveFromISR(handle,&probudjen); //prvi parametar handle kog taska zelimo da probudimo
  portYIELD_FROM_ISR(probudjen);     //da bi se odmah aktiviralo, da se prebaci na task koji ima veci prioritet, bez obzira sto je task manjeg prioriteta bio spreman pre njega
}