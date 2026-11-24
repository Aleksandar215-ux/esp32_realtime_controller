#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#define LED_ZELENA 18
#define LED_CRVENA 25

void app_main(void)
{
  gpio_reset_pin(LED_CRVENA);
  gpio_set_direction(LED_CRVENA,GPIO_MODE_OUTPUT);
  gpio_reset_pin(LED_ZELENA);
  gpio_set_direction(LED_ZELENA,GPIO_MODE_OUTPUT);

 while(1)
 {
  gpio_set_level(LED_ZELENA,1);
  gpio_set_level(LED_CRVENA,0);
  vTaskDelay(pdMS_TO_TICKS(500));
  gpio_set_level(LED_ZELENA,0);
  gpio_set_level(LED_CRVENA,1);
  vTaskDelay(pdMS_TO_TICKS(500));
 }
}
