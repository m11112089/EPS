/*
 * pduPowerDistributionControl.c
 *
 *  Created on: Jul 19, 2023
 *      Author: bensh
 */

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <pduPowerDistributionControl.h>

//*****************************************************************************
// See lpdu_powerOutput.h for details of how to use this function.
//*****************************************************************************
int enableSwitchableOutput
(
    uint8_t outputChannel,
    uint8_t switchState
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;
    switch(outputChannel)
    {
        case CN30_3V3SW1:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN4;
            break;
        case CN30_3V3SW2:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN5;
            break;
        case CN30_3V3SW3:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN6;
            break;
        case CN37_3V3SW4:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN7;
            break;
        case CN30_5VSW1:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN4;
            break;
        case CN30_5VSW2:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN5;
            break;
        case CN30_5VSW3:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN6;
            break;
        case CN38_5VSW4:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN7;
            break;
        case CN33_12VSW1:
            gpio_port = GPIO_PORT_P8;
            gpio_pin = GPIO_PIN2;
            break;
        case CN35_12VSW2:
            gpio_port = GPIO_PORT_P8;
            gpio_pin = GPIO_PIN3;
            break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(switchState)
    {
        case SWITCH_ON:
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            /*wait_ms(10);
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            wait_ms(100);
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            wait_ms(100);
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            wait_ms(100);
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);*/
            break;
        case SWITCH_OFF:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            break;
    }
    return 0;
}

//*****************************************************************************
// See lpdu_powerOutput.h for details of how to use this function.
//*****************************************************************************
int enableAlwaysonOutput
(
    uint8_t outputChannel,
    uint8_t switchState
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;
    switch(outputChannel)
    {
        case CN26_VBAT:
            gpio_port = GPIO_PORT_P6;
            gpio_pin = GPIO_PIN2;
            break;
        case CN31_VBAT:
            gpio_port = GPIO_PORT_P6;
            gpio_pin = GPIO_PIN3;
            break;
        case CN33CN35_12V:
            gpio_port = GPIO_PORT_P8;
            gpio_pin = GPIO_PIN1;
            break;
        case CN39_3V3:
            gpio_port = GPIO_PORT_P5;
            gpio_pin = GPIO_PIN2;
            break;
        case CN31_3V3:
            gpio_port = GPIO_PORT_P5;
            gpio_pin = GPIO_PIN3;
            break;
        case CN36_5V:
            gpio_port = GPIO_PORT_P5;
            gpio_pin = GPIO_PIN6;
            break;
        case CN31_5V:
            gpio_port = GPIO_PORT_P5;
            gpio_pin = GPIO_PIN7;
            break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(switchState)
    {
        case SWITCH_ON:
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            /*wait_ms(10);
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            wait_ms(100);
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            wait_ms(100);
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            wait_ms(100);
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);*/
            break;
        case SWITCH_OFF:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            break;
    }
    return 0;
}

