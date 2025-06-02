/**
 * *****************************************************************************
 * 
 * @file printk.c
 * @brief This file is the source file of printk.c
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

#include "source/printk.h"

static int log_level = 6;

void set_log_level(const char* level) {
    if (level[0] == '<' && level[1] >= '0' && level[1] <= '7' && level[2] == '>') {
        log_level = level[1] - '0'; 
    }
}

#if DISPLAY_DEBUG_INFO == 1
int printk(const char *fmt, ...)
{
    int level = 6;  // default = KERN_INFO
    if (fmt[0] == '<' && fmt[1] >= '0' && fmt[1] <= '7' && fmt[2] == '>') {
        level = fmt[1] - '0'; 
        fmt += 3; 
    }

    /* Escape if the log level is higher than the current log level.
     * Note that it is different from the implementation of linux printk(). */ 
    if (level > log_level) {
        return 0;  
    }

    char buffer[BUFFER_SIZE];
    va_list args;
    int length;

    va_start(args, fmt);
    length = vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);

    if (length < 0) {
        return -1;  // format error
    }

    uart_send_str(buffer);
    
    // Add a newline character at the end of the string
//    uart_send_str("\n");

    return length;
}
#else
int printk(const char *fmt, ...) {
    return 0;
}
#endif

int printk_raw(const char *fmt)
{
    int level = 6;  // default = KERN_INFO
    if (fmt[0] == '<' && fmt[1] >= '0' && fmt[1] <= '7' && fmt[2] == '>') {
        level = fmt[1] - '0'; 
        fmt += 3; 
    }

    /* Escape if the log level is higher than the current log level.
     * Note that it is different from the implementation of linux printk(). */ 
    if (level > log_level) {
        return 0;  
    }

    uart_send_str(fmt);
    
    // Add a newline character at the end of the string
    uart_send_str("\n");

    return strlen(fmt);
}
