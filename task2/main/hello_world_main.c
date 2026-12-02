#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#define LED_GPIO     GPIO_NUM_18
#define BUTTON_GPIO  GPIO_NUM_4
#define DEBOUNCE_MS  30
static const char *TAG = "BUTTON_LED";
static QueueHandle_t gpio_evt_queue = NULL;
static void IRAM_ATTR button_isr_handler(void*arg)
{
    uint32_t gpio_num = (uint32_t)arg;
    BaseType_t higher_priority_task_woken = pdFALSE;
    xQueueSendFromISR(
        gpio_evt_queue,
        &gpio_num,
        &higher_priority_task_woken
    );
    if (higher_priority_task_woken){
        portYIELD_FROM_ISR();
    
    }
}
static void button_task(void*arg)
{
    uint32_t io_num;
    int last_button_state = 1;
    int led_state = 0;
    while (1){
        if (xQueueReceive(gpio_evt_queue,&io_num,portMAX_DELAY))
        {
            vTaskDelay(pdMS_TO_TICKS(DEBOUNCE_MS));
            int current_state = gpio_get_level(BUTTON_GPIO);
            if(current_state == 0&& last_button_state ==1){
                led_state = !led_state;
                gpio_set_level(LED_GPIO,led_state);
                ESP_LOGI(TAG, "Button pressed - LED %s",led_state ? "ON" : "OFF");
            
            }
            last_button_state = current_state;
        }
    }
}
void app_main(void)
{
    gpio_config_t led_config = {
        .pin_bit_mask = (1ull << LED_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&led_config);
    gpio_config_t button_config = {
        .pin_bit_mask = (1ULL << BUTTON_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_ANYEDGE
    };
    gpio_config(&button_config);
    gpio_set_level(LED_GPIO,0);
    gpio_evt_queue = xQueueCreate(10,sizeof(uint32_t));
    if (gpio_evt_queue == NULL){
        ESP_LOGE(TAG, "Failed to create GPIO event queue");
        return;
    }
    ESP_ERROR_CHECK(gpio_install_isr_service(0));
    ESP_ERROR_CHECK(
        gpio_isr_handler_add(
            BUTTON_GPIO,
            button_isr_handler,
            (void *)BUTTON_GPIO
        )
    );
    xTaskCreate(
        button_task,
        "button_task",
        2048,
        NULL,
        10,
        NULL
    );
    ESP_LOGI(TAG, "Button and LED application started");
}