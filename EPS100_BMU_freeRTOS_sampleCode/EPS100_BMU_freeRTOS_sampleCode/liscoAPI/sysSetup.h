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
#include <adc12.h>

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

#endif /* SYSSETUP_H_ */
