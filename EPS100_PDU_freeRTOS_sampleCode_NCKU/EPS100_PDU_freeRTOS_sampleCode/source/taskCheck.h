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
#include <msp430_i2c.h>
#include <msp430_uart.h>
#include <source/global.h>
#include <source/sendTelecmd.h>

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
} cmdList_t;

typedef enum {
    XOR_MODE,
    SUM_MODE,
    CRC_MODE,
} checksumModeList_t;

typedef struct {
    uint8_t packetLen;
    uint8_t data[126];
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
