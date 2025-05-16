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
#define CN60_A0_UART    A0_UART
/** UART port for CN58 (to BMU) */
#define CN58_A1_UART    A1_UART
/** UART port for CN41 (to PCU) */
#define CN41_A2_UART    A2_UART
/** UART port for CN59 (to PC, debug) */
#define CN59_A3_UART    A3_UART


#endif /* PDUUART_H_ */
