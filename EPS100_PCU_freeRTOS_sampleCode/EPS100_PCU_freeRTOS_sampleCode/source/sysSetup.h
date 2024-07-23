/*
 * sysSetup.h
 *
 *  Created on: Oct 17, 2023
 *      Author: bensh
 */

#ifndef SYSSETUP_H_
#define SYSSETUP_H_

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <global.h>
#include <msp430_uart.h>
#include <powerSourceControl.h>
#include <adc.h>
#include <msp430_clock.h>
#include <msp430_i2c.h>

// ****************************************************************************
// @brief Perform all the required initialization steps.
// @param none
// @return none
// ****************************************************************************
void sysSetup
(
    void
);

// ****************************************************************************
// @brief Set all unused pins as output and low. This will reduce the MCU power
//  consumption.
// @param none
// @return none
// ****************************************************************************
void setUnusedPins
(
    void
);

#endif /* SYSSETUP_H_ */
