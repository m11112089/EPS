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
#include <interfaceUart.h>
#include <interfaceI2c.h>
#include <clock.h>
#include <powerSourceControl.h>
#include <adc.h>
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
// @brief Perform all the required initialization steps.
// @param none
// @return none
// ****************************************************************************
int _system_pre_init
(
    void
);

// ****************************************************************************
// @brief Set all unused pins as output and low. This will reduce the MCU power
// consumption.
// @param none
// @return none
// ****************************************************************************
void setUnusedPins
(
    void
);

#endif /* SYSSETUP_H_ */
