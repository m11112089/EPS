/*
 * sendTelecmd.h
 *
 *  Created on: Nov 14, 2023
 *      Author: bensh
 */

#ifndef SENDTELECMD_H_
#define SENDTELECMD_H_

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <global.h>
#include <interfaceUart.h>
#include <interfaceI2c.h>
#include <taskCheck.h>
#include <taskPcu.h>
#include <adc.h>
#include <pduPowerDistributionControl.h>

//*****************************************************************************
// List of Enumerations
//*****************************************************************************
typedef enum {
    BAT_FULL_MODE       = 0x01,
    BAT_NORMAL_MODE     = 0x02,
    BAT_SAFE_MODE       = 0x04,
    BAT_SAFE_CRITICAL   = 0x08,
} batteryModeList_t;

// ****************************************************************************
// CMD 0x23, SET HEATER CONFIG
//
// @brief This cmd set EPS100 heater configuration. After receiving
//      this cmd, PDU board repass it to BMU board.
//
// Test Cmd = {0x06, 0x23, 0x00, 0x00, 0x00, 0x00, 0x00, 0x25}
// ****************************************************************************
#define HEATER_CONFIG_PCKT_LEN 0x06  // length is 8 bytes (or 08h)

typedef enum {
    HEATER_ACTIVATED       = 0x0F,
    HEATER_DEACTIVATED     = 0xF0,
} heaterModeList_t;

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t heaterCtrl;
    uint8_t heaterUt_Msb;
    uint8_t heaterUt_Lsb;
    uint8_t heaterOt_Msb;
    uint8_t heaterOt_Lsb;
    uint8_t checksum;
} heaterConfig_t;

void setHeaterConfig
(
    void
);

// ****************************************************************************
// CMD 0x25, SET BAT VOLTAGE THRESHOLD
//
// @brief This cmd set EPS100 voltage thresholds. These values are used to
//      determine EPS100 operation conditions (for example, some of switchable
//      outputs are disabled). After receiving this cmd, PDU board repass it to
//      BMU board.
//
// Test Cmd = {0x09, 0x25, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2C}
// ****************************************************************************
#define BAT_VOLTAGE_PCKT_LEN 0x09  // length is 10 bytes (or 0Ah)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t fullMode_Msb;
    uint8_t fullMode_Lsb;
    uint8_t normalMode_Msb;
    uint8_t normalMode_Lsb;
    uint8_t safeMode_Msb;
    uint8_t safeMode_Lsb;
    uint8_t criticalMode_Msb;
    uint8_t criticalMode_Lsb;
    uint8_t checksum;
} batVoltage_t;

void setBatVoltageThreshold
(
    void
);

// ****************************************************************************
// (CODE 0x73) EN/DIS Solar Panel Channels
//
// Redirect to the PCU board
// Store the data or wait for the PCU board response
//
// Test Cmd = {0x02, 0x73, 0x00, 0x71}
// ****************************************************************************
#define INPUT_CHANNELS_PCKT_LEN 0x02  // length is 4 bytes (or 04h)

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
//
// Test Cmd = {0x02, 0x75, 0x00, 0x77}
// ****************************************************************************
#define POWER_PATH_PCKT_LEN 0x02  // length is 4 bytes (or 04h)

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
//
// Test Cmd = {0x01, 0xA1, 0xA0}
// ****************************************************************************
#define RST_CMD_PCKT_LEN 0x01  // length is 3 bytes (or 03h)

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
//
// Test Cmd = {0x02, 0xA2, 0x00, 0xA0}
// ****************************************************************************
#define REINIT_DEVICES_PCKT_LEN 0x02  // length is 4 bytes (or 04h)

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
//
// Test Cmd = {0x01, 0xB0, 0xB1}
// ****************************************************************************
#define RST_STAT_PCKT_LEN 0x01  // length is 3 bytes (or 03h)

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
//
// Test Cmd = {0x02, 0xC1, 0x00, 0xc3}
// ****************************************************************************
#define MPPT_MODE_PCKT_LEN 0x02  // length is 4 bytes (or 04h)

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
// (CODE 0xC4) set Output Channels (this cmd can be denied depending on the bat prot config
//
// Store the data and perform the actions.
//
// Test Cmd = {0x03, 0xC4, 0xFF, 0xFF, 0xC7}
// ****************************************************************************
#define OUTPUT_CHANNEL_PCKT_LEN 0x03  // length is 5 bytes (or 05h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t OutputChannel_Msb;
    uint8_t OutputChannel_Lsb;
    uint8_t checksum;
} setSwitchableChannel_t;

void setSwitchableChannel
(
    void
);

// ****************************************************************************
// (CODE 0xC5) set Always-On Channels (this cmd can be denied depending on the bat prot config
//
// Store the data and perform the actions.
//
// Test Cmd = {0x02, 0xC5, 0xFF, 0x38}
// ****************************************************************************
#define ALWAYSON_CHANNEL_PCKT_LEN 0x02  // length is 4 bytes (or 04h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t AlwaysonChannel;
    uint8_t checksum;
} setAlwaysonChannel_t;

void setAlwaysonChannel
(
    void
);

// ****************************************************************************
// (CODE 0xD5) set Output States on Full Mode
//
// Store the data and perform the actions.
//
// Test Cmd = {0x03, 0xD5, 0xFF, 0xFF, 0xd6}
// ****************************************************************************
#define OUTPUT_FULL_MODE_PCKT_LEN 0x03  // length is 5 bytes (or 05h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t outputFullMode_Msb;
    uint8_t outputFullMode_Lsb;
    uint8_t checksum;
} outputFullMode_t;

void setOutputFullModeConfig
(
    void
);

// ****************************************************************************
// (CODE 0xD6) set Output States on Normal Mode
//
// Store the data and perform the actions.
//
// Test Cmd = {0x03, 0xD6, 0xFF, 0xFF, 0xd5}
// ****************************************************************************
#define OUTPUT_NORMAL_MODE_PCKT_LEN 0x03  // length is 5 bytes (or 05h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t OutputNormalMode_Msb;
    uint8_t OutputNormalMode_Lsb;
    uint8_t checksum;
} outputNormalMode_t;

void setOutputNormalModeConfig
(
    void
);

// ****************************************************************************
// (CODE 0xD7) set Output States on Safe Mode
//
// Store the data and perform the actions.
//
// Test Cmd = {0x03, 0xD7, 0xFF, 0xFF, 0xd4}
// ****************************************************************************
#define OUTPUT_SAFE_MODE_PCKT_LEN 0x03  // length is 5 bytes (or 05h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t OutputSafeMode_Msb;
    uint8_t OutputSafeMode_Lsb;
    uint8_t checksum;
} outputSafeMode_t;

void setOutputSafeModeConfig
(
    void
);

// ****************************************************************************
// (CODE 0xD8) set Output States on Critical Mode
//
// Store the data and perform the actions.
//
// Test Cmd = {0x03, 0xD8, 0xFF, 0xFF, 0xdb}
// ****************************************************************************
#define OUTPUT_CRITICAL_MODE_PCKT_LEN 0x03  // length is 5 bytes (or 05h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t OutputCriticalMode_Msb;
    uint8_t OutputCriticalMode_Lsb;
    uint8_t checksum;
} outputCriticalMode_t;

void setOutputCriticalModeConfig
(
    void
);

// ****************************************************************************
// (CODE 0xE0) send Analog Adc
//
// Request the data and send the packet out.
//
// Test Cmd = {0x01, 0xE0, 0xE1}
// ****************************************************************************
#define ANALOG_HK_PCKT_LEN 0x73  // length is 115 bytes (or 73h)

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
    uint8_t mpptz_current_Lsb;  // PCU  #total 26 bytes

    uint8_t CN33SW1_12V_voltage_Msb; //
    uint8_t CN33SW1_12V_voltage_Lsb; //
    uint8_t CN35SW2_12V_voltage_Msb; //
    uint8_t CN35SW2_12V_voltage_Lsb; //
    uint8_t CN30SW1_5V_voltage_Msb; //
    uint8_t CN30SW1_5V_voltage_Lsb; //
    uint8_t CN30SW2_5V_voltage_Msb; //
    uint8_t CN30SW2_5V_voltage_Lsb; //
    uint8_t CN30SW3_5V_voltage_Msb; //
    uint8_t CN30SW3_5V_voltage_Lsb; //
    uint8_t CN38SW4_5V_voltage_Msb; //
    uint8_t CN38SW4_5V_voltage_Lsb; //
    uint8_t CN30SW1_3V3_voltage_Msb; //
    uint8_t CN30SW1_3V3_voltage_Lsb; //
    uint8_t CN30SW2_3V3_voltage_Msb; //
    uint8_t CN30SW2_3V3_voltage_Lsb; //
    uint8_t CN30SW3_3V3_voltage_Msb; //
    uint8_t CN30SW3_3V3_voltage_Lsb; //
    uint8_t CN37SW4_3V3_voltage_Msb; //
    uint8_t CN37SW4_3V3_voltage_Lsb; //  #total 46 bytes

    uint8_t CN33SW1_12V_current_Msb; //
    uint8_t CN33SW1_12V_current_Lsb; //
    uint8_t CN35SW2_12V_current_Msb; //
    uint8_t CN35SW2_12V_current_Lsb; //
    uint8_t CN30SW1_5V_current_Msb; //
    uint8_t CN30SW1_5V_current_Lsb; //
    uint8_t CN30SW2_5V_current_Msb; //
    uint8_t CN30SW2_5V_current_Lsb; //
    uint8_t CN30SW3_5V_current_Msb; //
    uint8_t CN30SW3_5V_current_Lsb; //
    uint8_t CN38SW4_5V_current_Msb; //
    uint8_t CN38SW4_5V_current_Lsb; //
    uint8_t CN30SW1_3V3_current_Msb; //
    uint8_t CN30SW1_3V3_current_Lsb; //
    uint8_t CN30SW2_3V3_current_Msb; //
    uint8_t CN30SW2_3V3_current_Lsb; //
    uint8_t CN30SW3_3V3_current_Msb; //
    uint8_t CN30SW3_3V3_current_Lsb; //
    uint8_t CN37SW4_3V3_current_Msb; //
    uint8_t CN37SW4_3V3_current_Lsb; //  $ total 66 bytes

    uint8_t CN26ALW1_VBAT_voltage_Msb; //
    uint8_t CN26ALW1_VBAT_voltage_Lsb; //
    uint8_t CN31ALW2_VBAT_voltage_Msb; //
    uint8_t CN31ALW2_VBAT_voltage_Lsb; //
    uint8_t CN36ALW1_5V_voltage_Msb; //
    uint8_t CN36ALW1_5V_voltage_Lsb; //
    uint8_t CN30ALW2_5V_voltage_Msb; //
    uint8_t CN30ALW2_5V_voltage_Lsb; //
    uint8_t CN39ALW1_3V3_voltage_Msb; //
    uint8_t CN39ALW1_3V3_voltage_Lsb; //
    uint8_t CN30ALW2_3V3_voltage_Msb; //
    uint8_t CN30ALW2_3V3_voltage_Lsb; //  # total 78 bytes

    uint8_t CN26ALW1_VBAT_current_Msb; //
    uint8_t CN26ALW1_VBAT_current_Lsb; //
    uint8_t CN31ALW2_VBAT_current_Msb; //
    uint8_t CN31ALW2_VBAT_current_Lsb; //
    uint8_t CN30ALW1_5V_current_Msb; //
    uint8_t CN30ALW1_5V_current_Lsb; //
    uint8_t CN36ALW2_5V_current_Msb; //
    uint8_t CN36ALW2_5V_current_Lsb; //
    uint8_t CN30ALW1_3V3_current_Msb; //
    uint8_t CN30ALW1_3V3_current_Lsb; //
    uint8_t CN39ALW2_3V3_current_Msb; //
    uint8_t CN39ALW2_3V3_current_Lsb; //  # total 90 bytes

    uint8_t batPack_voltage_Msb;  // BMU
    uint8_t batPack_voltage_Lsb;  // BMU
    uint8_t batCell1_voltage_Msb;  // BMU
    uint8_t batCell1_voltage_Lsb;  // BMU
    uint8_t batCell2_voltage_Msb;  // BMU
    uint8_t batCell2_voltage_Lsb;  // BMU
    uint8_t batCell3_voltage_Msb;  // BMU
    uint8_t batCell3_voltage_Lsb;  // BMU
    uint8_t batCell4_voltage_Msb;  // BMU
    uint8_t batCell4_voltage_Lsb;  // BMU
    uint8_t batPack_current_Msb;  // BMU
    uint8_t batPack_current_Lsb;  // BMU
    uint8_t batSoc;  // BMU  # total 103 bytes

    uint8_t pcuPcbTemp_Msb;  // BMU
    uint8_t pcuPcbTemp_Lsb;  // BMU
    uint8_t pduPcbTemp_Msb;  // BMU
    uint8_t pduPcbTemp_Lsb;  // BMU
    uint8_t bmuPcbTemp_Msb;  // BMU
    uint8_t bmuPcbTemp_Lsb;  // BMU
    uint8_t batTemp1_Msb;  // BMU
    uint8_t batTemp1_Lsb;  // BMU
    uint8_t batTemp2_Msb;  // BMU
    uint8_t batTemp2_Lsb;  // BMU
    uint8_t batHeater_voltage_Msb;  // BMU
    uint8_t batHeater_voltage_Lsb;  // BMU
    uint8_t batHeater_current_Msb;  // BMU
    uint8_t batHeater_current_Lsb;  // BMU

    uint8_t checksum;  // total 118 bytes
} analogHkData_t;

void sendAnalogHkData
(
    void
);

// ****************************************************************************
// (CODE 0xE1) send Digital Adc
//
// Request the data and send the packet out.
//
// Test Cmd = {0x01, 0xE1, 0xE0}
// ****************************************************************************
#define DIGITAL_HK_PCKT_LEN 0x21  // length is 33 bytes (or 21h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;

    uint8_t epsMode;   // [Mode] Full, Normal, Safe, Critical
    uint8_t nBoots_Msb;  //
    uint8_t nBoots_Lsb;  //
    uint8_t nCycles_Msb;  // from BMU/BQ40z50
    uint8_t nCycles_Lsb;  // from BMU/BQ40z50
    uint8_t mpptMode;
    uint8_t heaterMode;  // from BMU
    uint8_t chargingMode;  // from BMU
    uint8_t lastBootReason;  // total 11 bytes

    uint8_t maxBatTemp1_Msb;  // from BMU/BQ40z50
    uint8_t maxBatTemp1_Lsb;  // from BMU/BQ40z50
    uint8_t maxBatTemp2_Msb;  // from BMU/BQ40z50
    uint8_t maxBatTemp2_Lsb;  // from BMU/BQ40z50
    uint8_t minBatTemp1_Msb;  // from BMU/BQ40z50
    uint8_t minBatTemp1_Lsb;  // from BMU/BQ40z50
    uint8_t minBatTemp2_Msb;  // from BMU/BQ40z50
    uint8_t minBatTemp2_Lsb;  // from BMU/BQ40z50
    uint8_t minTempHeaterActivation_Msb;
    uint8_t minTempHeaterActivation_Lsb;
    uint8_t maxTempHeaterDeactivation_Msb;
    uint8_t maxTempHeaterDeactivation_Lsb;  // total 23 bytes

    uint8_t fullModeEnabledOutputs_Msb;
    uint8_t fullModeEnabledOutputs_Lsb;
    uint8_t normalModeEnabledOutputs_Msb;
    uint8_t normalModeEnabledOutputs_Lsb;
    uint8_t safeModeEnabledOutputs_Msb;
    uint8_t safeModeEnabledOutputs_Lsb;
    uint8_t criticalModeEnabledOutputs_Msb;
    uint8_t criticalModeEnabledOutputs_Lsb;

    uint8_t powersource;

    uint8_t checksum;  // total 33 bytes
} digitalHkData_t;

void sendDigitalHkdata
(
    void
);

void getAdcData
(
    void
);

void sendCmd
(
    uint8_t uartPort,
    uint8_t* pcktdata,
    uint8_t pcktLen
);

void initAnalogHkPckt(analogHkData_t* analogHk);
void initDigitalHkPckt(digitalHkData_t* digitalHk);

extern analogHkData_t analogHkDataPckt;
extern digitalHkData_t digitalHkDataPckt;
//extern bool pcuDataReady;
//extern bool bmuDataReady;


#endif /* SENDTELECMD_H_ */
