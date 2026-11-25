#include "dht11.h"

esp_err_t dht11_read_sensor(int *temperatura, int *relative_humidity)
{
 *temperatura = 20;
 *relative_humidity = 25;
 return ESP_OK;
}