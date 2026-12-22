#include "servo_control.h"
#include "driver/ledc.h"
#include "esp_err.h"
#define SERVO_FREQUENCY 50
#define SERVO_PERIOD_US 20000
#define SERVO_MIN_PULSE_US 500
#define SERVO_MAX_PULSE_US 2500
#define SERVO_MAX_ANGLE 180
static void servo_timer_init(void){
    ledc_timer_config_t timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = LEDC_TIMER_16_BIT,
        .timer_num = LEDC_TIMER_0,
        .freq_hz = SERVO_FREQUENCY,
        .clk_cfg = LEDC_AUTO_CLK
    };
    ledc_timer_config(&timer);
}
static void servo_channel_init(void){
    ledc_channel_config_t channel = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = LEDC_CHANNEL_0,
        .timer_sel = LEDC_TIMER_0,
        .intr_type = LEDC_INTR_DISABLE,
        .gpio_num = 18,
        .duty = 0,
        .hpoint = 0
    };
    ledc_channel_config(&channel);
    channel.channel = LEDC_CHANNEL_1;
    channel.gpio_num = 19;
    ledc_channel_config(&channel);
    channel.channel = LEDC_CHANNEL_2;
    channel.gpio_num = 21;
    ledc_channel_config(&channel);
}
static uint32_t angle_to_duty(int angle){
    uint32_t pulse_width;
    pulse_width = SERVO_MIN_PULSE_US + ((SERVO_MAX_PULSE_US - SERVO_MIN_PULSE_US) * angle)/SERVO_MAX_ANGLE;
    return (pulse_width * 65535)/SERVO_PERIOD_US;
}
void servo_set_angle(int channel,int angle)
{
    uint32_t duty = angle_to_duty(angle);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, channel, duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, channel);
}
void servo_init(void)
{
    servo_timer_init();
    servo_channel_init();
}