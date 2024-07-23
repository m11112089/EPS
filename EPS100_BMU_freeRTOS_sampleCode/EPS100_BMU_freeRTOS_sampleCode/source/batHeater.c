/*
 * batHeater.c
 *
 *  Created on: Dec 19, 2023
 *      Author: bensh
 */

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <batHeater.h>

//*****************************************************************************
// See batHeater.h for details of how to use this function.
//*****************************************************************************
uint8_t enableBatHeater
(
    uint8_t batPack,
    uint8_t heaterStatus
)
{
    uint8_t result;

    uint8_t gpio_port;
    uint8_t gpio_pin;

    switch(batPack) {
        case PACK_1:
            gpio_port = GPIO_PORT_P8;
            gpio_pin = GPIO_PIN1;
            break;
        case PACK_2:
            gpio_port = GPIO_PORT_P8;
            gpio_pin = GPIO_PIN2;
            break;
        case PACK_3:
            gpio_port = GPIO_PORT_P8;
            gpio_pin = GPIO_PIN3;
            break;
        default:
            break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(heaterStatus) {
        case TURN_ON_HEATER:
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            result = SUCCESSFUL;
            break;
        case TURN_OFF_HEATER:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            result = SUCCESSFUL;
            break;
        case AUTO_HEATER:
            // TBD
            break;
        default:
            result = FAILED;
            break;
    }

    return result;
}

//*****************************************************************************
// See batHeater.h for details of how to use this function.
//*****************************************************************************
uint8_t heaterController
(
    uint8_t batPack,
    uint8_t* batTemp1[2],
    uint8_t* batTemp2[2]
)
{
    // TBD
    return 0;
}
