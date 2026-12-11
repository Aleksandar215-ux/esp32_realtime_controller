#ifndef GPIO_UTILS_H
#define GPIO_UTILS_H
#include "driver/gpio.h"
#define LED_ZELENA 18
#define LED_CRVENA 25
#define BUZZER_PIN 19
#define BUTTON_PIN 0

esp_err_t init_gpio(gpio_num_t led_dioda);

#endif