/**
 * *****************************************************************************
 *
 * @file printk.h
 * @brief This file is the header file of printk.c
 * @details
 * @author Wayne Lee
 * @date 2025-02-10
 * @version 0.1
 *
 * *****************************************************************************
 * @copyright
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * *****************************************************************************
 */

#ifndef PRINTK_H
#define PRINTK_H

/* Standard include */
#include <stdarg.h>
#include <stdio.h>

/* FreeRTOS include*/
#include "FreeRTOS.h"
#include "include/semphr.h"
#include "include/task.h"

/* User include */
#include "liscoDriver/msp430_uart.h"
#include "liscoDriver/msp430_uart_dma.h"


/* Kernel log level */
#define KERN_EMERG "<0>"
#define KERN_ALERT "<1>"
#define KERN_CRIT "<2>"
#define KERN_ERR "<3>"
#define KERN_WARNING "<4>"
#define KERN_NOTICE "<5>"
#define KERN_INFO "<6>"
#define KERN_DEBUG "<7>"

/* vsnprintf buffer size */
#define BUFFER_SIZE 64

/* printk ring buffer size */
#define PRINTK_RING_BUFFER_SIZE 512 // not accepted for non-2**n number
#define PRINTK_RING_BUFFER_MASK (PRINTK_RING_BUFFER_SIZE - 1) // for modulus use


/**
 * *****************************************************************************
 * @brief Write data to the ring buffer (FreeRTOS mutex proteected)
 * @details This function is used to write data to the ring buffer. The function
 *  will block until there is enough space in the ring buffer. The function will
 *  also take the mutex to protect the ring buffer from being accessed by other
 *  tasks.
 * @author Wayne Lee
 * @date 2025-03-10
 *
 * *****************************************************************************
 *
 * @param[in] data (data to be written to the ring buffer)
 * @param[in] len (length of the data to be written)
 *
 * @return the length of the data written to the ring buffer
 *
 * *****************************************************************************
 */
size_t ring_buffer_write(const char *data, size_t len);


/**
 * *****************************************************************************
 * @brief Read data from the ring buffer (FreeRTOS mutex proteected)
 * @details This function is used to read data from the ring buffer. The function
 *  will be called by the taskConsole.c task. The function will take the mutex to
 *  protect the ring buffer from being accessed by other tasks.
 * @author Wayne Lee
 * @date 2025-03-10
 *
 * *****************************************************************************
 *
 *
 * *****************************************************************************
 */
size_t ring_buffer_read(uart_dma_tx_t * instance, char *data, size_t len);


/**
 * *****************************************************************************
 * @brief Set the printk log level
 * @details This function is used to set the printk log level.
 * @author Wayne Lee
 * @date 2025-02-10
 *
 * *****************************************************************************
 *
 * @param[in] level (log level defined by the above MACRO)
 *
 * *****************************************************************************
 */
void set_log_level(const char *level);


/**
 * *****************************************************************************
 * @brief print the formatted string
 * @details This function supports the KERNEL log level. Please refer to the
 *          following log levels above.
 * @author Wayne Lee
 * @date 2025-02-10
 *
 * *****************************************************************************
 *
 * @param[in] fmt (variable arguments, with the format string)
 *
 * @return the length of the formatted string
 *
 * @todo improve "uart_send_str" function
 *
 * *****************************************************************************
 */
int printk(const char *fmt, ...);


/**
 * *****************************************************************************
 * @brief print the pure string without the format string
 * @details This function supports the KERNEL log level. Please refer to the
 *          following log levels above. Morever, this function outputs the
 *          string directly without envolving in the ring buffer.
 * @author Wayne Lee
 * @date 2025-02-10
 *
 * *****************************************************************************
 *
 * @param[in] fmt (variable arguments, without the format string)
 *
 * @return the length of the string
 *
 * @todo improve "uart_send_str" function
 *
 * *****************************************************************************
 */
int printk_raw(const char *fmt);

#endif // PRINTK_H
