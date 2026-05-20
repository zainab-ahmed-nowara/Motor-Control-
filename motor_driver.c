#include "motor_driver.h"

void Motor_Init(Motor_Config *config) {
    GPIO_PinInit(&config->enable_pin);
    GPIO_PinInit(&config->in1_pin);
    GPIO_PinInit(&config->in2_pin);

    // Initialize to stopped state
    GPIO_WritePin(&config->enable_pin, GPIO_LOW);
    GPIO_WritePin(&config->in1_pin, GPIO_LOW);
    GPIO_WritePin(&config->in2_pin, GPIO_LOW);
    config->current_state = MOTOR_STOPPED;
}

void Motor_SetDirection(Motor_Config *config, Motor_State state) {
    // Enable the motor
    GPIO_WritePin(&config->enable_pin, GPIO_HIGH);

    switch(state) {
        case MOTOR_FORWARD:
            GPIO_WritePin(&config->in1_pin, GPIO_HIGH);
            GPIO_WritePin(&config->in2_pin, GPIO_LOW);
            config->current_state = MOTOR_FORWARD;
            break;

        case MOTOR_BACKWARD:
            GPIO_WritePin(&config->in1_pin, GPIO_LOW);
            GPIO_WritePin(&config->in2_pin, GPIO_HIGH);
            config->current_state = MOTOR_BACKWARD;
            break;

        case MOTOR_STOPPED:
        default:
            Motor_Stop(config);
            break;
    }
}

void Motor_Stop(Motor_Config *config) {
    GPIO_WritePin(&config->enable_pin, GPIO_LOW);
    GPIO_WritePin(&config->in1_pin, GPIO_LOW);
    GPIO_WritePin(&config->in2_pin, GPIO_LOW);
    config->current_state = MOTOR_STOPPED;
}
