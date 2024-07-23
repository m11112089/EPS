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
#include <bmuUart.h>
#include <bmuI2c.h>
#include <sendTeleCmd.h>
#include <taskCheck.h>

#define MAX_BUFFER_SIZE (128)
extern QueueHandle_t obcUartQueue;
extern QueueHandle_t obcI2cQueue;
extern QueueHandle_t pcuUartQueue;
extern uint8_t ReceiveBuf[MAX_BUFFER_SIZE];
extern uint8_t TransmitBuf[MAX_BUFFER_SIZE];
extern uint8_t ReceiveBuffer[MAX_BUFFER_SIZE];
extern uint8_t TransmitBuffer[MAX_BUFFER_SIZE];

// ****************************************************************************
// List of Defines
// ****************************************************************************
#define CONSOLE_PORT (CN45_A3_uart)

/*typedef struct {
    uint8_t packetLen;
    uint8_t data[62];
    uint8_t checksum;
} cmdPacket_t;*/

// ****************************************************************************
// Command execution status
// ****************************************************************************
typedef enum {
    SUCCESSFUL = 1,
    FAILED     = 0,
} cmdExeStatList_t;

void wait_ms
(
        int waitingTime_in_ms
);

uint8_t* int16ToInt8(uint16_t data, uint8_t dataArr[2]);

#endif /* GLOBAL_H_ */
