#include <stdio.h>
#include "servo.h"

#define LOG_SERVO(fmt, ...) printf("[SERVO] " fmt "\n", ##__VA_ARGS__)

uint16_t Servo_angle_to_level(float angle){
    if(angle < 0) angle = 0;
    if(angle > 180) angle = 180;
    float pulse = 0.5f + (angle / 180.0f) * 2.0f;
    return (uint16_t)((pulse / 20.0f) * 20000.0f);
}

void Servo_init(ServoMotor *servo, uint gpio){
    servo->gpio = gpio;
    servo->last_angle = 90.0f;
    gpio_set_function(gpio, GPIO_FUNC_PWM);
    uint slice = pwm_gpio_to_slice_num(gpio);
    pwm_config cfg = pwm_get_default_config();
    pwm_config_set_clkdiv(&cfg, 125.0f);
    pwm_config_set_wrap(&cfg, 20000);
    pwm_init(slice, &cfg, true);
    pwm_set_gpio_level(gpio, Servo_angle_to_level(servo->last_angle));
}

void Servo_goto_angle(ServoMotor *servo, float angle){
    uint16_t lvl = Servo_angle_to_level(angle);
    pwm_set_gpio_level(servo->gpio, lvl);
    servo->last_angle = angle;
}

float Servo_move_by_luminosity(ServoMotor *servo, uint16_t lum){
     if(lum < 500){  
        Servo_goto_angle(servo, 0.0f); 
    }
    else if(lum < 2000){ 
        float center = 90.0f;
        float range = 15.0f;
        float step = 1.0f;

        for(float a = center - range; a <= center + range; a += step){
            if(lum >= 2000) break; 
            pwm_set_gpio_level(servo->gpio, Servo_angle_to_level(a));
            sleep_ms(50);
        }
        for(float a = center + range; a >= center - range; a -= step){
            if(lum >= 2000) break; 
            pwm_set_gpio_level(servo->gpio, Servo_angle_to_level(a));
            sleep_ms(50);
        }
        servo->last_angle = 90.0f; 
    }
    else{
        pwm_set_gpio_level(servo->gpio, Servo_angle_to_level(servo->last_angle));
    }
}