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

#include "FreeRTOS.h"
#include "liscoDriver/msp430_uart.h"
#include <stdarg.h>
#include <stdio.h>


#define KERN_EMERG "<0>"
#define KERN_ALERT "<1>"
#define KERN_CRIT "<2>"
#define KERN_ERR "<3>"
#define KERN_WARNING "<4>"
#define KERN_NOTICE "<5>"
#define KERN_INFO "<6>"
#define KERN_DEBUG "<7>"

#define BUFFER_SIZE 64
#define RING_BUFFER_SIZE 512

/**
 * *****************************************************************************
 * @brief
 * @details
 * @author Wayne Lee
 * @date 2025-03-10
 *
 * *****************************************************************************
 *
 *
 * *****************************************************************************
 */
size_t ring_buffer_write(const char *data, size_t len);

/**
 * *****************************************************************************
 * @brief
 * @details
 * @author Wayne Lee
 * @date 2025-03-10
 *
 * *****************************************************************************
 *
 *
 * *****************************************************************************
 */
size_t ring_buffer_read(char *data, size_t len);

/**
 * *****************************************************************************
 * @brief set the printk log level
 * @details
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
