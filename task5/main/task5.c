#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "servo_control.h"
void app_main(void)
{
    servo_init();
    printf("Servo initialization completed!\n");
    while(1){
        servo_set_angle(0, 0);
        vTaskDelay(pdMS_TO_TICKS(1000));
        servo_set_angle(0, 90);
        vTaskDelay(pdMS_TO_TICKS(1000));
        servo_set_angle(0, 180);
        vTaskDelay(pdMS_TO_TICKS(1000));
        servo_set_angle(1, 0);
        vTaskDelay(pdMS_TO_TICKS(1000));
        servo_set_angle(1, 90);
        vTaskDelay(pdMS_TO_TICKS(1000));
        servo_set_angle(1, 180);
        vTaskDelay(pdMS_TO_TICKS(1000));
        servo_set_angle(2, 0);
        vTaskDelay(pdMS_TO_TICKS(1000));
        servo_set_angle(2, 90);
        vTaskDelay(pdMS_TO_TICKS(1000));
        servo_set_angle(2, 180);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}