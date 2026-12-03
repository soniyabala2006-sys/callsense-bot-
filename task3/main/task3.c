#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "ultrasonic.h"
#define TRIG_PIN GPIO_NUM_5
#define ECHO_PIN GPIO_NUM_18
static const char *TAG = "ULTRASONIC";
float median(float values[], int count)
{
    float temp;
    for(int i = 0; i < count - 1; i++)
    {
        for(int j = i+1; j < count; j++)
        {
            if(values[i] > values[j])
            {
                temp = values[i];
                values[i] = values[j];
                values[j] = temp;
            }
        }
    }
    return values[count / 2];
}
void app_main(void)
{
    ESP_ERROR_CHECK(ultrasonic_init(TRIG_PIN, ECHO_PIN));
    float readings[5];
    while (1)
    {
        int count = 0;
        for(int i = 0; i < 5; i++)
        {
            float distance;
            if(ultrasonic_read_cm(&distance) == ESP_OK)
            {
                readings[count] = distance;
                count++;
            }
            vTaskDelay(pdMS_TO_TICKS(60));
        }
        if (count == 5)
        {
            float result = median(readings, 5);
            ESP_LOGI(TAG, "Distance: %.2f cm", result);
        }
        else 
        {
            ESP_LOGW(TAG, "No object detected or unstable readings");
        }
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}