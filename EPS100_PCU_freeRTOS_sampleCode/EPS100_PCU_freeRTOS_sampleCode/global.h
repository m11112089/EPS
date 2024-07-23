/*
 * global.h
 *
 *  Created on: Oct 17, 2023
 *      Author: bensh
 */

#ifndef GLOBAL_H_
#define GLOBAL_H_

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <driverlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <FreeRTOS.h>
#include <queue.h>
#include <pcuUart.h>

#define MAX_BUFFER_SIZE (64)
extern QueueHandle_t obcUartQueue;
extern QueueHandle_t obcI2cQueue;
extern uint8_t ReceiveBuf[MAX_BUFFER_SIZE];
extern uint8_t startADC[1];

// ****************************************************************************
// List of Defines
// ****************************************************************************
#define CONSOLE_PORT (CN48_A3_uart)

typedef struct {
    uint8_t packetLen;
    uint8_t data[62];
    uint8_t checksum;
} cmdPacket_t;

typedef enum {
    SUCCESSFUL = 1,
    FAILED     = 0,
} cmdExeStatList_t;

// ****************************************************************************
// List of Functions
// ****************************************************************************
void wait_ms
(
        int waitingTime_in_ms
);

uint8_t* int16ToInt8(uint16_t data, uint8_t dataArr[2]);

#endif /* GLOBAL_H_ */
