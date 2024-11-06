/**
 * ************************************************************************
 * 
 * @file sysSetup.h
 * @brief This file This file starts up the system with necessary 
 *  peripherals and necessary device configurations.
 * @details 
 * @author bensh, Wayne Lee
 * @date 2024-09-13
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */

#ifndef SYSTEM_H_
#define SYSTEM_H_


// List of Includes
#include "liscoDriver/msp430_clock.h"
#include "liscoDriver/msp430_timer.h"
#include "liscoDriver/msp430_uart.h"
#include "liscoDriver/msp430_i2c.h"
#include "source/batCharger.h"
#include "source/batMonitor.h"
#include "source/batHeater.h"

/**
 * ************************************************************************
 * @brief Start up the system.
 * @details This function will start up the system, including
 *  - stopping the watchdog timer (MSP430FR5994),
 *  - initializing the clock to 16 MHz,
 *  - initilizing the EPS operation mode to full mode,
 *  - initializing the UART for PDU-BMU communication,
 *  - initializing the UART for debugging information (if enabled),
 *  - initializing the I2C for BPU communication,
 *  - initializing the ADC for channels,
 *  - initializing the battery chargers,
 *  - initializing the battery monitors,
 *  - initializing the battery heaters, and 
 *  - pre-acquisition of the ADC data.
 *  The details of each function can be found in the respective files.
 * 
 * @author bensh Wayne Lee
 * @date 2023-10-17
 * 
 * ************************************************************************
 *
 * @param[in] none
 * 
 * @return none
 * 
 * ************************************************************************
 */
void sysSetup(void);


#endif /* SYSTEM_H_ */
