/**
 * ************************************************************************
 * 
 * @file msp430_clock.c
 * @brief This file contains the implement of initializing the msp430fr5994
 *  clock.
 * @details For the use of functions, please see msp430_clock.h.
 * @author bensh / Wayne Lee
 * @date 2024-08-12
 * 
 * ************************************************************************
 * @copyright Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */

// Lists of includes
#include <driverlib.h>
#include "msp430_clock.h"
#include "source/global.h"

void init_aclk_40k(void)
{
    // unlock CS registers
    CSCTL0_H = CSKEY_H;          

    // // set ACLK = LFXT; select LFXT as ACLK source
    // CSCTL4 &= ~LFXTOFF;             // enable LFXT
    // CSCTL4 &= ~LFXTBYPASS;          // enable LFXT bypass mode

    // // wait until LFXT stabilizes
    // do {
    //     CSCTL5 &= ~LFXTOFFG;        // clear LFXT fault flag
    //     SFRIFG1 &= ~OFIFG;          // clear oscillator fault flag
    // } while (SFRIFG1 & OFIFG);      // wait until LFXT fault flag is cleared

    // // set ACLK = LFXT
    // CSCTL2 |= SELA__LFXTCLK;

    // set ACLK = VLOCLK
    CSCTL2 |= SELA__VLOCLK;  // very low power clock

    // lock CS registers
    CSCTL0_H = 0;                   
}

void initClockTo16MHz(void)
{
    // Configure one FRAM waitstate as required by the device datasheet for MCLK
    // operation beyond 8MHz _before_ configuring the clock system.
    FRCTL0 = FRCTLPW | NWAITS_1;

    // Clock System Setup
    CSCTL0_H = CSKEY_H;                     // Unlock CS registers
    CSCTL1 = DCOFSEL_0;                     // Set DCO to 1MHz

    // Set SMCLK = MCLK = DCO, ACLK = LFXTCLK (VLOCLK if unavailable)
    CSCTL2 = SELA__LFXTCLK | SELS__DCOCLK | SELM__DCOCLK;

    // Per Device Errata set divider to 4 before changing frequency to
    // prevent out of spec operation from overshoot transient
    CSCTL3 = DIVA__4 | DIVS__4 | DIVM__4;   // Set all corresponding clk sources to divide by 4 for errata
    CSCTL1 = DCOFSEL_4 | DCORSEL;           // Set DCO to 16MHz

    // Delay by ~10us to let DCO settle. 60 cycles = 20 cycles buffer + (10us / (1/4MHz))
    __delay_cycles(60);
    CSCTL3 = DIVA__1 | DIVS__1 | DIVM__1;   // Set all dividers to 1 for 16MHz operation
    CSCTL0_H = 0;                           // Lock CS registers
}

void initClockTo1MHz(void)
{
    // Clock System Setup
    CSCTL0_H = CSKEY_H;                     // Unlock CS registers
    CSCTL1 = DCOFSEL_0;                     // Set DCO to 1 MHz
    CSCTL2 = SELM__DCOCLK | SELS__DCOCLK | SELA__VLOCLK;
    CSCTL3 = DIVA__1 | DIVS__1 | DIVM__1;   // Set all dividers to 1
    CSCTL4 = LFXTOFF | HFXTOFF;
    CSCTL0_H = 0;                           // Lock CS registers
}
