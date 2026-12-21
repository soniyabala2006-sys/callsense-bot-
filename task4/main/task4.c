#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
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
SemaphoreHandle_t sensor_semaphore;
SemaphoreHandle_t sensor_mutex;
float g_front_distance = -1.0f;
float g_left_distance = -1.0f;
float g_right_distance = -1.0f;
void ultrasonic_trigger(gpio_num_t trig_pin);
float ultrasonic_distance(gpio_num_t echo_pin);
void ultrasonic_task(void *pvParameters);
void motor_task(void *pvParameters);
void app_main(void)
{
    sensor_semaphore = xSemaphoreCreateBinary();
    sensor_mutex = xSemaphoreCreateMutex();
    if (sensor_semaphore == NULL || sensor_mutex == NULL)
    {
        printf("Semaphore or Mutex creation failed!\n");
        return;
    }
    printf("Semaphore and Mutex created successfully!\n");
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
    xTaskCreate(
        ultrasonic_task,
        "Ultrasonic Task",
        4096,
        NULL,
        5,
        NULL
    );
    xTaskCreate(
        motor_task,
        "Motor Task",
        4096,
        NULL,
        5,
        NULL
    );
}
void ultrasonic_task(void *pvParameters)
{
    while (1)
    {
        ultrasonic_trigger(FRONT_TRIG);
        float front = ultrasonic_distance(FRONT_ECHO);
        vTaskDelay(pdMS_TO_TICKS(30));
        ultrasonic_trigger(LEFT_TRIG);
        float left = ultrasonic_distance(LEFT_ECHO);
        vTaskDelay(pdMS_TO_TICKS(30));
        ultrasonic_trigger(RIGHT_TRIG);
        float right = ultrasonic_distance(RIGHT_ECHO);
        vTaskDelay(pdMS_TO_TICKS(30));
        xSemaphoreTake(sensor_mutex, portMAX_DELAY);
        g_front_distance = front;
        g_left_distance = left;
        g_right_distance = right;
        xSemaphoreGive(sensor_mutex);
        xSemaphoreGive(sensor_semaphore);
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}
void motor_task(void *pvParameters)
{
    float front;
    float left;
    float right;
    while (1)
    {
        xSemaphoreTake(sensor_semaphore, portMAX_DELAY);
        xSemaphoreTake(sensor_mutex, portMAX_DELAY);
        front = g_front_distance;
        left = g_left_distance;
        right = g_right_distance;
        xSemaphoreGive(sensor_mutex);
        if (front < 0 || left < 0 || right < 0)
        {
            stop_robot();
            printf("Sensor reading error!\n");
        }
        else if (front > 20)
        {
            move_forward();
            printf("Moving Forward\n");
        }
        else
        {
            stop_robot();
            if (left > 20 && left > right)
            {
                turn_left();
                vTaskDelay(pdMS_TO_TICKS(300));
                stop_robot();
                printf("Turning Left\n");
            }
            else if (right > 20)
            {
                turn_right();
                vTaskDelay(pdMS_TO_TICKS(300));
                stop_robot();
                printf("Turning Right\n");
            }
            else
            {
                stop_robot();
                printf("Path Blocked!\n");
            }
        }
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
    int64_t start;
    int64_t end;
    int64_t timeout_start = esp_timer_get_time();
    while (gpio_get_level(echo_pin) == 0)
    {
        if (esp_timer_get_time() - timeout_start > 30000)
        {
            return -1.0f;
        }
    }
    start = esp_timer_get_time();
    while (gpio_get_level(echo_pin) == 1)
    {
        if (esp_timer_get_time() - start > 30000)
        {
            return -1.0f;
        }
    }
    end = esp_timer_get_time();
    return ((end - start) * 0.0343f) / 2.0f;
}