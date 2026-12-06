#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "ultrasonic.h"
#include "motor_control.h"
#define FRONT_TRIG GPIO_NUM_23
#define FRONT_ECHO GPIO_NUM_34
#define LEFT_TRIG  GPIO_NUM_21
#define LEFT_ECHO  GPIO_NUM_35
#define RIGHT_TRIG GPIO_NUM_22
#define RIGHT_ECHO GPIO_NUM_32
#define OBSTACLE_DISTANCE 25
static const char *TAG = "OBSTACLE_ROBOT";
ultrasonic_t front_sensor;
ultrasonic_t left_sensor;
ultrasonic_t right_sensor;
void app_main(void)
{
    float front_distance;
    float left_distance;
    float right_distance;
    ESP_ERROR_CHECK(ultrasonic_init(
        &front_sensor, FRONT_TRIG, FRONT_ECHO));
    ESP_ERROR_CHECK(ultrasonic_init(
        &left_sensor, LEFT_TRIG, LEFT_ECHO));
    ESP_ERROR_CHECK(ultrasonic_init(
        &right_sensor, RIGHT_TRIG, RIGHT_ECHO));
    motor_init();
    ESP_LOGI(TAG, "Obstacle Avoiding Robot Started");
    while (1)
    {
        if (ultrasonic_read_cm(&front_sensor, &front_distance) == ESP_OK)
        {
            ESP_LOGI(TAG, "Front: %.2f cm", front_distance);
            if (front_distance > OBSTACLE_DISTANCE)
            {
                motor_forward();
            }
            else
            {
                motor_stop();
                vTaskDelay(pdMS_TO_TICKS(300));
                bool left_ok = (ultrasonic_read_cm(
                    &left_sensor, &left_distance) == ESP_OK);
                vTaskDelay(pdMS_TO_TICKS(60));
                bool right_ok = (ultrasonic_read_cm(
                    &right_sensor, &right_distance) == ESP_OK);
                if (left_ok && right_ok)
                {
                    ESP_LOGI(TAG, "Left: %.2f cm, Right: %.2f cm",
                             left_distance, right_distance);
                    if (left_distance > right_distance)
                    {
                        motor_left();
                        ESP_LOGI(TAG, "Turning Left");
                    }
                    else
                    {
                        motor_right();
                        ESP_LOGI(TAG, "Turning Right");
                    }
                    vTaskDelay(pdMS_TO_TICKS(500));
                }
                else
                {
                    motor_stop();
                    ESP_LOGW(TAG, "Side sensor reading failed");
                }
                motor_stop();
                vTaskDelay(pdMS_TO_TICKS(200));
            }
        }
        else
        {
            motor_stop();
            ESP_LOGW(TAG, "Front sensor reading failed");
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
