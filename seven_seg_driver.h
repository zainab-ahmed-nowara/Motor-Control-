#ifndef SEVEN_SEG_DRIVER_H
#define SEVEN_SEG_DRIVER_H

#include "GPIO_driver.h"
#define SEG_COUNT 8

typedef enum {
    SEG_COMMON_CATHODE,
    SEG_COMMON_ANODE
} SEG_Type;

typedef struct {
    GPIO_PinConfig pins[SEG_COUNT];
    SEG_Type type;
} seven_seg_Config;

void seven_seg_Init(seven_seg_Config *config);
void SEG_DisplayDigit(seven_seg_Config *config, uint8 digit);  
void SEG_DisplayChar(seven_seg_Config *config, char character);  
void SEG_DisplayDot(seven_seg_Config *config, uint8 state);
void SEG_Clear(seven_seg_Config *config);

#endif