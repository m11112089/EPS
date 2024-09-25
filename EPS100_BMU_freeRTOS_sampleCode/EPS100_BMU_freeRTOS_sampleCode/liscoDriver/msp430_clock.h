/**
 * ************************************************************************
 * 
 * @file msp430_clock.h
 * @brief This file contains functions of mantaining the clock in msp430fr5994.
 * @author bensh / Wayne Lee
 * @date 2024-08-12 (Created: 2023-05-17)
 * 
 * ************************************************************************
 * @copyright Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef MSP430_CLOCK_H_
#define MSP430_CLOCK_H_

// List of Includes
#include "source/global.h"


/**
 * ************************************************************************
 * @brief Initialize the clock frequency to 16 MHz
 * @details Initialize the clock of MSP430FR5994 to 16 MHz.
 *  For more information, please check the MSP430FR5994 datasheet and it 
 *  sample codes.
 * @author bensh
 * @date 2023-07-23
 * 
 * ************************************************************************
 * 
 * @param[in] none
 * 
 * @return none
 * 
 * ************************************************************************
 */
void initClockTo16MHz(void);


#endif
