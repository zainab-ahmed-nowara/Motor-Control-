#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

#include "GPIO_driver.h"

typedef enum {
    MOTOR_STOPPED,
    MOTOR_FORWARD,
    MOTOR_BACKWARD
} Motor_State;

typedef struct {
    GPIO_PinConfig enable_pin;   // PWM/enable pin
    GPIO_PinConfig in1_pin;      // Input 1 for direction
    GPIO_PinConfig in2_pin;      // Input 2 for direction
    Motor_State current_state;
} Motor_Config;

void Motor_Init(Motor_Config *config);
void Motor_SetDirection(Motor_Config *config, Motor_State state);
void Motor_Stop(Motor_Config *config);

#endif