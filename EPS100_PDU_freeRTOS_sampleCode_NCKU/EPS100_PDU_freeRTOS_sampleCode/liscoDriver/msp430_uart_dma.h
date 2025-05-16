/**
 * *****************************************************************************
 * 
 * @file msp430_uart_dma.h
 * @brief Driver for UART with DMA module
 * @details Plese be sure that the msp430_uart.h is included and the UART is 
 *  initialized properly before using this module.
 * @author Wayne Lee
 * @date 2025-05-12
 * @version 0.1
 * 
 * *****************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * *****************************************************************************
 */
#ifndef MSP430_UART_DMA_H_
#define MSP430_UART_DMA_H_

/* Standard include */
//#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

/* Driver include */
#include <msp430.h>
#include "tiDriver/driverlib.h"
#include "FreeRTOS.h"
#include "semphr.h"

/* Macro settings for the module */
#define UART_INTERNAL_RING_BUFFER 0 // 0 = disable, 1 = enable
#define MAX_DMA_CHANNELS 5 // depends on the resource you have
#define USE_PRINTK_RING_BUFFER 1 // if printk.h is used, this should be 1

#define BMU_ANAL_HK_BUFFER_SIZE 65
#define BMU_SOH_STATUS_BUFFER_SIZE 8

/* UART DMA internal buffer size */
#if UART_INTERNAL_RING_BUFFER == 1
#define UART_RINGBUF_SIZE 512
#define UART_RINGBUF_MASK (UART_RINGBUF_SIZE - 1) // for modulus use
#endif


/* DMA channels (for msp430fr5994)*/
typedef enum {
    DMA0 = 0,
    DMA1 = 1,
    DMA2 = 2,
    DMA3 = 3,
    DMA4 = 4,
    DMA5 = 5,
} dma_channel_t;

/* DMA instance definition */
typedef struct {
    /* DMA parameters in driverlib from TI */
    DMA_initParam *param;
#if UART_INTERNAL_RING_BUFFER == 1
    /* Internal ring buffer for UART */
    uint8_t buffer[UART_RINGBUF_SIZE];
    volatile uint16_t head;
    volatile uint16_t tail;
#endif
    /* Buffer register from eUSCI_Ax */
    volatile uint16_t *UCAxBUF;
    /* DMA channel status */
    volatile uint8_t dmaActive; // 0 = idle, 1 = active, 2 = exists two chunks
#if USE_PRINTK_RING_BUFFER == 1
    /* Info from printk ring buffer */
    const uint8_t *nextChunkPtr;
    uint16_t nextChunkLen;
    /* Reserved */
    uint16_t last_len;
#endif
} uart_dma_tx_t;

/**
 * *****************************************************************************
 * @brief Initialize the UART DMA module
 * @details To use this module, the UART must be initialized first. This function
 *  is used to initialize the DMA channel for UART transmission. Please configure
 *  the DMA channel, e.g. DMA_initParam param_eusci_A1, in msp430_uart_dma.c in 
 *  advance.
 * @author Wayne Lee
 * @date 2025-05-12
 * 
 * *****************************************************************************
 * 
 * @param[in] channel: DMA channel to be used for UART (please check datasheet).
 * 
 * @return The instance of the UART DMA module for channel X.
 * 
 * @todo Only DMA1 is implemented. Please implement the other channels if needed.
 * 
 * *****************************************************************************
 */
uart_dma_tx_t *uart_dma_init(dma_channel_t channel);


/**
 * *****************************************************************************
 * @brief Send data using UART with DMA
 * @details This function is used to send data using UART with DMA. The function 
 *  should be called after the UART is initialized. The function will use the 
 *  DMA channel to send the data. The function will return true if the data is
 *  sent successfully. If the DMA channel is busy, the function will return false.
 * @author Wayne Lee
 * @date 2025-05-12
 * 
 * *****************************************************************************
 * 
 * @param[in]  tx: The instance of the UART DMA module.
 * @param[in]  data: The pointer of data to be sent.
 * @param[in]  len: The length of the data to be sent (first chunk). The second
 *  chunk will be sent automatically in DMA ISR if the first chunk is not enough.
 *  Settings for the second chunk can be set in the uart_dma_tx_t structure. The
 *  second chunk will be sent automatically if the first chunk is not enough.
 * 
 * @return ture or false
 * 
 * *****************************************************************************
 */
bool uart_dma_send(uart_dma_tx_t *tx, const uint8_t *data, uint16_t len);


void uart_dma_receive(uart_dma_tx_t *instance, uint8_t *buffer, uint16_t buffer_size);

/**
 * *****************************************************************************
 * @brief Get the instance of the UART DMA module (API for external use)
 * @details This function is used to get the instance of the UART DMA module.
 *  The function will return the instance of the UART DMA module for channel X.
 * @author Wayne Lee
 * @date 2025-05-12
 * 
 * *****************************************************************************
 * 
 * @param[in] channel: DMA channel to be used for UART (please check datasheet).
 * 
 * @return The instance of the UART DMA module for channel X.
 * 
 * *****************************************************************************
 */
uart_dma_tx_t *get_dma_instance(dma_channel_t channel);

#endif // UART_DMA_TX_H_

