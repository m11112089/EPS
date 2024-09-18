/*
 * pcuUart.h
 *
 *  Created on: Oct 30, 2023
 *      Author: bensh
 */

#ifndef PCUUART_H_
#define PCUUART_H_

#include <msp430_uart.h>

//*****************************************************************************
// List of Defines
//*****************************************************************************
#define CN18_A0_uart    A0_uart
/** UART port for CN19 (to PC, debug) */
#define CN19_A1_uart    A1_uart
/** UART port for CN47 (TBD) */
#define CN47_A2_uart    A2_uart
/** UART port for CN48 (to PCU) */
#define CN48_A3_uart    A3_uart

#endif /* PCUUART_H_ */
