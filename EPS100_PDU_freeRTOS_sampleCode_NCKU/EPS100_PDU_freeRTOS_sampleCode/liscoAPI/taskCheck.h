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
#include <interfaceUart.h>
#include <interfaceI2c.h>
#include <sendTelecmd.h>

// ****************************************************************************
// List of definitions
// ****************************************************************************

// ****************************************************************************
// List of enumerations
// ****************************************************************************
typedef enum {
    LENGTH_BYTE =   1,
    DATA_BYTE =     2,
    CHECKSUM_BYTE = 3,
} byteControl_t;

typedef enum {
    SET_HEATER_AUTO =           0x23,
    SET_BAT_VOLTAGE_THRESHOLD = 0x25,
    SET_INPUT_CHANNELS =        0x73,
    SET_POWER_PATH =            0x75,
    RST =                       0xA1,
    RST_DEVICES =               0xA2,
    RST_COUNTERS =              0xB0,
    SET_ALL_MPPT_CHANNELS =     0xC1,
    SET_OUTPUT_CHANNELS =       0xC4,
    SET_BUS_CHANNELS =          0xC5,
    FULL_OUTPUT_STATES =        0xD5,
    NORMAL_OUTPUT_STATES =      0xD6,
    SAFE_OUTPUT_STATES =        0xD7,
    CRITICAL_OUTPUT_STATES =    0xD8,
    GET_ANALOG_ADC =            0xE0,
    GET_DIGITAL_HOUSEKEEPING =  0xE1,
} cmdList_t;

typedef enum {
    XOR_MODE,
    SUM_MODE,
    CRC_MODE,
} checksumModeList_t;

typedef struct {
    uint8_t packetLen;
    uint8_t data[62];
    uint8_t checksum;
} cmdPacket_t;

// ****************************************************************************
// List of structures
// ****************************************************************************

// ****************************************************************************
// List of Functions
// ****************************************************************************
extern uint8_t byte;
extern uint8_t obcUartByteCtrl;
extern uint8_t obcUartLenCtrl;
extern uint8_t obcUartPcktChecksum;
extern uint8_t obcUartDataIndex;
extern cmdPacket_t packetBuffer;

bool exeCmd
(
    uint8_t opCode
);

uint8_t checksumOperation
(
    uint8_t checksumData,
    uint8_t byte,
    uint8_t checksumMode
);

void cmdUartChecker
(
    cmdPacket_t* cmdPacket,
    uint8_t byte
);

int cmdUartGetByte
(
    uint8_t *byte
);


void taskCmdCheck
(
    void *pvParameters
);

#endif /* TASKCHECK_H_ */
