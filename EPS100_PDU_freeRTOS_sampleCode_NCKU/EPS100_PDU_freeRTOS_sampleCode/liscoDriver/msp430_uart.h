/**
 * ************************************************************************
 * 
 * @file msp430_uart.h
 * @brief Tihs file contains functions of controlling the UART interface in
 *  msp430fr5994.
 * @author Wayne Lee
 * @date 2024-08-13
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef INTERFACEUART_H_
#define INTERFACEUART_H_


// List of Includes
#include "source/global.h"

#define BMU_ANAL_HK_BUFFER_SIZE 65
extern uint8_t RX_DMA_BUFFER[BMU_ANAL_HK_BUFFER_SIZE];
#define BMU_SOH_STATUS_BUFFER_SIZE 8
//extern uint8_t RX_DMA_BUFFER1[BMU_ANAL_HK_BUFFER_SIZE];


/**
 * ************************************************************************
 * @brief Enumerate the DMA channels
 * @details 
 * @author Wayne Lee
 * @date 2024-10-29
 * 
 * ************************************************************************
 */
typedef enum DMA_T {
    DMA0,
    DMA1,
} dma_t;


/**
 * ************************************************************************
 * @brief Enumerate the results of UART operations
 * @author bensh
 * @date 2023-07-20
 * 
 * ************************************************************************
 */
typedef enum UART_RESULT{
    /** Fail */
    FAIL = 0,
    /** Success */
    SUCCESS = 1,
} uart_result_t;


/**
 * ************************************************************************
 * @brief Enumerate the available UART ports
 * @author bensh
 * @date 2023-07-20
 * 
 * ************************************************************************
 * 
 * @todo Complete the documentation
 * 
 * ************************************************************************
 */
typedef enum UART_ADDRESS {
    /** TBD */
    A0_uart = 0,
    /** TBD */
    A1_uart = 1,
    /** TBD */
    A2_uart = 2,
    /** TBD */
    A3_uart = 3,
} uart_Base_Address_t;


/**
 * ************************************************************************
 * @brief Enumerate the available UART baudrate speeds
 * @details For baudrate calculation, use the following link
 *  https://software-dl.ti.com/msp430/msp430_public_sw/mcu/msp430/MSP430BaudRateConverter/index.html
 * @author bensh
 * @date 2023-07-20
 * 
 * ************************************************************************
 */
typedef enum UART_BAUDRATE_SPEED{
    /** 9600 baudrate */
    BAUDRATE_9600 = 0,
    /** 19200 baudrate */
    BAUDRATE_19200 = 1,
    /** 38400 baudrate */
    BAUDRATE_38400 = 2,
    /** 57600 baudrate */
    BAUDRATE_57600 = 3,
    /** 115200 baudrate */
    BAUDRATE_115200 = 4,
} uart_Baudrate_Value_t;


/**
 * ************************************************************************
 * @brief Enumerate the parity of the UART communication
 * @author bensh
 * @date 2023-07-20
 * 
 * ************************************************************************
 */
typedef enum UART_PARITY_MODE {
    /** No parity */
    NO_PARITY = 0,
    /** Odd parity */
    ODD_PARITY = 1,
    /** Even parity */
    EVEN_PARITY = 2,
} uart_parity_mode_t;


/**
 * ************************************************************************
 * @brief Enumerate the stop bit(s) of the UART communication
 * @author bensh
 * @date 2023-07-20
 * 
 * ************************************************************************
 */
typedef enum UART_STOP_BITS {
    /** One stop bit */
    ONE_STOP_BIT = 0,
    /** Two stop bits */
    TWO_STOP_BITS = 1,
} uart_stop_bits_t;


/**
 * ************************************************************************
 * @brief Initialize the UART interface
 * @details This function initializes the target UART interface, including
 *  the settings of baudrate speed, parity mode, and number of stop bits. 
 * @author bensh
 * @date 2023-07-20
 * 
 * ************************************************************************
 * 
 * @param[in] uartBaseAddress : uart address
 * @param[in] uartBaudrate : baudrate speed
 * @param[in] uartParity : parity mode
 * @param[in] uartNumberStopBits : number of stop bits
 * 
 * @return SUCCESS on success; otherwise, FAIL (uart_result_t)
 * 
 * ************************************************************************
 */
uart_result_t uartInit(
    uart_Base_Address_t uartBaseAddress, // original: uint8_t
    uart_Baudrate_Value_t uartBaudrate, // original: uint8_t
    uart_parity_mode_t uartParity, // original: uint8_t
    uart_stop_bits_t uartNumberStopBits // original: uint8_t
);


/**
 * ************************************************************************
 * @brief Send out a string via the defined UART port
 * @author Wayne Lee
 * @date 2023-07-20
 * 
 * ************************************************************************
 * 
 * @param[in] str : the pointer of the character array (string) to be printed
 
 * @return SUCCESS on success; otherwise, FAIL (uart_result_t)
 * 
 * ************************************************************************
 */
uart_result_t uart_send_str(const char *str, size_t max_length);


/**
 * ************************************************************************
 * @brief Transmit an array through the target UART interface.
 * @author bensh
 * @date 2023-07-20
 * 
 * @note vTaskDelay(50) occurs in the function.
 * 
 * ************************************************************************
 * 
 * @param[in] uartBaseAddress : uart address
 * @param[in] buf : the pointer of the data array to be transmitted
 * @param[in] size : the size of the data array (bytes)
 * 
 * @return none
 * 
 * ************************************************************************
 */
void uartTransmitData(
    uart_Base_Address_t baseAddress, // original: uint16_t
    uint8_t *buf,
    uint8_t size
);


/**
 * ************************************************************************
 * @brief Receive an array through the target UART interface.
 * @author bensh
 * @date 2023-07-20
 * 
 * ************************************************************************
 * 
 * @param[in] buf : TBD
 * @param[in] size : the size of the data array (bytes)
 * 
 * @return TBD
 * 
 * @todo The functions is not implemented yet.
 * 
 * ************************************************************************
 */
uint8_t uartReceiveData(
    uint8_t *buf,
    uint8_t size
);


/**
 * ************************************************************************
 * @brief Initialize the selected DMA channel
 * @details 
 * @author Wayne Lee
 * @date 2024-10-29
 * 
 * ************************************************************************
 * 
 * @param[in] dma_channel : type of DMA channel
 * 
 * ************************************************************************
 */
void init_DMA(dma_t dma_channel);


/**
 * ************************************************************************
 * @brief Start the selected DMA channel
 * @details 
 * @author Wayne Lee
 * @date 2024-10-29
 * 
 * ************************************************************************
 * 
 * @param[in] dma_channel : type of DMA channel
 * 
 * ************************************************************************
 */
void start_DMA(dma_t dma_channel);

/**
 * ************************************************************************
 * @brief Stop the selected DMA channel
 * @details 
 * @author Wayne Lee
 * @date 2024-10-29
 * 
 * ************************************************************************
 * 
 * @param[in] dma_channel : type of DMA channel
 * 
 * ************************************************************************
 */
void stop_DMA(dma_t dma_channel);


/**
 * ************************************************************************
 * @brief Set the transfer size of the DMA0 channel
 * @details 
 * @author Wayne Lee
 * @date 2024-10-29
 * 
 * ************************************************************************
 * 
 * @param[in] size : number of transfered data (uint8_t)
 * 
 * ************************************************************************
 */
void set_DMA_transfer_size(uint16_t size);

#endif
