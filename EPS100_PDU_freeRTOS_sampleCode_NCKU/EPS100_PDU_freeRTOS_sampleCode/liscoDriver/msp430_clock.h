/**
 * ************************************************************************
 * 
 * @file msp430_clock.h
 * @brief This file contains functions of mantaining the clock in msp430fr5994.
 * @author bensh / Wayne Lee
 * @date 2024-08-12
 * 
 * ************************************************************************
 * @copyright Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef CLOCK_H_
#define CLOCK_H_


// List of Includes
#include "source/global.h"

/**
 * ************************************************************************
 * @brief Initialize the auxiliary clock frequency to 40 kHz
 * @details Initialize the auxiliary clock of MSP430FR5994 to 40k MHz.
 *  For more information, please check the MSP430FR5994 datasheet and it 
 *  sample codes.
 * @author Wayne Lee
 * @date 2024-10-25
 * 
 * ************************************************************************
 * 
 * @param[in] none
 * 
 * @return none
 * 
 * ************************************************************************
 */
void init_aclk_40k(void);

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


/**
 * ************************************************************************
 * @brief Initialize the clock frequency to 1 MHz
 * @details Initialize the clock of MSP430FR5994 to 1 MHz.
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
void initClockTo1MHz(void);

#endif 
