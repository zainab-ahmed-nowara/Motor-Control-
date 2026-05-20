#ifndef GPIO_DRIVER_H
#define GPIO_DRIVER_H
#include <xc.h>  
typedef unsigned char uint8;  
typedef unsigned int uint16;    

/* Direction */
#define GPIO_INPUT  1
#define GPIO_OUTPUT 0

/* Logic Levels */
#define GPIO_LOW  0
#define GPIO_HIGH 1

/* Port IDs */
#define PORTA_ID 0
#define PORTB_ID 1
#define PORTC_ID 2
#define PORTD_ID 3
#define PORTE_ID 4

typedef struct
{
    uint8 port;
    uint8 pin;
    uint8 direction;
    uint8 initial_state;
} GPIO_PinConfig;


#define TRISA_REG TRISA
#define TRISB_REG TRISB
#define TRISC_REG TRISC
#define TRISD_REG TRISD
#define TRISE_REG TRISE

#define PORTA_REG PORTA
#define PORTB_REG PORTB
#define PORTC_REG PORTC
#define PORTD_REG PORTD
#define PORTE_REG PORTE

// Function declarations
void GPIO_PinInit(GPIO_PinConfig *config);
void GPIO_WritePin(GPIO_PinConfig *config, uint8 value);
uint8 GPIO_ReadPin(GPIO_PinConfig *config);
void GPIO_TogglePin(GPIO_PinConfig *config);

#endif