/**
 * ************************************************************************
 * 
 * @file msp430_timer.c
 * @brief This file contains the implement of operating adc12 in msp430fr5994.
 * @details For the use of functions, please see msp430_timer.h.
 * @author Wayne Lee
 * @date 2024-08-13
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


// List of Includes
#include "msp430_timer.h"


void enableTimer(msp430_timer_list timer)
{
    switch(timer) {
        case (TB0):
            TB0CCTL0 = CCIE;
            break;
        default:
            break;
    }
}

void timerInit(msp430_timer_list timer)
{
    switch(timer) {
        case (TB0):
            TB0CCR0 = 65535;
            TB0CTL = TBSSEL__SMCLK | MC__CONTINOUS; // SMCLK, continuous mode
            break;
        default:
            break;
    }
}
