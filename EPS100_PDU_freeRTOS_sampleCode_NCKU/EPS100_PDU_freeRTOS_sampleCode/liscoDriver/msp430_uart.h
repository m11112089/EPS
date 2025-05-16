/**
 * *****************************************************************************
 * 
 * @file msp430_uart.h
 * @brief Driver for UART module
 * @details This module is used to initialize the UART module and send/receive 
 *  data. 
 * @author Wayne Lee
 * @date 2025-05-12
 * @version 0.1
 * 
 * *****************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * *****************************************************************************
 */

#ifndef MSP430_UART_H_
#define MSP430_UART_H_

/* Standard include */
#include "source/global.h"
#include "source/pduUart.h"

/* TI Driverlib include */
#include "tiDriver/eusci_a_uart.h"


/* UART alias name */
typedef enum UART_ADDRESS {
    A0_UART = 0,
    A1_UART = 1,
    A2_UART = 2,
    A3_UART = 3,
} uart_BaseAddress_t;


/**
 * *****************************************************************************
 * @brief UART initialization function
 * @details This function initializes the UART module with the specified parameters.
 *  The speicified parameters are configurable in the EUSCI_A_UART_initParam
 *  structure. Please refer to the EUSCI_A_UART_initParam structure for more details.
 *  Please feel free to modify the parameters in msp430_uart.c file to change the
 *  desired UART settings.
 * @author Wayne Lee
 * @date 2025-05-13
 * 
 * *****************************************************************************
 * 
 * 
 * *****************************************************************************
 */
void uart_init(uart_BaseAddress_t uartBaseAddress);


/**
 * *****************************************************************************
 * @brief send string via UART console port (debugging purpose)
 * @details This function sends a string via the UART console port by MCU.
 *  This function is not recommended for production use, as it is not efficient.
 *  Please use UART + DMA for production use.
 * @author Wayne Lee
 * @date 2025-05-13
 * 
 * *****************************************************************************
 * 
 * @param[in] str: The pointer to the string to be sent.
 * @param[in] max_length: The maximum length of the string to be sent. 0 means 
 *  automatically detect the end of the string '\0'.
 * 
 * @return status
 * 
 * @todo legacy code, need to be optimized
 * 
 * *****************************************************************************
 */
int uart_send_str
(
    const char *str,
    size_t max_length
);


/**
 * *****************************************************************************
 * @brief send data via UART console port
 * @details This function sends data to the specified UART console port.
 * @author Wayne Lee
 * @date 2025-05-13
 * 
 * *****************************************************************************
 * 
 * @todo legacy code, need to be optimized
 * 
 * *****************************************************************************
 */
void uartTransmitData
(
    uint16_t baseAddress,
    uint8_t *buf,
    uint8_t size
);



#endif
