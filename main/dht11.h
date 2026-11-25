#ifndef DHT11_H
#define DHT11_H
#define DHT11_PIN 33
#include "esp_err.h"

esp_err_t dht11_read_sensor(float *temperatura, float *relative_humidity);


#endif // MACRO
