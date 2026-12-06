#ifndef SERVO_CONTROL_H
#define SERVO_CONTROL_H
#include "esp_err.h"
typedef enum
{
    SERVO_SHOULDER = 0,
    SERVO_ELBOW,
    SERVO_GRIPPER,
    SERVO_COUNT
}
servo_id_t;
esp_err_t servo_control_init(void);
esp_err_t servo_set_angle(servo_id_t servo, int angle);
esp_err_t servo_move_smooth(servo_id_t servo, int target_angle, int delay_ms);
#endif 