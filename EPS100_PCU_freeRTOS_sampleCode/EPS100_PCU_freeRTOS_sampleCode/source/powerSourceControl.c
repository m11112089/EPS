/*
 * pcu_powerControl.c
 *
 *  Created on: Jul 19, 2023
 *      Author: bensh
 */

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <powerSourceControl.h>

extern configData_t pcuConfig;


//*****************************************************************************
// See powerSourceControl.h for details of how to use this function.
//*****************************************************************************
int mpptEnable
(
    uint8_t mpptChannel,
    uint8_t switchState
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;

    switch(mpptChannel)
    {
        case MPPT_X_AXIS:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN4;
            break;
        case MPPT_Y_AXIS:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN6;
            break;
        case MPPT_Z_AXIS:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN4;
        default:
            break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(switchState)
    {
        case ENABLE_MPPT:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            break;
        case DISABLE_MPPT:
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            break;
        default:
            break;
    }
    return 0;
}

//*****************************************************************************
// See powerSourceControl.h for details of how to use this function.
//*****************************************************************************
int powerInputSwitch
(
    uint8_t inputChannel,
    uint8_t switchState
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;

    // bit offset
    uint8_t shift = 0;

    switch(inputChannel)
    {
    case INPUT_X_AXIS:
        gpio_port = GPIO_PORT_P3;
        gpio_pin = GPIO_PIN5;
        shift = 6;
        break;
    case INPUT_Y_AXIS:
        gpio_port = GPIO_PORT_P3;
        gpio_pin = GPIO_PIN7;
        shift = 4;
        break;
    case INPUT_Z_AXIS:
        gpio_port = GPIO_PORT_P4;
        gpio_pin = GPIO_PIN5;
        shift = 2;
    default:
        break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(switchState)
    {
        case ENABLE_INPUT:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            pcuConfig.input_Channels_Msb &=~(0b11 << shift);
            pcuConfig.input_Channels_Msb |= (0b10 << shift);
            break;
        case DISABLE_INPUT:
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            pcuConfig.input_Channels_Msb &=~(0b11 << shift);
            pcuConfig.input_Channels_Msb |= (0b01 << shift);
            break;
        default:
            break;
    }
    return 0;
}


//*****************************************************************************
// See powerSourceControl.h for details of how to use this function.
//*****************************************************************************
int powerPathSelect
(
    uint8_t pathSelect
)
{
    uint8_t gpio_port = GPIO_PORT_P2;
    uint8_t gpio_pin = GPIO_PIN2;

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(pathSelect)
    {
        case SWITCH_TO_PANELS:
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            break;
        case SWITCH_TO_BATTERIES:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            break;
        default:
            break;
    }
    return 0;
}

//*****************************************************************************
// See powerSourceControl.h for details of how to use this function.
//*****************************************************************************
int powerOutputSwitch
(
    uint8_t outputChannel,
    uint8_t switchState
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;

    switch(outputChannel)
    {
    case CN3_TO_EXT_DEVICE:
        gpio_port = GPIO_PORT_P6;
        gpio_pin = GPIO_PIN2;
        break;
    case CN4_TO_PDU:
        gpio_port = GPIO_PORT_P6;
        gpio_pin = GPIO_PIN3;
        break;
    default:
        break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(switchState)
    {
        case ENABLE_OUTPUT:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            break;
        case DISABLE_OUTPUT:
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            break;
        default:
            break;
    }
    return 0;
}
