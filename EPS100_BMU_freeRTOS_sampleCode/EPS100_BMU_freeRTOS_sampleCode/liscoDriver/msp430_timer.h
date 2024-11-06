/**
 * ************************************************************************
 * 
 * @file msp430_timer.h
 * @brief This file contains functions of initializing/enabling timers.
 * @author bensh / Wayne Lee
 * @date 2024-08-13
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef SOURCE_MSP430_TIMER_H_
#define SOURCE_MSP430_TIMER_H_


// List of Includes
#include "source/global.h"


/**
 * ************************************************************************
 * @brief Enumerate the available timers
 * @author bensh
 * @date 2024-04-01
 * 
 * ************************************************************************
 * 
 * @todo Verify the timer list
 * 
 * ************************************************************************
 */
typedef enum MSP430_TIMERS {
    TA0,
    TA1,
    TA2,
    TA3,
    TA4,
    TB0,
} msp430_timer_list;


/**
 * ************************************************************************
 * @brief Enable a timer
 * @author bensh
 * @date 2024-04-01
 * 
 * ************************************************************************
 * 
 * @param[in] timer : the enumerator of msp430_timer_list.
 * 
 * @return none
 * 
 * @todo Only TA1 and TB0 are implemented. Implement the rest of the timers.
 * 
 * ************************************************************************
 */
void enable_timer(msp430_timer_list timer);


/**
 * ************************************************************************
 * @brief Initialize a timer
 * @author bensh
 * @date 2024-04-01
 * 
 * ************************************************************************
 * 
 * @param[in] timer : the enumerator of msp430_timer_list.
 * 
 * @return none
 * 
 * @todo Only TA1 and TB0 are implemented. Implement the rest of the timers.
 * 
 * ************************************************************************
 */
void init_timer(msp430_timer_list timer);

#endif 
