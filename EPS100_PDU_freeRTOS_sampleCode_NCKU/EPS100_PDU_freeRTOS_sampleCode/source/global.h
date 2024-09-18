/**
 * ************************************************************************
 * 
 * @file global.h
 * @brief This file contains the global settings, variables, and function of 
 *  the PDU firmware.
 * @author bensh / Wayne Lee
 * @date 2024-08-14
 * 
 * ************************************************************************
 * @copyright Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */

#ifndef GLOBAL_H_
#define GLOBAL_H_


// List of includes 
#include <driverlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <FreeRTOS.h>
#include <queue.h>
#include <pduUart.h>
#include <sendTelecmd.h>
#include <taskCheck.h>
#include <semphr.h>


// List of defines
/** On / Off debuggin information */
#define DISPLAY_DEBUG_INFO (1)
/** Define the UART port for console communication */
#define CONSOLE_PORT (CN59_A3_uart)
/** Define the Depth of buffer size */
#define MAX_BUFFER_SIZE (256)

/**
 * ************************************************************************
 * @brief Enumerate the status of command execution
 * @author Wayne Lee
 * @date 2024-08-07
 *
 * ************************************************************************
 */
typedef enum CMD_EXE_STAT {
    /** Success */
    SUCCESSFUL = 1,
    /** Failed */
    FAILED     = 0,
} cmdExeStatList_t;

/**
 * ************************************************************************
 * @brief Delay the MSP430 operation in ms.
 * @details Delay the MSP430 operation by using the built-in function, 
 *  __delay_cycles(16000). This function will delay the operation for 1 ms.
 * @author bensh
 * @date 2023-10-17
 * 
 * ************************************************************************
 * 
 * @param[in] waitingTime_in_ms : delay time in ms
 * 
 * @return none
 * 
 * @note The function works only when the working frequency of MSP430 is 
 *  16 MHz. If the working frequency is different, the delay time will be
 *  different. For example, if the working frequency is 1 MHz, the constant 
 *  to __delay_cycles() should be 1000. Make sure to change the constant 
 *  correspondingly when changing the working frequency.
 * 
 * ************************************************************************
 */
void wait_ms(int waitingTime_in_ms);


/**
 * ************************************************************************
 * @brief Convert a uint16_t interger to two uint8_t intergers (array).
 * @author bensh
 * @date 2023-10-17
 * 
 * ************************************************************************
 * 
 * @param[in] waitingTime_in_ms : delay time in ms
 * @param[out] dataArr : the output data in uint8_t format.
 * 
 * @return the pointer of the output dataArr. 
 * 
 * @note I know that it is very strange, but the original author of this
 *  function did not provide any comments or explanation about why it should
 *  return a uint8_t pointer instead of none (void function). It is strange
 *  because the dataArr is already passed as a pointer.
 * 
 * ************************************************************************
 */
uint8_t* int16ToInt8(uint16_t data, uint8_t dataArr[2]);


/**
 * ************************************************************************
 * @brief Convert a uint16_t interger to two uint8_t intergers (array).
 * @author Wayne Lee
 * @date 2024-09-16
 * 
 * ************************************************************************
 * 
 * @param[in] num : hexadeciaml number in uint8_t format to be converted.
 * @param[out] output[5] : output char array of the converted hex string.
 * 
 * ************************************************************************
 */
void uint8_to_hex_string(uint8_t num, char output[5]);


// EXTERNS
/** UART queue for OBC-PDU communication */
extern QueueHandle_t obcUartQueue;
/** I2C queue for OBC-PDU communication */
extern QueueHandle_t obcI2cQueue;
/** UART queue for PCU-PDU communication */
extern QueueHandle_t pcuUartQueue;
/** Queue for I2C communication */
extern QueueHandle_t i2cQueue;
/** Queue for state of health (soh) */
extern QueueHandle_t sohQueue;

/** Semaphore for state of health (soh) */
extern SemaphoreHandle_t xSohSem;

/** Receive buffer for serial communication */
extern uint8_t ReceiveBuf[MAX_BUFFER_SIZE];
/** Transmit buffer for serial communication */
extern uint8_t TransmitBuf[MAX_BUFFER_SIZE];
/** Receive buffer for serial communication */
extern uint8_t ReceiveBuffer[MAX_BUFFER_SIZE];
/** Transmit buffer for serial communication */
extern uint8_t TransmitBuffer[MAX_BUFFER_SIZE];

/** Timer counter (unknown, TBD) */
extern uint16_t timerCounter;

#endif 
