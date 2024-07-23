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

//*****************************************************************************
// See pcu_powerControl.h for details of how to use this function.
//*****************************************************************************
void powerConditioningInit
(
    void
)
{
    //  # Enable MPPT channels
    mpptEnable(MPPT_X_AXIS, ENABLE_MPPT);
    mpptEnable(MPPT_Y_AXIS, ENABLE_MPPT);
    mpptEnable(MPPT_Z_AXIS, ENABLE_MPPT);

    //  # Enable input channels
    powerInputSwitch(INPUT_X_AXIS, ENABLE_INPUT);
    powerInputSwitch(INPUT_Y_AXIS, ENABLE_INPUT);
    powerInputSwitch(INPUT_Z_AXIS, ENABLE_INPUT);

    //  # Enable output channels
    powerOutputSwitch(CN4_TO_PDU, ENABLE_OUTPUT);
    powerOutputSwitch(CN3_TO_EXT_DEVICE, DISABLE_OUTPUT);

    //  # Power Path Select
    powerPathSelect(SWITCH_TO_PANELS);
}

//*****************************************************************************
// See pcu_powerControl.h for details of how to use this function.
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
// See pcu_powerControl.h for details of how to use this function.
//*****************************************************************************
int powerInputSwitch
(
    uint8_t inputChannel,
    uint8_t switchState
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;

    switch(inputChannel)
    {
    case INPUT_X_AXIS:
        gpio_port = GPIO_PORT_P3;
        gpio_pin = GPIO_PIN5;
        break;
    case INPUT_Y_AXIS:
        gpio_port = GPIO_PORT_P3;
        gpio_pin = GPIO_PIN7;
        break;
    case INPUT_Z_AXIS:
        gpio_port = GPIO_PORT_P4;
        gpio_pin = GPIO_PIN5;
    default:
        break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(switchState)
    {
        case ENABLE_INPUT:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            break;
        case DISABLE_INPUT:
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            break;
        default:
            break;
    }
    return 0;
}


//*****************************************************************************
// See pcu_powerControl.h for details of how to use this function.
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
// See pcu_powerControl.h for details of how to use this function.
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

//*****************************************************************************
// See pcu_powerControl.h for details of how to use this function.
//*****************************************************************************
int powerSwitchControl
(
    uint8_t output_channel,
    uint8_t switch_state
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;
    switch(output_channel)
    {
        case BCR:
            gpio_port = GPIO_PORT_P6;
            gpio_pin = GPIO_PIN2;
            break;
        case BUS:
            gpio_port = GPIO_PORT_P6;
            gpio_pin = GPIO_PIN3;
            break;
        case VBUS_SELECT:
            gpio_port = GPIO_PORT_P2;
            gpio_pin = GPIO_PIN2;
            break;
        case SPX_MPPT:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN4;
            break;
        case SPX_BCR:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN5;
            break;
        case SPY_MPPT:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN6;
            break;
        case SPY_BCR:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN7;
            break;
        case SPZ_MPPT:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN4;
            break;
        case SPZ_BCR:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN5;
            break;
        default:
            break;
    }

    switch(switch_state)
    {
        case switchLOW:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            break;
        case switchHIGH:
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            break;
    }
    return 0;
}
