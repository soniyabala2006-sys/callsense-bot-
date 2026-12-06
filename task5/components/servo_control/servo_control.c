#include "servo_control.h"
#include "driver/ledc.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#define SERVO_FREQUENCY       50
#define SERVO_PERIOD_US       20000
#define SERVO_MIN_PULSE_US    500
#define SERVO_MAX_PULSE_US    2500
#define SERVO_DUTY_RESOLUTION LEDC_TIMER_14_BIT
#define SERVO_SHOULDER_PIN GPIO_NUM_18
#define SERVO_ELBOW_PIN    GPIO_NUM_19
#define SERVO_GRIPPER_PIN  GPIO_NUM_21
static const gpio_num_t servo_pins[SERVO_COUNT] =
{
    SERVO_SHOULDER_PIN,
    SERVO_ELBOW_PIN,
    SERVO_GRIPPER_PIN
};
static int current_angles[SERVO_COUNT] = {90, 90, 90};
static uint32_t angle_to_duty(int angle)
{
    uint32_t pulse_width;
    pulse_width = SERVO_MIN_PULSE_US +
        ((SERVO_MAX_PULSE_US - SERVO_MIN_PULSE_US) * angle) / 180;
    return (pulse_width * ((1U << 14) - 1)) / SERVO_PERIOD_US;
}
esp_err_t servo_control_init(void)
{
    ledc_timer_config_t timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .timer_num = LEDC_TIMER_0,
        .duty_resolution = SERVO_DUTY_RESOLUTION,
        .freq_hz = SERVO_FREQUENCY,
        .clk_cfg = LEDC_AUTO_CLK
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer));
    for (int i = 0; i < SERVO_COUNT; i++)
    {
        ledc_channel_config_t channel = {
            .gpio_num = servo_pins[i],
            .speed_mode = LEDC_LOW_SPEED_MODE,
            .channel = i,
            .intr_type = LEDC_INTR_DISABLE,
            .timer_sel = LEDC_TIMER_0,
            .duty = 0,
            .hpoint = 0
        };
        ESP_ERROR_CHECK(ledc_channel_config(&channel));
    }
    for (int i = 0; i < SERVO_COUNT; i++)
    {
        ESP_ERROR_CHECK(servo_set_angle(i, 90));
    }
    return ESP_OK;
}
esp_err_t servo_set_angle(servo_id_t servo, int angle)
{
    if (servo < 0 || servo >= SERVO_COUNT ||
        angle < 0 || angle > 180)
    {
        return ESP_ERR_INVALID_ARG;
    }
    uint32_t duty = angle_to_duty(angle);
    ESP_ERROR_CHECK(ledc_set_duty(
        LEDC_LOW_SPEED_MODE, servo, duty));
    ESP_ERROR_CHECK(ledc_update_duty(
        LEDC_LOW_SPEED_MODE, servo));
    current_angles[servo] = angle;
    return ESP_OK;
}
esp_err_t servo_move_smooth(servo_id_t servo, int target_angle, int delay_ms)
{
    if (servo < 0 || servo >= SERVO_COUNT ||
        target_angle < 0 || target_angle > 180 ||
        delay_ms < 0)
    {
        return ESP_ERR_INVALID_ARG;
    }
    int current = current_angles[servo];
    while (current != target_angle)
    {
        if (current < target_angle)
            current++;
        else
            current--;
        ESP_ERROR_CHECK(servo_set_angle(servo, current));
        if (delay_ms > 0)
            vTaskDelay(pdMS_TO_TICKS(delay_ms));
    }
    return ESP_OK;
}