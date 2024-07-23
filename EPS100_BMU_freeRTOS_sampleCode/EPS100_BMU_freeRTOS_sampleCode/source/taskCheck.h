/*
 * taskCheck.h
 *
 *  Created on: Oct 18, 2023
 *      Author: bensh
 */

#ifndef TASKCHECK_H_
#define TASKCHECK_H_

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <global.h>
#include <msp430_uart.h>
#include <msp430_i2c.h>
#include <sendTelecmd.h>
#include <errorDetectionCheck.h>

// ****************************************************************************
// Package Byte Control
//
// @brief This enumeration specifies the byte control stage of the incoming
// package.
// ****************************************************************************
typedef enum {
    LENGTH_BYTE =   1,
    DATA_BYTE =     2,
    CHECKSUM_BYTE = 3,
} byteControl_t;

// ****************************************************************************
// Telecommand Code
//
// @brief This enumeration specifies the telecommand codes. This will determine
// the BMU board next action.
// ****************************************************************************
typedef enum {
    RST =                       0xA1,
    CLEAR_HK =                  0xB0,
    RESTORE_DEFAULT_CONFIG =    0xB1,
    SET_BAT_HEATER =            0xC1,
    SET_SOH_PERIOD =            0xD0,
    SET_BAT_HEATER_CONFIG =     0xD1,
    SET_OPERATIONAL_MODE =      0xD2,
    SET_CHG_CONFIG =            0xD3,
    GET_ANALOG_ADC =            0xE0,
    GET_DIGITAL_HK =            0xE1,
    GET_EPS_CONFIG =            0xE2,
} cmdList_t;

// ****************************************************************************
// Error Detecting method
//
// @brief This enumeration specifies the Error detecting method.
// ****************************************************************************
typedef enum {
    XOR_MODE,
    SUM_MODE,
    CRC_MODE,
} checksumModeList_t;

// ****************************************************************************
// Package structure format
//
// @brief This structure is composed by package length, data, and checksum
// bytes.
// ****************************************************************************
typedef struct {
    uint8_t packetLen;
    uint8_t data[62];
    uint8_t checksum;
} cmdPacket_t;

// ****************************************************************************
// Execute command
//
// @brief Executes the given command code. Certain commands need to check
// additional data bytes in order to execute commands.
// @param [opCode] .:. the operational code
// @return the execution result (successful or fail)
// ****************************************************************************
uint8_t exeCmd
(
    uint8_t opCode
);

// ****************************************************************************
// package checker
//
// @brief Executes the given command code. Certain commands need to check
// additional data bytes in order to execute commands.
// @param [cmdPacket] .:. where package bytes should be stored.
// @param [byte] .:. the incoming byte.
// @return the execution result (successful or fail)
// ****************************************************************************
bool cmdUartChecker
(
    cmdPacket_t* cmdPacket,
    uint8_t byte
);

// ****************************************************************************
// get byte from uart
//
// @brief checks if byte is successfully obtained from queue.
// @param [byte] .:. the incoming byte.
// @return the execution result (successful or fail)
// ****************************************************************************
int cmdUartGetByte
(
    uint8_t *byte
);

// ****************************************************************************
// init Packet Buffer
//
// @brief initialize packet buffer
// @param [pvParameters] .:. the packet buffer
// @return none
// ****************************************************************************
void initPacketBuffer
(
    cmdPacket_t* packetBuffer
);

// ****************************************************************************
// task Checker
//
// @brief this task initialize the bytes Queue, packet buffer, and some
// variables for package checker.
// @param [pvParameters] .:.
// @return none
// ****************************************************************************
void taskCmdCheck
(
    void *pvParameters
);

// ****************************************************************************
// List of Global Variables
// ****************************************************************************
extern uint8_t byte;
extern uint8_t obcUartByteCtrl;
extern uint8_t obcUartLenCtrl;
extern uint8_t obcUartPcktChecksum;
extern uint8_t obcUartDataIndex;
extern cmdPacket_t packetBuffer;

#endif /* TASKCHECK_H_ */
