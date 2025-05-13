/**
 * *****************************************************************************
 * 
 * @file taskConsole.h
 * @brief Declaration of taskConsole function for FreeRTOS
 * @details The taskConsole function is responsible for handling console output
 *  currently using UART.
 * @author Wayne Lee
 * @date 2025-03-10
 * @version 0.1
 * 
 * *****************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * *****************************************************************************
 */

#ifndef TASK_CONSOLE_H_
#define TASK_CONSOLE_H_

/* Standard include */
#include <stdint.h>

/* FreeRTOS include */
#include "FreeRTOS.h"
#include "include/semphr.h"

/* User include */
#include "liscoDriver/msp430_uart_dma.h"
#include "source/printk.h"


/**
 * *****************************************************************************
 * @brief Routine to handle console output
 * @details This function is a FreeRTOS task that handles console output using 
 *  UART.
 * @author Wayne Lee
 * @date 2025-05-12
 * 
 * *****************************************************************************
 * 
 * @param pvParameters Pointer to task parameters (not used currently)
 * 
 * @todo The RX feature is not implemented yet. The taskConsole function currently
 *  only handles the TX feature.
 * 
 * *****************************************************************************
 */
void taskConsole(void *pvParameters);

#endif /* TASK_CONSOLE_H_ */