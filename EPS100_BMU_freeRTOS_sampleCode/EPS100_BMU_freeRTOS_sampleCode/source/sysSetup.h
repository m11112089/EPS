/*
 * system.h
 *
 *  Created on: Aug 2, 2023
 *      Author: bensh
 */

#ifndef SYSTEM_H_
#define SYSTEM_H_

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <batCharger.h>
#include <batMonitor.h>
#include <clock.h>
#include <msp430_uart.h>
#include <msp430_i2c.h>
#include <batHeater.h>

// ****************************************************************************
// sysSetup
// @brief This function performs the board initialization. This includes:
// clock, I/O interfaces, adc, charger, monitor, heater.
// @param none
// @return none
// ****************************************************************************
void sysSetup
(
    void
);

#endif /* SYSTEM_H_ */
