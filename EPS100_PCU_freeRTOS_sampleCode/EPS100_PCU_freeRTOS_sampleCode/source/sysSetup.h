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
#include "liscoDriver/msp430_clock.h"
#include "liscoDriver/msp430_timer.h"
#include "liscoDriver/msp430_uart.h"
#include "liscoDriver/msp430_i2c.h"
#include "source/powerSourceControl.h"
#include "source/global.h"
#include "source/adc.h"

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
