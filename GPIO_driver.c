#include "GPIO_driver.h"

void GPIO_PinInit(GPIO_PinConfig *config)
{
    volatile unsigned char *tris;
    volatile unsigned char *port;

    switch(config->port) {
        case PORTA_ID: tris = &TRISA_REG; port = &PORTA_REG; break;
        case PORTB_ID: tris = &TRISB_REG; port = &PORTB_REG; break;
        case PORTC_ID: tris = &TRISC_REG; port = &PORTC_REG; break;
        case PORTD_ID: tris = &TRISD_REG; port = &PORTD_REG; break;
        case PORTE_ID: tris = &TRISE_REG; port = &PORTE_REG; break;
        default: return;
    }

    if (config->direction == GPIO_INPUT)
    {
        *tris |= (1 << config->pin);
    }
    else
    {
        *tris &= ~(1 << config->pin);
        if (config->initial_state == GPIO_LOW)
        {
            *port &= ~(1 << config->pin);
        }
        else
        {
            *port |= (1 << config->pin);
        }
    }
}

void GPIO_WritePin(GPIO_PinConfig *config, uint8 value)
{
    volatile unsigned char *port;

    switch(config->port) {
        case PORTA_ID: port = &PORTA_REG; break;
        case PORTB_ID: port = &PORTB_REG; break;
        case PORTC_ID: port = &PORTC_REG; break;
        case PORTD_ID: port = &PORTD_REG; break;
        case PORTE_ID: port = &PORTE_REG; break;
        default: return;
    }

    if (value == GPIO_HIGH)
    {
        *port |= (1 << config->pin);
    }
    else
    {
        *port &= ~(1 << config->pin);
    }
}

uint8 GPIO_ReadPin(GPIO_PinConfig *config)
{
    volatile unsigned char *port;

    switch(config->port) {
        case PORTA_ID: port = &PORTA_REG; break;
        case PORTB_ID: port = &PORTB_REG; break;
        case PORTC_ID: port = &PORTC_REG; break;
        case PORTD_ID: port = &PORTD_REG; break;
        case PORTE_ID: port = &PORTE_REG; break;
        default: return 0;
    }

    return ((*port >> config->pin) & 1);
}

void GPIO_TogglePin(GPIO_PinConfig *config)
{
    volatile unsigned char *port;

    switch(config->port) {
        case PORTA_ID: port = &PORTA_REG; break;
        case PORTB_ID: port = &PORTB_REG; break;
        case PORTC_ID: port = &PORTC_REG; break;
        case PORTD_ID: port = &PORTD_REG; break;
        case PORTE_ID: port = &PORTE_REG; break;
        default: return;
    }

    *port ^= (1 << config->pin);
}
