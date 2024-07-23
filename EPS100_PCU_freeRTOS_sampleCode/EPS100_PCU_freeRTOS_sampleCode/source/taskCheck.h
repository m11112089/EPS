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
#include <powerSourceControl.h>
#include <adc.h>
#include <msp430_i2c.h>
#include <sysSetup.h>
#include <sendTelemetry.h>

// ****************************************************************************
// ENUMERATIONS
// ****************************************************************************
typedef enum {
    LENGTH_BYTE = 1,
    DATA_BYTE = 2,
    CHECKSUM_BYTE = 3,
} byteControl_t;

typedef enum {
    RST = 0xA1,
    CLEAR_HK = 0xB0,
    RESTORE_CONFIG = 0xB1,
    SET_INPUT_CHANNELS = 0xC3,
    SET_SOH_PERIOD = 0xD0,
    SET_CHG_CONFIG = 0xD3,
    GET_ANALOG_ADC = 0xE0,
    //GET_DIGITAL_HK = 0xE1,
    GET_EPS_CONFIG = 0xE2,
} cmdList_t;

typedef enum {
    XOR_MODE,
    SUM_MODE,
    CRC_MODE,
} checksumModeList_t;

// ****************************************************************************
// STRUCTS
// ****************************************************************************
typedef struct {
    uint8_t packetLen;
    uint8_t data[62];
    uint8_t checksum;
} cmdPacket_t;

// ****************************************************************************
// @brief executes commands based on opcode
// @param [opCode] .:. the command opcode
// @return result
// ****************************************************************************
uint8_t exeCmd
(
    uint8_t opCode
);

// ****************************************************************************
// @brief performs checksum operation
// @param [checksumData] .:. the checksum result
// @param [byte] .:. the incoming byte
// @param [checksumMode] .:. checksum mode
// @return the checksum result
// ****************************************************************************
uint8_t checksumOperation
(
    uint8_t checksumData,
    uint8_t byte,
    uint8_t checksumMode
);

// ****************************************************************************
// @brief checks the incoming command
// @param [cmdPacket] .:. the incoming bytes in stored in this packet
// @param [byte] .:. the incoming byte
// @return none
// ****************************************************************************
void cmdUartChecker
(
    cmdPacket_t* cmdPacket,
    uint8_t byte
);

// ****************************************************************************
// @brief verifies if a byte is successfully received.
// @param [byte] .:. the incoming bytes
// @return none
// ****************************************************************************
int cmdUartGetByte
(
    uint8_t *byte
);

// ****************************************************************************
// @brief initializes packet buffer
// @param [packetBuffer] .:. the packet to be reint
// @return none
// ****************************************************************************
void initPacketBuffer
(
    cmdPacket_t* packetBuffer
);

// ****************************************************************************
// @brief this task is responsible for checking the incoming data
// ****************************************************************************
void taskCmdCheck
(
    void *pvParameters
);

// ****************************************************************************
// EXTERNS
// ****************************************************************************
extern cmdPacket_t packetBuffer;


#endif /* TASKCHECK_H_ */
