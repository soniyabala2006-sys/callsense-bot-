#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_timer.h"
#include "esp_rom_sys.h"
#define TRIG_GPIO GPIO_NUM_5
#define ECHO_GPIO GPIO_NUM_18
void ultrasonic_trigger(void);
float ultrasonic_distance(void);
void app_main(void){
    gpio_reset_pin(TRIG_GPIO);
    gpio_set_direction(TRIG_GPIO, GPIO_MODE_OUTPUT);
    gpio_reset_pin(ECHO_GPIO);
    gpio_set_direction(ECHO_GPIO, GPIO_MODE_INPUT);
    while(1){
        ultrasonic_trigger();
        float distance = ultrasonic_distance();
        if(distance >= 0)
        {
            printf("Distance: %.2f cm\n",distance);
        }
        else{
            printf("No obstacle detection\n");
        }
        vTaskDelay(pdMS_TO_TICKS(1000));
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
    while(gpio_get_level(ECHO_GPIO)==0)
    {
        start=esp_timer_get_time();
        if(esp_timer_get_time() - start > 30000)
        return -1;
    }
    start = esp_timer_get_time();
    while(gpio_get_level(ECHO_GPIO)==1)
    {
        if(esp_timer_get_time() - start > 30000)
        return -1;
    }
    end = esp_timer_get_time();
    return((end - start)*0.0343)/2;
}