#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#define LED_GPIO GPIO_NUM_18
#define BUTTON_GPIO GPIO_NUM_4
void app_main(void)
{
    int led_state = 0;
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);
    gpio_reset_pin(BUTTON_GPIO);
    gpio_set_direction(BUTTON_GPIO, GPIO_MODE_INPUT);
    gpio_set_pull_mode(BUTTON_GPIO, GPIO_PULLUP_ONLY);
    while(1){
       if(gpio_get_level(BUTTON_GPIO)==0)
       {
        vTaskDelay(pdMS_TO_TICKS(50));
        if(gpio_get_level(BUTTON_GPIO)==0)
        {
            led_state=!led_state;
            if(led_state == 1)
            {
                printf("LED ON\n");
            }
            else
            {
                printf("LED OFF\n");
            }
            while(gpio_get_level(BUTTON_GPIO)==0)
            {
                vTaskDelay(pdMS_TO_TICKS(10));
            }
        }
       }
       vTaskDelay(pdMS_TO_TICKS(10));
    }
}