/*
 * sendTelemetry.h
 *
 *  Created on: Nov 27, 2023
 *      Author: bensh
 */

#ifndef SENDTELEMETRY_H_
#define SENDTELEMETRY_H_

#include <global.h>
#include <interfaceUart.h>
#include <interfaceI2c.h>
#include <taskCheck.h>
#include <adc.h>
#include <powerSourceControl.h>

typedef enum {
    BAT_FULL_MODE       = 0x01,
    BAT_NORMAL_MODE     = 0x02,
    BAT_SAFE_MODE       = 0x04,
    BAT_SAFE_CRITICAL   = 0x08,
} batteryModeList_t;

// ****************************************************************************
// (CODE 0x73) EN/DIS Solar Panel Channels
//
// Redirect to the PCU board
// Store the data or wait for the PCU board response
// ****************************************************************************
#define INPUT_CHANNELS_PCKT_LEN 0x04  // length is 4 bytes (or 04h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t inputChannels;
    uint8_t checksum;
} inputChannel_t;

void setInputChannelConfig
(
    void
);

// ****************************************************************************
// (CODE 0x75) set Power Path (the power source delivered to cubesat subsystems)
//
// Redirect to the PCU board
// Store the data or wait for the PCU board response
// ****************************************************************************
#define POWER_PATH_PCKT_LEN 0x04  // length is 4 bytes (or 04h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t powerPath;
    uint8_t checksum;
} powerPath_t;

void setPowerPathConfig
(
    void
);

// ****************************************************************************
// (CODE 0xA1) reset Boards (performs SW/HW reset of all boards)
//
// Redirect to the BMU/PCU board
// Wait for the BMU/PCU board response
// ****************************************************************************
#define RST_CMD_PCKT_LEN 0x03  // length is 3 bytes (or 03h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t checksum;
} rstCmd_t;

void resetCmd
(
    void
);

// ****************************************************************************
// (CODE 0xA2) reinit Onboard Devices (the power source delivered to cubesat subsystems)
//
// Redirect to the BMU/PCU board
// Wait for the BMU/PCU board response
// ****************************************************************************
#define REINIT_DEVICES_PCKT_LEN 0x04  // length is 4 bytes (or 04h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t devices;
    uint8_t checksum;
} reInitDevices_t;

void reInitDevicesCmd
(
    void
);

// ****************************************************************************
// (CODE 0xB0) reset Statitics (the power source delivered to cubesat subsystems)
//
// Redirect to the BMU/PCU board
// Wait for the BMU/PCU board response
// ****************************************************************************
#define RST_STAT_PCKT_LEN 0x03  // length is 3 bytes (or 03h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t checksum;
} rstStat_t;

void resetStatistics
(
    void
);

// ****************************************************************************
// (CODE 0xC1) set MPPT
//
// Redirect to the PCU board
// Store the data or wait for the PCU board response
// ****************************************************************************
#define MPPT_MODE_PCKT_LEN 0x04  // length is 4 bytes (or 04h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t mpptMode;
    uint8_t checksum;
} mpptMode_t;

void setMpptConfig
(
    void
);

// ****************************************************************************
// (CODE 0xE0) send Analog Adc
//
// Request the data and send the packet out.
// ****************************************************************************
#define ANALOG_HK_PCKT_LEN 0x19  // length is 25 bytes (or 19h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t spx_voltage_Msb;  // PCU
    uint8_t spx_voltage_Lsb;  // PCU
    uint8_t spy_voltage_Msb;  // PCU
    uint8_t spy_voltage_Lsb;  // PCU
    uint8_t spz_voltage_Msb;  // PCU
    uint8_t spz_voltage_Lsb;  // PCU
    uint8_t spx_current_Msb;  // PCU
    uint8_t spx_current_Lsb;  // PCU
    uint8_t spy_current_Msb;  // PCU
    uint8_t spy_current_Lsb;  // PCU
    uint8_t spz_current_Msb;  // PCU
    uint8_t spz_current_Lsb;  // PCU
    uint8_t mpptx_voltage_Msb;  // PCU
    uint8_t mpptx_voltage_Lsb;  // PCU
    uint8_t mppty_voltage_Msb;  // PCU
    uint8_t mppty_voltage_Lsb;  // PCU
    uint8_t mpptz_voltage_Msb;  // PCU
    uint8_t mpptz_voltage_Lsb;  // PCU
    uint8_t mpptx_current_Msb;  // PCU
    uint8_t mpptx_current_Lsb;  // PCU
    uint8_t mppty_current_Msb;  // PCU
    uint8_t mppty_current_Lsb;  // PCU
    uint8_t mpptz_current_Msb;  // PCU
    uint8_t mpptz_current_Lsb;  // PCU

    uint8_t checksum;
} analogHkData_t;

void sendAnalogHkData
(
    void
);

// ****************************************************************************
// (CODE 0xE1) send Digital Adc
//
// Request the data and send the packet out.
// ****************************************************************************
#define DIGITAL_HK_PCKT_LEN 0x03  // length is 3 bytes (or 3h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;

    uint8_t mpptMode;
    uint8_t powersource;

    uint8_t checksum;
} digitalHkData_t;

void sendDigitalHkdata
(
    void
);

// ****************************************************************************
// Housekeeping Initialization
// ****************************************************************************

void initAnalogHk
(
    analogHkData_t* analogHk
);

void initDigitalHk
(
    digitalHkData_t* digitalHk
);

void sendCmd
(
    uint8_t uartPort,
    uint8_t* pcktdata,
    uint8_t pcktLen
);

extern analogHkData_t analogHkDataPckt;
extern digitalHkData_t digitalHkDataPckt;

#endif /* SENDTELEMETRY_H_ */
