#ifndef SERVO_H
#define SERVO_H

#include "pico/stdlib.h"
#include "hardware/pwm.h"
#include <stdint.h>

typedef struct {
    uint gpio;
    float last_angle;
} ServoMotor;

void Servo_init(ServoMotor *servo, uint gpio);
uint16_t Servo_angle_to_level(float angle);
void Servo_goto_angle(ServoMotor *servo, float angle);
float Servo_move_by_luminosity(ServoMotor *servo, uint16_t lum);

#endif
