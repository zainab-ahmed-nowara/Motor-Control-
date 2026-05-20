#include "seven_seg_driver.h"

static void SEG_Write(seven_seg_Config* config, GPIO_PinConfig* pin, uint8 state) {
    if(config->type == SEG_COMMON_CATHODE) {
        GPIO_WritePin(pin, state);
    } else {
        GPIO_WritePin(pin, !state);
    }
}

void seven_seg_Init(seven_seg_Config *config) {
    int i;
    for(i = 0; i < SEG_COUNT; i++) {
        GPIO_PinInit(&config->pins[i]);
    }
}

void SEG_DisplayDigit(seven_seg_Config *config, uint8 digit) {
    int i = 0;
    const uint8 numbers[10][7] = {
        {1,1,1,1,1,1,0}, // 0
        {0,1,1,0,0,0,0}, // 1
        {1,1,0,1,1,0,1}, // 2
        {1,1,1,1,0,0,1}, // 3
        {0,1,1,0,0,1,1}, // 4
        {1,0,1,1,0,1,1}, // 5
        {1,0,1,1,1,1,1}, // 6
        {1,1,1,0,0,0,0}, // 7
        {1,1,1,1,1,1,1}, // 8
        {1,1,1,1,0,1,1}  // 9
    };
    digit %= 10;
    for(i = 0; i < 7; i++) {
        SEG_Write(config, &config->pins[i], numbers[digit][i]);
    }
}

void SEG_DisplayChar(seven_seg_Config *config, char character) {
    const uint8 patterns[][7] = {
        {1,0,1,1,0,1,1},  // 'S' 
        {1,0,0,0,1,1,1},  // 'F'
        {0,0,1,1,1,1,1}   // 'b'
    };
    
    uint8 index;
    switch(character) {
        case 'F': index = 1; break;
        case 'b': index = 2; break;
        case 'S':
        default: index = 0; break;
    }
    
    for(int i = 0; i < 7; i++) {
        SEG_Write(config, &config->pins[i], patterns[index][i]);
    }
}

void SEG_DisplayDot(seven_seg_Config *config, uint8 state) {
    SEG_Write(config, &config->pins[SEG_COUNT-1], state);
}

void SEG_Clear(seven_seg_Config *config) {
    for(int i = 0; i < 7; i++) {
        SEG_Write(config, &config->pins[i], GPIO_LOW);
    }
}