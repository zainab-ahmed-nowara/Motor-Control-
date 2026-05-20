#ifndef SWITCHES_DRIVER_H
#define SWITCHES_DRIVER_H

#include "GPIO_driver.h"

typedef struct {
    GPIO_PinConfig switch_pin;
    uint8 previous_state;
} Switch_Config;

void Switch_Init(Switch_Config *sw);
uint8 Switch_IsRisingEdge(Switch_Config *sw);
uint8 Switch_IsFallingEdge(Switch_Config *sw);
uint8 Switch_IsPressed(Switch_Config *sw);
void Switch_Update(Switch_Config *sw);  // Call periodically in main loop

#endif