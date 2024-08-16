/**
 * ************************************************************************
 * 
 * @file sysSetup.h
 * @brief This file starts up the system and set up the unused pins.
 * @details This file contains functions of starting up the system and setting
 *  up the unused pins on MSP430FR5994.
 * @author Wayne Lee
 * @date 2024-08-15 (Created: 2023-10-17)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */

#ifndef SYSSETUP_H_
#define SYSSETUP_H_


// List of Includes
#include "source/global.h"
#include "source/taskSoh.h"
#include "source/pduUart.h"
#include "source/pduI2c.h"
#include "source/pduPowerDistributionControl.h"
#include "liscoDriver/msp430_adc12.h"
#include "liscoDriver/msp430_clock.h"
#include "liscoDriver/msp430_i2c.h"
#include "liscoDriver/msp430_uart.h"
#include "liscoDriver/adc128/adc128.h"


/**
 * ************************************************************************
 * @brief Start up the system.
 * @details This function will start up the system by stopping the watchdog
 *  timer, initializing the clock to 16 MHz, setting up the unused pins,
 *  enabling the always-on power outputs, disabling the switchable power
 *  outputs, and initializing the SOH packet. The details of each function
 *  can be found in the respective files.
 * @author Wayne Lee
 * @date 2023-10-17
 * 
 * ************************************************************************
 */
void sysSetup(void);


/**
 * ************************************************************************
 * @brief Set all unused gpio pins.
 * @author Wayne Lee
 * @date 2023-10-17
 * 
 * ************************************************************************
 * 
 * @param[in] none
 * 
 * @todo Please double check the unused pins and set them to the correct.
 * 
 * ************************************************************************
 */
void setUnusedPins(void);

#endif
