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

/* Global variables */
extern SemaphoreHandle_t xRingBufferMutex; // Declared in taskConsole.c

static int log_level = 6;

/* Ring buffer for printk (internal maintaining) */
static uint8_t ring_buffer[PRINTK_RING_BUFFER_SIZE] = {0};
static size_t head = 0;
static size_t tail = 0;


/* calculate the used and free space in the ring buffer */
static size_t ring_buffer_used(void) {
    if (head >= tail)
        return head - tail;
    else
        return (PRINTK_RING_BUFFER_SIZE - tail) + head;
}


/* Calculate the free space in the ring buffer */
static size_t ring_buffer_free(void) {
    return PRINTK_RING_BUFFER_SIZE - ring_buffer_used() - 1;
}


/* Write data to the ring buffer */
size_t ring_buffer_write(const char *data, size_t len) {
    while (ring_buffer_free() < len) {
        vTaskDelay(pdMS_TO_TICKS(10)); // non-blocking delay
    }

    // Try to take the mutex
    if (xSemaphoreTake(xRingBufferMutex, portMAX_DELAY) == pdTRUE) {
        size_t free_space = ring_buffer_free();
        if (len > free_space) len = free_space;  // write parts of data

        if (len == 0)
            return 0;

        // Calculate the first chunk size
        size_t first_chunk = PRINTK_RING_BUFFER_SIZE - head;
        if (first_chunk > len) first_chunk = len;

        // Write the first chunk
        memcpy(&ring_buffer[head], data, first_chunk);

        // Write the second chunk
        if (len > first_chunk) {
            memcpy(ring_buffer, data + first_chunk, len - first_chunk);
        }

        // Update head pointer
        head = (head + len) % PRINTK_RING_BUFFER_SIZE;
        xSemaphoreGive(xRingBufferMutex);

        return len;
    }
}

/* Read data from the ring buffer */ 
size_t ring_buffer_read(uart_dma_tx_t * instance, char *data, size_t len) {
    // No instance existed
    if (instance == NULL) return 0;

    // No data
    size_t used = ring_buffer_used();
    if (used == 0) return 0;

    // Check if DMA is free or not
    if (instance->dmaActive) return 0;

    // Check if ring_buffer_write() is called or not
    if (xSemaphoreTake(xRingBufferMutex, portMAX_DELAY) == pdTRUE) {
        // Calculate chuncks
        if (len > used) len = used;  // read parts of data

        // Calculate the first chunk size
        size_t first_chunk = PRINTK_RING_BUFFER_SIZE - tail;
        if (first_chunk > len) first_chunk = len;

        // Read the first chunk
        // memcpy(data, &ring_buffer[tail], first_chunk);
        // uart_send_str(&ring_buffer[tail], first_chunk);
        // while (uartA1_tx->dmaActive) vTaskDelay(pdMS_TO_TICKS(10));

        // Read the second chunk
        // if (len > first_chunk) {
        //     instance->nextChunkPtr = ring_buffer;
        //     instance->nextChunkLen = len - first_chunk;
        //     // memcpy(data + first_chunk, ring_buffer, len - first_chunk);
        //     // uart_send_str(ring_buffer, len - first_chunk);
        //     // while (uartA1_tx->dmaActive) vTaskDelay(pdMS_TO_TICKS(10));
        //     // uart_dma_send(uartA1_tx, ring_buffer, len - first_chunk);
        // } else {
            instance->nextChunkPtr = NULL;
            instance->nextChunkLen = 0;
        // }
        // Due to the property of DMA, the second chunk will be sent in the next run
        // But I left the two-chunk structure for other use.
        uart_dma_send(instance, &ring_buffer[tail], first_chunk);

        while (instance->dmaActive) {
            vTaskDelay(pdMS_TO_TICKS(10)); // wait for DMA complete
        }

        // Update tail pointer
        tail = (tail + first_chunk) & PRINTK_RING_BUFFER_MASK;
        xSemaphoreGive(xRingBufferMutex);
        return first_chunk; // len
    }

    return 0;
}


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

    // write to ring buffer
    ring_buffer_write(buffer, length);

//    uart_send_str(buffer);
    
    // Add a newline character at the end of the string
//    uart_send_str("\n");

    return length;
}
#else
int printk(const char *fmt, ...) {
    return 0;
}
#endif

/* Print string without format and ring buffer */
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

    uart_send_str(fmt, 0);
    
    // Add a newline character at the end of the string
    uart_send_str("\n", 0);

    return strlen(fmt);
}
