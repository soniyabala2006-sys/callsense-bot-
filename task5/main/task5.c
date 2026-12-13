#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "servo_control.h"
static const char *TAG = "SERVO_ARM";
void app_main(void)
{
    ESP_ERROR_CHECK(servo_control_init());
    ESP_LOGI(TAG, "Robotic Arm Started");
    while (1)
    {
        servo_move_smooth(SERVO_SHOULDER, 45, 15);
        vTaskDelay(pdMS_TO_TICKS(500));
        servo_move_smooth(SERVO_ELBOW, 120, 15);
        vTaskDelay(pdMS_TO_TICKS(500));
        servo_move_smooth(SERVO_GRIPPER, 30, 15);
        vTaskDelay(pdMS_TO_TICKS(1000));
        servo_move_smooth(SERVO_GRIPPER, 90, 15);
        servo_move_smooth(SERVO_ELBOW, 90, 15);
        servo_move_smooth(SERVO_SHOULDER, 90, 15);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
