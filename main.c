#include "GPIO_driver.h"
#include "seven_seg_driver.h"
#include "motor_driver.h"
#include "battery_indicator.h"
#include "switches_driver.h"

// System configuration constants
#define REFRESH_INTERVAL_COUNT  20  // 

static Motor_Config            my_motor;
static BatteryIndicator_Config battery_indicator;
static Switch_Config           sw_forward, sw_backward, sw_stop;
static seven_seg_Config        seg_single; 

// --- Dual 7-Segment Configuration ---
static seven_seg_Config        seg_dual;       // Single object managing PORTB for the dual display
static GPIO_PinConfig          seg_left_en;    // Enable pin for the Left display D7
static GPIO_PinConfig          seg_right_en;   // Enable pin for the Right display D6

// Global variables to store the processed digits for the multiplexing loop
static uint8 global_voltage_left_digit = 0;
static uint8 global_voltage_right_digit = 0;

void HW_Init(void);
void Init_ADC(void);
uint16 Read_Battery_Voltage(void);
void Update_Voltage_Values(uint16 adc_value); 
void Display_Multiplex_Dual_Seg(void);        
void Delay_ms(unsigned int ms);

void Delay_ms(unsigned int ms) {
    unsigned int i, j;
    for(i = 0; i < ms; i++) {
        for(j = 0; j < 100; j++);
    }
}

void Init_ADC(void) {
    ADCON1 = 0x8E;  // Right justified, AN0 analog input, rest digital
    ADCON0 = 0x41;  // Clock Fosc/8, Channel 0, ADC ON
    Delay_ms(10);   
}

uint16 Read_Battery_Voltage(void) {
    GO_DONE = 1;    // Start conversion
    while(GO_DONE); // Wait for conversion to complete
    return (uint16)((ADRESH << 8) | ADRESL); 
}


void Update_Voltage_Values(uint16 adc_value) {
    uint8 voltage_x10 = (uint8)((adc_value * 50UL) / 1023);
    global_voltage_left_digit  = voltage_x10 / 10;  
    global_voltage_right_digit = voltage_x10 % 10;  
}


void Display_Multiplex_Dual_Seg(void) {
   
    GPIO_WritePin(&seg_right_en, GPIO_LOW);        // Turn OFF right display (D6 = 0) to prevent ghosting
    SEG_DisplayDigit(&seg_dual, global_voltage_left_digit); // Send segments data to B7-B1
    SEG_DisplayDot(&seg_dual, GPIO_HIGH);          // Turn ON Decimal Point on B0
    GPIO_WritePin(&seg_left_en, GPIO_HIGH);        // Turn ON left display (D7 = 1)
    Delay_ms(5);                                   // Short display window
    
   
    GPIO_WritePin(&seg_left_en, GPIO_LOW);         // Turn OFF left display (D7 = 0)
    SEG_DisplayDigit(&seg_dual, global_voltage_right_digit); // Send segments data to B7-B1
    SEG_DisplayDot(&seg_dual, GPIO_LOW);           // Turn OFF Decimal Point on B0
    GPIO_WritePin(&seg_right_en, GPIO_HIGH);       // Turn ON right display (D6 = 1)
    Delay_ms(5);                                   // Short display window
}

void HW_Init(void) {
    int i;

    // Initialize switches (Port A, pins 5, 6, 7)
    sw_forward.switch_pin.port = PORTA_ID; sw_forward.switch_pin.pin = 5; sw_forward.switch_pin.direction = GPIO_INPUT; sw_forward.switch_pin.initial_state = GPIO_LOW;
    sw_backward.switch_pin.port = PORTA_ID; sw_backward.switch_pin.pin = 6; sw_backward.switch_pin.direction = GPIO_INPUT; sw_backward.switch_pin.initial_state = GPIO_LOW;
    sw_stop.switch_pin.port = PORTA_ID; sw_stop.switch_pin.pin = 7; sw_stop.switch_pin.direction = GPIO_INPUT; sw_stop.switch_pin.initial_state = GPIO_LOW;
    Switch_Init(&sw_forward); Switch_Init(&sw_backward); Switch_Init(&sw_stop);

    // Initialize motor driver (Port C, pins 0, 1, 2)
    my_motor.enable_pin.port = PORTC_ID; my_motor.enable_pin.pin = 0; my_motor.enable_pin.direction = GPIO_OUTPUT; my_motor.enable_pin.initial_state = GPIO_LOW;
    my_motor.in1_pin.port    = PORTC_ID; my_motor.in1_pin.pin    = 1; my_motor.in1_pin.direction    = GPIO_OUTPUT; my_motor.in1_pin.initial_state    = GPIO_LOW;
    my_motor.in2_pin.port    = PORTC_ID; my_motor.in2_pin.pin    = 2; my_motor.in2_pin.direction    = GPIO_OUTPUT; my_motor.in2_pin.initial_state    = GPIO_LOW;
    Motor_Init(&my_motor);

    // Initialize battery indicator LEDs (Port A, pins 1, 2, 3, 4)
    battery_indicator.leds[0].port = PORTA_ID; battery_indicator.leds[0].pin = 1; battery_indicator.leds[0].direction = GPIO_OUTPUT; battery_indicator.leds[0].initial_state = GPIO_LOW;
    battery_indicator.leds[1].port = PORTA_ID; battery_indicator.leds[1].pin = 2; battery_indicator.leds[1].direction = GPIO_OUTPUT; battery_indicator.leds[1].initial_state = GPIO_LOW;
    battery_indicator.leds[2].port = PORTA_ID; battery_indicator.leds[2].pin = 3; battery_indicator.leds[2].direction = GPIO_OUTPUT; battery_indicator.leds[2].initial_state = GPIO_LOW;
    battery_indicator.leds[3].port = PORTA_ID; battery_indicator.leds[3].pin = 4; battery_indicator.leds[3].direction = GPIO_OUTPUT; battery_indicator.leds[3].initial_state = GPIO_LOW;
    BatteryIndicator_Init(&battery_indicator);

    // Initialize single 7-segment status display (Distributed across Port C and D)
    seg_single.type = SEG_COMMON_CATHODE;
    seg_single.pins[0].port = PORTD_ID; seg_single.pins[0].pin = 4; seg_single.pins[0].direction = GPIO_OUTPUT; seg_single.pins[0].initial_state = GPIO_LOW;
    seg_single.pins[1].port = PORTC_ID; seg_single.pins[1].pin = 7; seg_single.pins[1].direction = GPIO_OUTPUT; seg_single.pins[1].initial_state = GPIO_LOW;
    seg_single.pins[2].port = PORTC_ID; seg_single.pins[2].pin = 6; seg_single.pins[2].direction = GPIO_OUTPUT; seg_single.pins[2].initial_state = GPIO_LOW;
    seg_single.pins[3].port = PORTC_ID; seg_single.pins[3].pin = 5; seg_single.pins[3].direction = GPIO_OUTPUT; seg_single.pins[3].initial_state = GPIO_LOW;
    seg_single.pins[4].port = PORTC_ID; seg_single.pins[4].pin = 4; seg_single.pins[4].direction = GPIO_OUTPUT; seg_single.pins[4].initial_state = GPIO_LOW;
    seg_single.pins[5].port = PORTD_ID; seg_single.pins[5].pin = 3; seg_single.pins[5].direction = GPIO_OUTPUT; seg_single.pins[5].initial_state = GPIO_LOW;
    seg_single.pins[6].port = PORTD_ID; seg_single.pins[6].pin = 2; seg_single.pins[6].direction = GPIO_OUTPUT; seg_single.pins[6].initial_state = GPIO_LOW;
    seven_seg_Init(&seg_single);

    // --- Initialize Dual 7-Segment Shared Port (PORTB) ---
    seg_dual.type = SEG_COMMON_CATHODE;
    
    // Map segments (a-g) descending from B7 down to B1
    for(i = 0; i < 7; i++) {
        seg_dual.pins[i].port          = PORTB_ID;
        seg_dual.pins[i].pin           = (uint8)(7 - i); 
        seg_dual.pins[i].direction     = GPIO_OUTPUT;
        seg_dual.pins[i].initial_state = GPIO_LOW;
    }
    
    // Map Decimal Point (DP) exclusively to pin B0
    seg_dual.pins[7].port          = PORTB_ID;
    seg_dual.pins[7].pin           = 0;              
    seg_dual.pins[7].direction     = GPIO_OUTPUT;
    seg_dual.pins[7].initial_state = GPIO_LOW;
    seven_seg_Init(&seg_dual);

    // Configure display enable pins on D7 and D6
    seg_left_en.port  = PORTD_ID; seg_left_en.pin  = 7; seg_left_en.direction  = GPIO_OUTPUT; seg_left_en.initial_state  = GPIO_LOW; // Tens display on D7
    seg_right_en.port = PORTD_ID; seg_right_en.pin = 6; seg_right_en.direction = GPIO_OUTPUT; seg_right_en.initial_state = GPIO_LOW; // Ones display on D6
    
    GPIO_PinInit(&seg_left_en);
    GPIO_PinInit(&seg_right_en);
}

void main() {
    uint16 timer_counter = 0;
    uint16 battery_adc   = 0;
    uint8  battery_level = 0;

    HW_Init();   
    Init_ADC();  

    SEG_DisplayChar(&seg_single, 'S'); 
    
    // Initial hardware acquisition at boot up
    battery_adc   = Read_Battery_Voltage();
    battery_level = BatteryIndicator_MapADCToLevel(&battery_indicator, battery_adc);
    BatteryIndicator_SetLevel(&battery_indicator, battery_level);
    Update_Voltage_Values(battery_adc);

    while(1) {
        // --- Input Processing & Motor State Management ---
        if(Switch_IsRisingEdge(&sw_forward)) {
            Motor_SetDirection(&my_motor, MOTOR_FORWARD);
            SEG_DisplayChar(&seg_single, 'F');
        }
        else if(Switch_IsRisingEdge(&sw_backward)) {
            Motor_SetDirection(&my_motor, MOTOR_BACKWARD);
            SEG_DisplayChar(&seg_single, 'b');
        }
        else if(Switch_IsRisingEdge(&sw_stop)) {
            Motor_Stop(&my_motor);
            SEG_DisplayChar(&seg_single, 'S');
        }

        // Maintain edge-detection tracking states up to date
        Switch_Update(&sw_forward);
        Switch_Update(&sw_backward);
        Switch_Update(&sw_stop);

        // --- Non-blocking Style Periodic Battery Monitoring ---
        if(++timer_counter >= REFRESH_INTERVAL_COUNT) {
            timer_counter = 0;
            
            battery_adc   = Read_Battery_Voltage();
            battery_level = BatteryIndicator_MapADCToLevel(&battery_indicator, battery_adc);
            
            BatteryIndicator_SetLevel(&battery_indicator, battery_level);
            Update_Voltage_Values(battery_adc); // Updates values in memory safely without delays
        }
        
        // Continuous invocation of multiplexing loop (handles system display timing)
        Display_Multiplex_Dual_Seg(); 
    }
}