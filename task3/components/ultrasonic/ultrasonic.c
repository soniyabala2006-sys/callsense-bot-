#include "ultrasonic.h"
#include "esp_timer.h"
#include "esp_rom_sys.h"
static gpio_num_t trig;
static gpio_num_t echo;
#define TIMEOUT_US 30000
esp_err_t ultrasonic_init(gpio_num_t trig_pin, gpio_num_t echo_pin)
{
    trig = trig_pin;
    echo = echo_pin;
    gpio_config_t trig_config = {
        .pin_bit_mask = (1ULL << trig),
        .mode = GPIO_MODE_OUTPUT
    };
    gpio_config_t echo_config = {
        .pin_bit_mask = (1ULL << echo),
        .mode = GPIO_MODE_INPUT
    };
    ESP_ERROR_CHECK(gpio_config(&trig_config));
    ESP_ERROR_CHECK(gpio_config(&echo_config));
    gpio_set_level(trig, 0);
    return ESP_OK;
}
esp_err_t ultrasonic_read_cm(float *distance)
{
    gpio_set_level(trig, 0);
    esp_rom_delay_us(2);
    gpio_set_level(trig, 1);
    esp_rom_delay_us(10);
    gpio_set_level(trig, 0);
    int64_t start = esp_timer_get_time();
    while (gpio_get_level(echo) == 0)
    {
        if(esp_timer_get_time() - start > TIMEOUT_US)
        return ESP_ERR_TIMEOUT;
    }
    int64_t pulse_start = esp_timer_get_time();
    while (gpio_get_level(echo) == 1)
    {
        if (esp_timer_get_time() - pulse_start > TIMEOUT_US)
        return ESP_ERR_TIMEOUT;
    }
    int64_t pulse_end = esp_timer_get_time();
    int64_t duration = pulse_end - pulse_start;
    *distance = (duration * 0.0343) / 2.0;
    return ESP_OK;
}