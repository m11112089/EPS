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
#include <adc.h>
#include <batCharger.h>
#include <batMonitor.h>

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
// (CODE 0xE0) send Analog Adc
//
// Request the data and send the packet out.
//
// Test Cmd = {0x01, 0xE0, 0xE1}
// ****************************************************************************
#define ANALOG_HK_PCKT_LEN 0x18  // length is 24 bytes (or 18h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;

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
    uint8_t batSoc;  // BMU  # total 15 bytes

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

    uint8_t checksum;  // total 26 bytes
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
#define DIGITAL_HK_PCKT_LEN 0x15  // length is 21 bytes (or 15h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;

    uint8_t epsMode;            // from BMU/BQ40z50
    uint8_t nCycles_Msb;        // from BMU/BQ40z50 : Lifetime
    uint8_t nCycles_Lsb;        // from BMU/BQ40z50 : Lifetime
    uint8_t mpptMode;           // from BMU/BQ25798
    uint8_t heaterMode;         // from BMU
    uint8_t chargingMode;       // from BMU  // total 8 bytes

    uint8_t maxBatTemp1_Msb;    // from BMU/BQ40z50 : Lifetime
    uint8_t maxBatTemp1_Lsb;    // from BMU/BQ40z50 : Lifetime
    uint8_t maxBatTemp2_Msb;    // from BMU/BQ40z50 : Lifetime
    uint8_t maxBatTemp2_Lsb;    // from BMU/BQ40z50 : Lifetime
    uint8_t minBatTemp1_Msb;    // from BMU/BQ40z50 : Lifetime
    uint8_t minBatTemp1_Lsb;    // from BMU/BQ40z50 : Lifetime
    uint8_t minBatTemp2_Msb;    // from BMU/BQ40z50 : Lifetime
    uint8_t minBatTemp2_Lsb;    // from BMU/BQ40z50 : Lifetime
    uint8_t minTempHeaterActivation_Msb;
    uint8_t minTempHeaterActivation_Lsb;
    uint8_t maxTempHeaterDeactivation_Msb;
    uint8_t maxTempHeaterDeactivation_Lsb;  // total 20 bytes

    uint8_t fullModeEnabledOutputs_Msb;
    uint8_t fullModeEnabledOutputs_Lsb;
    uint8_t normalModeEnabledOutputs_Msb;
    uint8_t normalModeEnabledOutputs_Lsb;
    uint8_t safeModeEnabledOutputs_Msb;
    uint8_t safeModeEnabledOutputs_Lsb;
    uint8_t criticalModeEnabledOutputs_Msb;
    uint8_t criticalModeEnabledOutputs_Lsb;

    uint8_t checksum;  // total 29 bytes
} digitalHkData_t;

// ****************************************************************************
// Send digital housekeeping package
//
// @brief Prepare and send digital housekeeping.
// @param none
// @return none
// Test Cmd = {0x01, 0xE1, 0xE0}
// ****************************************************************************
void sendDigitalHkdata
(
    void
);

// ****************************************************************************
// Initialize digital housekeeping
//
// @brief Reset digital housekeeping contents.
// @param [digitalHk] .:. the housekeeping variable
// @return none
// ****************************************************************************
void initDigitalHkPckt
(
    digitalHkData_t* digitalHk
);

// ****************************************************************************
// Send digital housekeeping package
//
// @brief Prepare and send digital housekeeping.
// @param none
// @return none
// Test Cmd = {0x01, 0xE0, 0xE1}
// ****************************************************************************
void getAdcData
(
    void
);

// ****************************************************************************
// Initialize analog housekeeping
//
// @brief Reset analog housekeeping contents.
// @param [analogHk] .:. the housekeeping variable
// @return none
// ****************************************************************************
void initAnalogHkPckt
(
    analogHkData_t* analogHk
);

// ****************************************************************************
// Send Cmd or Data package
//
// @brief Send command or data package. This also includes error detection
// computation.
// @param [uartPort] .:. the target uart port
// @param [pcktdata] .:. the message to be sent
// @param [pcktLen] .:. the message size
// @return none
// ****************************************************************************
void sendCmd
(
    uint8_t uartPort,
    uint8_t* pcktdata,
    uint8_t pcktLen
);

//*****************************************************************************
// List of Global variables
//*****************************************************************************
extern analogHkData_t analogHkDataPckt;
extern digitalHkData_t digitalHkDataPckt;

#endif /* SENDTELECMD_H_ */
