#include "gpio_utils.h"

esp_err_t init_gpio(gpio_num_t led_dioda)
  {
  esp_err_t ret;
  ret = gpio_reset_pin(led_dioda);
  if(ret != ESP_OK)
  {
    return ret;
  }
  ret = gpio_set_direction(led_dioda,GPIO_MODE_OUTPUT);
  if(ret != ESP_OK)
  {
    return ret;
  }
  return ESP_OK;
  }

 