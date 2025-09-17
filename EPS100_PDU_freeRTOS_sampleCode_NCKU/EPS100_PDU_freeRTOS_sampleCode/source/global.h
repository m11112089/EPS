/**
 * ************************************************************************
 * 
 * @file global.h
 * @brief This file contains the global settings, variables, and function of 
 *  the PDU firmware.
 * @author bensh / Wayne Lee
 * @date 2024-08-14
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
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
#include <semphr.h>


// List of defines
/** On / Off debugging information */
#define DISPLAY_DEBUG_INFO (0)
/** Define the UART port for console communication */
#define CONSOLE_PORT (CN59_A3_UART)
/** Define the Depth of buffer size */
#define MAX_BUFFER_SIZE (256)
/** TIMER BUFFER SIZE */
#define TIMER_BUFFER_SIZE (64)
/** i2cQueue Size **/
#define I2C_QUEUE_SIZE (30)

// typedef
typedef struct {
    /** length of a packet */
    uint8_t packetLen;
    /** data of a packet */
    uint8_t data[126];
    /** checksum of a packet */
    uint8_t checksum;
} cmdPacket_t;

typedef enum {
    HEADER_1,
    HEADER_2,
    LENGTH_BYTE,
    DATA_BYTE,
    CHECKSUM_BYTE,
} byteControl_t;

typedef enum {
    SW_RST =                    0xA1,
    HW_RST =                    0xA2,
    CLEAR_HK =                  0xB0,
    RESTORE_DEFAULT_CONFIG =    0xB1,
    SET_BAT_HEATER =            0xC1,
    SET_IN_CHANNEL =            0xC3,
    SET_ALL_OUT_CHANNELS  =     0xC4,
    SET_OUT_CHANNEL =           0xC5,
    SET_SOH_PERIOD =            0xD0,
    SET_BAT_HEATER_CONFIG =     0xD1,
    SET_OPERATIONAL_MODE =      0xD2,
    SET_CHG_CONFIG =            0xD3,
    GET_ANALOG_ADC =            0xE0,
    GET_DIGITAL_HK =            0xE1,
    GET_EPS_CONFIG =            0xE2,
    GET_EPS_VERSION =           0xE3,
    GET_ANALOG_ADC_R =          0xE8, // for separation of write/read commands
    GET_DIGITAL_HK_R =          0xE9, // for separation of write/read commands
    GET_EPS_CONFIG_R =          0xEA, // for separation of write/read commands
    GET_EPS_VERSION_R =         0xEB, // for separation of write/read commands
    WD_CTRL =                   0xF1,
    ERROR_DUMP =                0xF2,
} cmdList_t;


// Global variables
extern cmdPacket_t packetBuffer;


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
     *  OUT_VSNS_3V3[4]: [xxxx, xxxx, xxxx, xxxx]
     *  OUT_VSNS_5V[4]: [xxxx, xxxx, xxxx, xxxx]
     *  OUT_VSNS_12V[2]: [xxxx, xxxx]
     *  OUT_VSNS_ALW_ON_3V3[2]: [xxxx, xxxx]
     *  OUT_VSNS_ALW_ON_5V[2]: [xxxx, xxxx]
     *  OUT_VSNS_ALW_ON_VBAT[2]: [xxxx, xxxx]
     *  OUT_ISNS_3V3[4]: [xxxx, xxxx, xxxx, xxxx]
     *  OUT_ISNS_5V[4]: [xxxx, xxxx, xxxx, xxxx]
     *  OUT_ISNS_12V[2]: [xxxx, xxxx]
     *  OUT_ISNS_ALW_ON_3V3[2]: [xxxx, xxxx]
     *  OUT_ISNS_ALW_ON_5V[2]: [xxxx, xxxx]
     *  OUT_ISNS_ALW_ON_VBAT[2]: [xxxx, xxxx] \n\n
     * 
     *  PACK1_VSNS[5]: [xxxx, xxxx, xxxx, xxxx, xxxx]
     *  PACK1_ISNS: +xxxx
     *  PACK1_VSNS_HTR: xxxx
     *  PACK1_ISNS_HTR: +xxxx
     *  PACK1_TEMP[2]: [xxxx, xxxx]
     *  PACK2_VSNS[5]: [xxxx, xxxx, xxxx, xxxx, xxxx]
     *  PACK2_ISNS: +xxxx
     *  PACK2_VSNS_HTR: xxxx
     *  PACK2_ISNS_HTR: +xxxx
     *  PACK2_TEMP[2]: [xxxx, xxxx]
     *  PACK3_VSNS[5]: [xxxx, xxxx, xxxx, xxxx, xxxx]
     *  PACK3_ISNS: +xxxx
     *  PACK3_VSNS_HTR: xxxx
     *  PACK3_ISNS_HTR: +xxxx
     *  PACK3_TEMP[2]: [xxxx, xxxx]
     *  
     * ************************************************************************
     */
    void debug_print_analog_housekeeping(void);

    void debug_print_digital_housekeeping(void);
    void debug_print_eps_version(void);
    void debug_print_config(void);
#endif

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
