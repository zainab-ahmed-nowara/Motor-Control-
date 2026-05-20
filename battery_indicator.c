#include "battery_indicator.h"

void BatteryIndicator_Init(BatteryIndicator_Config *config) {
    int i;
    // Set default configuration thresholds
    config->min_adc_thresholds[0] = 50;  
    config->min_adc_thresholds[1] = 200;  
    config->min_adc_thresholds[2] = 400;  
    config->min_adc_thresholds[3] = 600;  
    
    for(i = 0; i < MAX_BATTERY_LEVEL; i++) {
        GPIO_PinInit(&config->leds[i]);
        GPIO_WritePin(&config->leds[i], GPIO_LOW);
    }
    config->current_level = 0;
}

void BatteryIndicator_SetLevel(BatteryIndicator_Config *config, uint8 level) {
    int i;
    
    if(level > MAX_BATTERY_LEVEL) {
        level = MAX_BATTERY_LEVEL;
    }
  
    
    config->current_level = level;
    
    for(i = 0; i < MAX_BATTERY_LEVEL; i++) {
        if(i < level) {
            GPIO_WritePin(&config->leds[i], GPIO_HIGH);
        } else {
            GPIO_WritePin(&config->leds[i], GPIO_LOW);
        }
    }
}

uint8 BatteryIndicator_MapADCToLevel(BatteryIndicator_Config *config, uint16 adc_value) {
    uint8 level;
    for(level = 0; level < MAX_BATTERY_LEVEL; level++) {
        if(adc_value < config->min_adc_thresholds[level]) {
            return level;
        }
    }
    return MAX_BATTERY_LEVEL;
}