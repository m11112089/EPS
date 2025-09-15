/**
 * *****************************************************************************
 * 
 * @file taskConsole.c
 * @brief Implementation of taskConsole function for FreeRTOS
 * @details The taskConsole function is responsible for handling console output
 *  currently using UART.
 * @author Wayne Lee
 * @date 2025-05-12
 * @version 0.1
 * 
 * *****************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * *****************************************************************************
 */

/* header include */
#include "source/taskConsole.h"


/* Global variables */
SemaphoreHandle_t xRingBufferMutex = NULL;

/* FreeRTOS task for console output */
void taskConsole(void *pvParameters) {

    char str = 0;
    size_t read_length = 0;

    /* Create Muxtex for synchronization */
    xRingBufferMutex = xSemaphoreCreateMutex();
    configASSERT(xRingBufferMutex != NULL);

    /* Get UART DMA TX instance */
    uart_dma_tx_t *tx = get_dma_instance(DMA3);

    // Optionally, print the error log at startup for debugging
    print_error_log();

    /* Main loop */
    while (1) {
        // Send printk data via UART + DMA
        read_length = ring_buffer_read(tx, &str, PRINTK_RING_BUFFER_SIZE);


        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

