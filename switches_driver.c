#include "switches_driver.h"

void Switch_Init(Switch_Config *sw) {
    GPIO_PinInit(&sw->switch_pin);
    sw->previous_state = GPIO_ReadPin(&sw->switch_pin);
}

uint8 Switch_IsRisingEdge(Switch_Config *sw) {
    uint8 current = GPIO_ReadPin(&sw->switch_pin);
    return (current == GPIO_HIGH && sw->previous_state == GPIO_LOW);
}

uint8 Switch_IsPressed(Switch_Config *sw) {
    return (GPIO_ReadPin(&sw->switch_pin) == GPIO_HIGH);
}

void Switch_Update(Switch_Config *sw) {
    sw->previous_state = GPIO_ReadPin(&sw->switch_pin);
}