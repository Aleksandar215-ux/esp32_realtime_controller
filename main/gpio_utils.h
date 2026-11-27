#ifndef GPIO_UTILS_H
#define GPIO_UTILS_H
#include "driver/gpio.h"
#define LED_ZELENA 18
#define LED_CRVENA 25
#define BUZZER_PIN 19
#define TEMP_WARNING_ON 31
#define TEMP_WARNING_OFF 29

esp_err_t init_gpio(gpio_num_t led_dioda);

#endif