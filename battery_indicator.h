#ifndef BATTERY_INDICATOR_H
#define BATTERY_INDICATOR_H

#include "GPIO_driver.h"

#define MAX_BATTERY_LEVEL 4

typedef struct {
    GPIO_PinConfig leds[MAX_BATTERY_LEVEL];
    uint8 current_level;
    uint16 min_adc_thresholds[MAX_BATTERY_LEVEL];  // FIXED: Changed from uint8 to uint16
} BatteryIndicator_Config;

void BatteryIndicator_Init(BatteryIndicator_Config *config);
void BatteryIndicator_SetLevel(BatteryIndicator_Config *config, uint8 level);
uint8 BatteryIndicator_MapADCToLevel(BatteryIndicator_Config *config, uint16 adc_value);

#endif