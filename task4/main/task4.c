#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_rom_sys.h"
#include "motor_control.h"
#define FRONT_TRIG GPIO_NUM_5
#define FRONT_ECHO GPIO_NUM_18
#define LEFT_TRIG GPIO_NUM_21
#define LEFT_ECHO GPIO_NUM_19
#define RIGHT_TRIG GPIO_NUM_22
#define RIGHT_ECHO GPIO_NUM_23
void ultrasonic_trigger(gpio_num_t trig_pin);
float ultrasonic_distance(gpio_num_t echo_pin);
void app_main(void){
    motor_init();
    gpio_reset_pin(FRONT_TRIG);
    gpio_set_direction(FRONT_TRIG, GPIO_MODE_OUTPUT);
    gpio_reset_pin(FRONT_ECHO);
    gpio_set_direction(FRONT_ECHO, GPIO_MODE_INPUT);
    gpio_reset_pin(LEFT_TRIG);
    gpio_set_direction(LEFT_TRIG, GPIO_MODE_OUTPUT);
    gpio_reset_pin(LEFT_ECHO);
    gpio_set_direction(LEFT_ECHO, GPIO_MODE_INPUT);
    gpio_reset_pin(RIGHT_TRIG);
    gpio_set_direction(RIGHT_TRIG, GPIO_MODE_OUTPUT);
    gpio_reset_pin(RIGHT_ECHO);
    gpio_set_direction(RIGHT_ECHO, GPIO_MODE_INPUT);
    while(1){
        ultrasonic_trigger(FRONT_TRIG);
        float front_distance = ultrasonic_distance(FRONT_ECHO);
        vTaskDelay(pdMS_TO_TICKS(30));
        ultrasonic_trigger(LEFT_TRIG);
        float left_distance = ultrasonic_distance(LEFT_ECHO);
        vTaskDelay(pdMS_TO_TICKS(30));
        ultrasonic_trigger(RIGHT_TRIG);
        float right_distance = ultrasonic_distance(RIGHT_ECHO);
        vTaskDelay(pdMS_TO_TICKS(30));
        if(front_distance > 20){
            move_forward();
        }
        else{
            stop_robot();
            if(left_distance > 20 && left_distance > right_distance){
                vTaskDelay(pdMS_TO_TICKS(300));
                turn_left();
                stop_robot();
            }
            else if(right_distance > 20){
                vTaskDelay(pdMS_TO_TICKS(300));
                turn_right();
                stop_robot();
            }
            else{
                stop_robot();
            }
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
void ultrasonic_trigger(gpio_num_t trig_pin)
{
    gpio_set_level(trig_pin, 0);
    esp_rom_delay_us(2);
    gpio_set_level(trig_pin, 1);
    esp_rom_delay_us(10);
    gpio_set_level(trig_pin, 0);
}
float ultrasonic_distance(gpio_num_t echo_pin)
{
    int64_t start, end;
    int64_t timeout_start = esp_timer_get_time();
    while(gpio_get_level(echo_pin)==0)
    {
        if(esp_timer_get_time() - timeout_start > 30000)
        return -1.0f;
    }
    start = esp_timer_get_time();
    while(gpio_get_level(echo_pin)==1)
    {
        if(esp_timer_get_time() - timeout_start > 30000)
        return -1.0f;
    }
    end = esp_timer_get_time();
    return((end - start)*0.0343)/2;
}