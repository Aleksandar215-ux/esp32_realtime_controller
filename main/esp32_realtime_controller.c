#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "gpio_utils.h"
#include "dht11.h"

void app_main(void)
{
  float temp = 0;
  float vlaznost = 0;
  esp_err_t bazer = init_gpio(BUZZER_PIN);
  esp_err_t zelena =  init_gpio(LED_ZELENA);
  esp_err_t crvena = init_gpio(LED_CRVENA);
  if(zelena != ESP_OK || crvena != ESP_OK || bazer != ESP_OK)
  {
    printf("Inicijalizacija neuspesna \n");
    return;
  }
  else
    printf("Inicijalizacija uspesna \n");

 while(1)
 {
  dht11_read_sensor(&temp, &vlaznost);
  printf("Vrednost temperature i vlaznost vazduha je : %.1f %.1f\n", temp,vlaznost);
  //gpio_set_level(BUZZER_PIN,1);
  vTaskDelay(pdMS_TO_TICKS(200));
  gpio_set_level(BUZZER_PIN,0);
  gpio_set_level(LED_ZELENA,1);
  gpio_set_level(LED_CRVENA,0);
  vTaskDelay(pdMS_TO_TICKS(500));
  gpio_set_level(LED_ZELENA,0);
  gpio_set_level(LED_CRVENA,1);
  vTaskDelay(pdMS_TO_TICKS(500));

 }
}
