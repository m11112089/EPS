/**
 * ************************************************************************
 * 
 * @file global.h
 * @brief This file contains the global settings, variables, and function of 
 *  the PDU firmware.
 * @author bensh / Wayne Lee
 * @date 2024-09-16
 * 
 * ************************************************************************
 * @copyright Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */

#ifndef GLOBAL_H_
#define GLOBAL_H_


// List of Includes
#include <driverlib.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <FreeRTOS.h>
#include <queue.h>
#include <pcuUart.h>


// List of defines
/** On / Off debugging information */
#define DISPLAY_DEBUG_INFO (0)
/** Define the UART port for console communication */
#define CONSOLE_PORT (CN19_A1_uart)
/** Define the Depth of buffer size */
#define MAX_BUFFER_SIZE (128)
/** TIMER BUFFER SIZE */
#define TIMER_BUFFER_SIZE (64)

/**
 * ************************************************************************
 * @brief Enumerate the status of command execution
 * @author Wayne Lee
 * @date 2024-08-07
 *
 * ************************************************************************
 */
typedef enum {
    SUCCESSFUL = 1,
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
 * @param[in] data : uint16_t data to be converted.
 * @param[out] dataArr : the output data array in uint8_t format.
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


/**
 * ************************************************************************
 * @brief Convert a uint8_t variable to its hexidecimal string.
 * @author Wayne Lee
 * @date 2024-09-16
 *
 * ************************************************************************
 *
 * @param[in] num : hexadecimal number in uint8_t format to be converted.
 * @param[out] output[5] : output char array of the converted hex string.
 *
 * ************************************************************************
 */
void uint8_to_hex_string(uint8_t num, char output[5]);


/**
 * ************************************************************************
 * @brief Convert a uint16_t integer (composed of two uint8_ts) to a string.
 * @author Wayne Lee
 * @date 2024-09-23
 *
 * ************************************************************************
 *
 * @param[in] MSB : most significant byte in uint8_t format to be converted.
 * @param[in] LSB : least significant byte in uint8_t format to be converted.
 * @param[out] output[6] : the converted string of the uint16_t integer.
 *
 * ************************************************************************
 */
void uint8x2_to_uint16_str(const uint8_t MSB, const uint8_t LSB, char output[6]);


/**
 * ************************************************************************
 * @brief Convert a int16_t integer (composed of two uint8_ts) to a string.
 * @author Wayne Lee
 * @date 2024-09-23
 *
 * ************************************************************************
 *
 * @param[in] MSB : most significant byte in uint8_t format to be converted.
 * @param[in] LSB : least significant byte in uint8_t format to be converted.
 * @param[out] output[7] : the converted string of the int16_t integer.
 *
 * ************************************************************************
 */
void uint8x2_to_int16_str(uint8_t MSB, uint8_t LSB, char output[7]);


#if DISPLAY_DEBUG_INFO == 1
    /**
     * ************************************************************************
     * @brief Print the analog housekeeping data for debugging via UART.
     *  CONSOLE_PORT.
     * @author Wayne Lee
     * @date 2024-09-23
     *
     * ************************************************************************
     * @note Output format:
     *  SPX[4]: [xxxx, xxxx, xxxx, xxxx]
     *  SPY[4]: [xxxx, xxxx, xxxx, xxxx]
     *  SPZ[4]: [xxxx, xxxx, xxxx, xxxx] \n\n
     *
     * ************************************************************************
     */
    void debug_print_analog_housekeeping(void);
#endif


// EXTERNS
extern QueueHandle_t obcUartQueue;
extern QueueHandle_t obcI2cQueue;
extern uint8_t ReceiveBuf[MAX_BUFFER_SIZE];
extern uint8_t startADC[1];

#endif /* GLOBAL_H_ */
