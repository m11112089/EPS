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
#include <sendTeleCmd.h>
#include <taskCheck.h>

// ****************************************************************************
// List of Defines
// ****************************************************************************
#define MAX_BUFFER_SIZE (128)       // Buffer Size
#define CONSOLE_PORT (CN45_A3_UART) // Default debug port

// ****************************************************************************
// ENUMARATIONS
// ****************************************************************************
typedef enum {
    SUCCESSFUL = 1,
    FAILED     = 0,
} cmdExeStatList_t;

// ****************************************************************************
// Wait x ms
// @brief pauses the mcu operation for x ms. This will allow the mcu finish the
//  previous operations.
// @param [waitingTime_in_ms] .:. time in ms
// @return none
// ****************************************************************************
void wait_ms
(
    int waitingTime_in_ms
);

// ****************************************************************************
// uint16_t to uint8_t[2]
// @brief converts uint16_t to uint8_t[2]
// @param [data] .:. the input data in uint16_t format.
// @param [dataArr] .:. the output data in uint8_t format.
// @return none
// ****************************************************************************
uint8_t* int16ToInt8
(
    uint16_t data,
    uint8_t dataArr[2]
);

// ****************************************************************************
// EXTERNS
// ****************************************************************************
extern QueueHandle_t obcUartQueue;
extern QueueHandle_t obcI2cQueue;
extern QueueHandle_t pcuUartQueue;
extern uint8_t ReceiveBuf[MAX_BUFFER_SIZE];
extern uint8_t TransmitBuf[MAX_BUFFER_SIZE];
extern uint8_t ReceiveBuffer[MAX_BUFFER_SIZE];
extern uint8_t TransmitBuffer[MAX_BUFFER_SIZE];

#endif /* GLOBAL_H_ */
