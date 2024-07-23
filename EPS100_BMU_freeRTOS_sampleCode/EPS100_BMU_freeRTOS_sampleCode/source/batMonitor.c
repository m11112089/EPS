/*
 * bmu_bq40z50.c
 *
 *  Created on: Sep 7, 2023
 *      Author: bensh
 */

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <batMonitor.h>

//*****************************************************************************
// See bmu_bq40z50.h for details of how to use this function.
//*****************************************************************************
void batMonitorInit
(
    uint8_t batMonitor
)
{
    switch(batMonitor)
    {
        case BAT_MONITOR_1:
            break;
        case BAT_MONITOR_2:
            break;
        case BAT_MONITOR_3:
            batMonitorEnable(BAT_MONITOR_3, MONITOR_ENABLE);
            break;
        default:
            break;
    }
}

//*****************************************************************************
// See bmu_bq40z50.h for details of how to use this function.
//*****************************************************************************
void batMonitorEnable
(
    uint8_t batMonitor,
    uint8_t enableState
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;

    switch(batMonitor)
    {
        case BAT_MONITOR_1:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN7;
            break;
        case BAT_MONITOR_2:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN7;
            break;
        case BAT_MONITOR_3:
            gpio_port = GPIO_PORT_P7;
            gpio_pin = GPIO_PIN5;
            break;
        default:
            break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(enableState)
    {
        case MONITOR_DISABLE:
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            break;
        case MONITOR_ENABLE:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            break;
        default:
            break;
    }
}

//*****************************************************************************
// See bmu_bq40z50.h for details of how to use this function.
//*****************************************************************************
void batMonitorRst
(
    uint8_t batMonitor
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;

    switch(batMonitor)
    {
        case BAT_MONITOR_1:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN7;
            break;
        case BAT_MONITOR_2:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN7;
            break;
        case BAT_MONITOR_3:
            gpio_port = GPIO_PORT_P7;
            gpio_pin = GPIO_PIN5;
            break;
        default:
            break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

}
