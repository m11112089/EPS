/*
 * batMonitor.c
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
void initBatMonitor
(
    uint8_t batMonitor
)
{
    batMonitorEnable(batMonitor, MONITOR_ENABLE);
}

//*****************************************************************************
// See bmu_bq40z50.h for details of how to use this function.
//*****************************************************************************
void rstBatMonitor(void) {
    //  # Set the following GPIO pins as output #  //
    GPIO_setAsOutputPin(GPIO_PORT_P3, GPIO_PIN7);  // BQ40z50 #1 RST
    //GPIO_setAsOutputPin(GPIO_PORT_P4, GPIO_PIN7);  // BQ40z50 #2 RST
    //GPIO_setAsOutputPin(GPIO_PORT_P7, GPIO_PIN5);  // BQ40z50 #3 RST

    //  # Turn ON battery monitors #  //
    batMonitorEnable(CN28_BQ40Z50_1, MONITOR_DISABLE);
    //batMonitorEnable(CN32_BQ40Z50_2, MONITOR_DISABLE);
    //batMonitorEnable(CN42_BQ40Z50_3, MONITOR_DISABLE);
}

//*****************************************************************************
// See bmu_bq40z50.h for details of how to use this function.
//*****************************************************************************
void batMonitorEnable
(
    uint8_t output_channel,
    uint8_t switch_state
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;
    switch(output_channel)
    {
        case CN28_BQ40Z50_1:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN7;
            break;
        case CN32_BQ40Z50_2:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN7;
            break;
        case CN42_BQ40Z50_3:
            gpio_port = GPIO_PORT_P7;
            gpio_pin = GPIO_PIN5;
            break;
        default:
            break;
    }

    switch(switch_state)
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


