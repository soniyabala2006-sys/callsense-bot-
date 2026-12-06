#ifndef ULTRASONIC_H
#define ULTRASONIC_H
#include "driver/gpio.h"
#include "esp_err.h"
typedef struct
{
    gpio_num_t trig;
    gpio_num_t echo;
}
ultrasonic_t;
esp_err_t ultrasonic_init(
    ultrasonic_t *sensor,
    gpio_num_t trig_pin,
    gpio_num_t echo_pin
);
esp_err_t ultrasonic_red_cm(
    ultrasonic_t *sensor,
    float *distance
);
#endif