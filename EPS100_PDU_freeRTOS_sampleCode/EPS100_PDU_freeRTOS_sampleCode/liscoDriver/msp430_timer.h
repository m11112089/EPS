/*
 * msp430_timer.h
 *
 *  Created on: Apr 1, 2024
 *      Author: bensh
 */

#ifndef SOURCE_MSP430_TIMER_H_
#define SOURCE_MSP430_TIMER_H_

#include <global.h>

typedef enum {
    TA0,
    TA1,
    TA2,
    TA3,
    TA4,
    TB0,
} msp430_timer_list;

void enableTimer(uint8_t timer);

void timerInit(uint8_t timer);

#endif /* SOURCE_MSP430_TIMER_H_ */
