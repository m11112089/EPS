/**
 * ************************************************************************
 * 
 * @file msp430_timer.c
 * @brief This file contains the implement of operating timer modules in
 *  msp430fr5994.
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


void enable_timer(msp430_timer_list timer)
{
    switch(timer) {
        case (TA0):
            // TA0 is used by the FreeRTOS kernel for the system tick
            // Do not implement anything here
            break;
        case (TA1):
            // Enable the interrupt for the timer A1 CCR0
            TA1CCTL0 = CCIE;
            break;
        case (TB0):
            // Enable the interrupt for the timer B0 CCR0
            TB0CCTL0 = CCIE;
            break;
        default:
            break;
    }
}



void init_timer(msp430_timer_list timer)
{
    switch(timer) {
        case (TA0):
            // TA0 is used by the FreeRTOS kernel for the system tick
            // Do not implement anything here
            break;
        case (TA1):
            TA1CTL = TBSSEL__ACLK | MC__UP | TBCLR;
            // Trigger Frequency = (ACLK about 40kHz) / 40000 = 1Hz
            TA1CCR0 = 40000;
            break;
        case (TB0):
            // Trigger Frequency = (ACLK about 40kHz) / 40000 = 1Hz
            TB0CTL = TBSSEL__ACLK | MC__UP | TBCLR;
            TB0CCR0 = 40000;
            break;
        default:
            break;
    }
}
