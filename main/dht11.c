#include "dht11.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_rom_sys.h"

static int dht11_measure_level(int level, int timeout_us);
static esp_err_t dht11_configure_gpio(void);

esp_err_t dht11_read_sensor(float *temperatura, float *relative_humidity)
{
if(temperatura == NULL || relative_humidity == NULL)
    return ESP_ERR_INVALID_ARG;
uint8_t data[5] = {0};
esp_err_t ret =  dht11_configure_gpio();
if(ret != ESP_OK)
return ret; 
gpio_set_level(DHT11_PIN,0);
esp_rom_delay_us(18000);
gpio_set_level(DHT11_PIN,1);
int uspeh = dht11_measure_level(1,100);
if(uspeh==-1)
return ESP_ERR_TIMEOUT;
uspeh = dht11_measure_level(0,80);
if(uspeh == -1)
return ESP_ERR_TIMEOUT;
uspeh = dht11_measure_level(1,80);
if(uspeh == -1)
return ESP_ERR_TIMEOUT;

for(int i = 0; i<5;i++)
  {
    int bit = 0;
    for(int j = 0; j<8;j++)
    {
    int trajanje = dht11_measure_level(0,100);
    if(trajanje==-1)
    return ESP_ERR_TIMEOUT;
    trajanje = dht11_measure_level(1,100);
    if(trajanje==-1)
    return ESP_ERR_TIMEOUT;
     if(trajanje<=50)
     {
       bit = 0;
     }
     else
     {
       bit = 1;
      
     }
     data[i] = (data[i]<<1) | bit;
    }
  }
  uint8_t checksum = data[0] + data[1] + data[2] + data[3];
  if(checksum != data[4])
  return ESP_ERR_INVALID_CRC;
  *relative_humidity = data[0] + data[1] /10.0f;
  *temperatura = data[2] + data[3] / 10.0f;
return ESP_OK;
}

static int dht11_measure_level(int level, int timeout_us)
{
  int64_t start = esp_timer_get_time();
  while(level == gpio_get_level(DHT11_PIN))
  {
    if(esp_timer_get_time() - start >= timeout_us)
    {
        return -1;
    }
  }
  return (int) (esp_timer_get_time() - start);
 
}

static esp_err_t dht11_configure_gpio(void)
{ 
  esp_err_t ret = gpio_reset_pin(DHT11_PIN);
  if(ret != ESP_OK)
   {
    return ret;
   }
 ret = gpio_set_direction(DHT11_PIN, GPIO_MODE_INPUT_OUTPUT_OD);
  if(ret !=ESP_OK)
  {
    return ret;
  }
  ret =  gpio_set_pull_mode(DHT11_PIN,GPIO_PULLUP_ONLY);
  if(ret !=ESP_OK)
  {
    return ret;
  }
  return ESP_OK;
}