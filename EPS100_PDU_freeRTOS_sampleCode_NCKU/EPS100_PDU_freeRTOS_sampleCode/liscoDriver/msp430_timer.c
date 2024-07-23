/*
 * msp430_timer.c
 *
 *  Created on: Apr 1, 2024
 *      Author: bensh
 */

#include <msp430_timer.h>

void enableTimer(uint8_t timer) {
    switch(timer) {
        case (TB0):
            TB0CCTL0 = CCIE;
            break;
        default:
            break;
    }
}

void timerInit
(
    uint8_t timer
)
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
