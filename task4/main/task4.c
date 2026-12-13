#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "ultrasonic.h"
#include "motor_control.h"
#define TRIG_PIN GPIO_NUM_23
#define ECHO_PIN GPIO_NUM_34
#define OBSTACLE_DISTANCE 25
static const char *TAG = "OBSTACLE_ROBOT";
ultrasonic_t front_sensor;
void app_main(void)
{
    float distance;
    ESP_ERROR_CHECK(ultrasonic_init(
        &front_sensor, TRIG_PIN, ECHO_PIN));
    motor_init();
    ESP_LOGI(TAG, "Obstacle Robot Started");
    while (1)
    {
        if (ultrasonic_read_cm(&front_sensor, &distance) == ESP_OK)
        {
            ESP_LOGI(TAG, "Distance: %.2f cm", distance);
            if (distance > OBSTACLE_DISTANCE)
            {
                motor_forward();
                ESP_LOGI(TAG, "Moving Forward");
            }
            else
            {
                motor_stop();
                ESP_LOGI(TAG, "Obstacle Detected - Stopped");
            }
        }
        else
        {
            motor_stop();
            ESP_LOGW(TAG, "Sensor Reading Failed");
        }
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}
