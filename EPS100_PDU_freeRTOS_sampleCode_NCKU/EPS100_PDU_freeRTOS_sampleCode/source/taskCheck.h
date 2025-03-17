/**
 * ************************************************************************
 * 
 * @file taskCheck.h
 * @brief This file contains the routines to handle the UART communication
 *  and command execution.
 * @details 
 * @author bensh / Wayne Lee
 * @date 2024-08-16 (Created: 2023-10-18)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef TASKCHECK_H_
#define TASKCHECK_H_


// List of Includes
#include "liscoDriver/msp430_i2c.h"
#include "liscoDriver/msp430_uart.h"
#include "source/global.h"
#include "source/sendTelecmd.h"


// List of enumerations
typedef enum UART_RESULT uart_result_t; // Please see liscoDriver/msp430_uart.h


/**
 * ************************************************************************
 * @brief Enumerate the components of a packet.
 * @details This enumeration specifies the components of a packet, including
 *  the length, data, and checksum.
 * @author bensh
 * @date 2023-10-18
 * 
 * ************************************************************************
 */
typedef enum {
    LENGTH_BYTE =   1,
    DATA_BYTE =     2,
    CHECKSUM_BYTE = 3,
} byteControl_t;


/**
 * ************************************************************************
 * @brief Enumerate the command list.
 * @details This enumeration specifies the available commands that can be
 *  executed by the EPS.
 * @author bensh
 * @date 2023-10-18
 * 
 * ************************************************************************
 */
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
} cmdList_t;

/**
 * ************************************************************************
 * @brief Enumerate the possible checksum modes.
 * @author bensh
 * @date 2023-10-18
 *
 * ************************************************************************
 *
 * @todo Seems not be implemented.
 * 
 * @note Is the other checksum modes in the plan?
 * 
 * ************************************************************************
 */
typedef enum {
    XOR_MODE,
    SUM_MODE,
    CRC_MODE,
} checksumModeList_t;

/**
 * ************************************************************************
 * @brief Define the structure of a command packet.
 * @author bensh
 * @date 2023-10-18
 * 
 * ************************************************************************
 */
typedef struct {
    /** length of a packet */
    uint8_t packetLen;
    /** data of a packet */
    uint8_t data[126];
    /** checksum of a packet */
    uint8_t checksum;
} cmdPacket_t;


// List of Variables
extern uint8_t byte;
extern uint8_t obcUartByteCtrl;
extern uint8_t obcUartLenCtrl;
extern uint8_t obcUartPcktChecksum;
extern uint8_t obcUartDataIndex;
extern cmdPacket_t packetBuffer;


// List of Functions
bool exeCmd(uint8_t opCode);


/**
 * ************************************************************************
 * @brief Calculate the checksum of a packet.
 * @details This function calculates the checksum of a packet based on the
 *  given data and the checksum mode. The checksum mode can be XOR, SUM, or
 *  CRC. The function returns the checksum of the packet.
 * @author Wayne Lee
 * @date 2023-10-18
 * 
 * ************************************************************************
 * 
 * @param[in] checksumData : current checksum of the packet.
 * @param[in] byte : byte to be added to the checksum.
 * @param[in] checksumMode : mode of the checksum.
 * 
 * @return checksum of the packet.
 * 
 * @todo Implement the other checksum calculations (SUM and CRC).
 * 
 * ************************************************************************
 */
uint8_t checksumOperation(
    uint8_t checksumData,
    uint8_t byte,
    checksumModeList_t checksumMode
);

void cmdUartChecker(cmdPacket_t* cmdPacket, uint8_t byte);

/**
 * ************************************************************************
 * @brief Check the UART queue receive data or not.
 * @author bensh
 * @date 2023-10-18
 * 
 * ************************************************************************
 * 
 * @param[in] byte : pointer to the byte to be received. 
 * 
 * @return SUCCESS on success; otherwise, FAIL. (uart_result_t)
 * 
 * ************************************************************************
 */
uart_result_t cmdUartGetByte(uint8_t *byte);

/**
 * ************************************************************************
 * @brief Check the UART communication and execute the command.
 * @details 
 * @author Wayne Lee
 * @date 2023-10-18
 * 
 * ************************************************************************
 * 
 * 
 * ************************************************************************
 */
void taskCmdCheck(void *pvParameters);

#endif /* TASKCHECK_H_ */
