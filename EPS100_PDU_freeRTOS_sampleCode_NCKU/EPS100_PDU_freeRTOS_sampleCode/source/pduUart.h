/**
 * ************************************************************************
 * 
 * @file pduUart.h
 * @brief This file contains the UART port definition of the PDU firmware.
 * @author Wayne Lee
 * @date 2024-08-14 (Created: 2023-10-30)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef PDUUART_H_
#define PDUUART_H_


// List of Defines
/** UART port for CN60 */
#define CN60_A0_uart    A0_uart
/** UART port for CN58 (to BMU) */
#define CN58_A1_uart    A1_uart
/** UART port for CN41 (to PCU) */
#define CN41_A2_uart    A2_uart
/** UART port for CN59 (to PC, debug) */
#define CN59_A3_uart    A3_uart


#endif /* PDUUART_H_ */
