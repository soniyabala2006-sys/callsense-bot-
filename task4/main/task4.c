#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_rom_sys.h"
#include "motor_control.h"
#define TRIG_GPIO GPIO_NUM_5
#define ECHO_GPIO GPIO_NUM_18
void ultrasonic_trigger(void);
float ultrasonic_distance(void);
void app_main(void){
    int turn_direction  = 0;
    motor_init();
    gpio_reset_pin(TRIG_GPIO);
    gpio_set_direction(TRIG_GPIO, GPIO_MODE_OUTPUT);
    gpio_reset_pin(ECHO_GPIO);
    gpio_set_direction(ECHO_GPIO, GPIO_MODE_INPUT);
    while(1){
        ultrasonic_trigger();
        float distance = ultrasonic_distance();
        if(distance < 0){
            stop_robot();
        }
        else if(distance > 20)
        {
            move_forward();
        }
        else{
            stop_robot();
            if(turn_direction == 0){
                turn_left();
            }
            else{
                turn_right();
            }
            turn_direction = !turn_direction;
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
void ultrasonic_trigger(void)
{
    gpio_set_level(TRIG_GPIO, 0);
    esp_rom_delay_us(2);
    gpio_set_level(TRIG_GPIO, 1);
    esp_rom_delay_us(10);
    gpio_set_level(TRIG_GPIO, 0);
}
float ultrasonic_distance(void)
{
    int64_t start, end;
    int64_t timeout_start = esp_timer_get_time();
    while(gpio_get_level(ECHO_GPIO)==0)
    {
        if(esp_timer_get_time() - timeout_start > 30000)
        return -1.0f;
    }
    start = esp_timer_get_time();
    while(gpio_get_level(ECHO_GPIO)==1)
    {
        if(esp_timer_get_time() - timeout_start > 30000)
        return -1.0f;
    }
    end = esp_timer_get_time();
    return((end - start)*0.0343)/2;
}