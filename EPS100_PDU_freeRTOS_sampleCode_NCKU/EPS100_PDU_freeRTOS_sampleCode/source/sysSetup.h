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
#include <adc128.h>
#include <msp430_adc12.h>
#include <msp430_clock.h>
#include <msp430_i2c.h>
#include <msp430_uart.h>
#include <taskSoh.h>
#include <pduUart.h>
#include <pduI2c.h>
#include <pduPowerDistributionControl.h>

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
// @brief set all unused gpio pins
// @param none
// @return none
// ****************************************************************************
void setUnusedPins
(
    void
);

#endif /* SYSSETUP_H_ */
