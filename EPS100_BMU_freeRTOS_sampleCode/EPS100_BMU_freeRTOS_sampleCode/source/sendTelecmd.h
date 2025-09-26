/*
 * sendTelecmd.h
 *
 *  Created on: Nov 14, 2023
 *      Author: bensh
 */

#ifndef SENDTELECMD_H_
#define SENDTELECMD_H_

//*****************************************************************************
// INCLUDES
//*****************************************************************************
#include <global.h>
#include <msp430_uart.h>
#include <msp430_i2c.h>
#include <taskCheck.h>
#include <adc.h>
#include <batCharger.h>
#include <batMonitor.h>
#include <batHeater.h>
#include <timers.h>
#include "source/printk.h"
#include "liscoDriver/msp430_uart_dma.h"
#include "taskI2cManager.h"

//*****************************************************************************
// DEFINITIONS
//*****************************************************************************
#define ANALOG_HK_PCKT_LEN 0x3F  // length is 63 bytes (or 3Fh)
#define DIGITAL_HK_PCKT_LEN 0x23  // length is 35 bytes (or 23h)
#define CONFIG_DATA_PCKT_LEN 0x13  // length is 19 bytes (or 13h)

//*****************************************************************************
// STRUCTS
//*****************************************************************************
typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;

    uint8_t pack1_voltage_Msb;  // BMU
    uint8_t pack1_voltage_Lsb;  // BMU
    uint8_t pack1Cell1_voltage_Msb;  // BMU
    uint8_t pack1Cell1_voltage_Lsb;  // BMU
    uint8_t pack1Cell2_voltage_Msb;  // BMU
    uint8_t pack1Cell2_voltage_Lsb;  // BMU
    uint8_t pack1Cell3_voltage_Msb;  // BMU
    uint8_t pack1Cell3_voltage_Lsb;  // BMU
    uint8_t pack1Cell4_voltage_Msb;  // BMU
    uint8_t pack1Cell4_voltage_Lsb;  // BMU
    uint8_t pack1_current_Msb;  // BMU
    uint8_t pack1_current_Lsb;  // BMU
    uint8_t pack1Heater_voltage_Msb;  // BMU
    uint8_t pack1Heater_voltage_Lsb;  // BMU
    uint8_t pack1Heater_current_Msb;  // BMU
    uint8_t pack1Heater_current_Lsb;  // BMU
    uint8_t pack1Temp1_Msb;  // BMU
    uint8_t pack1Temp1_Lsb;  // BMU
    uint8_t pack1Temp2_Msb;  // BMU
    uint8_t pack1Temp2_Lsb;  // BMU   # total 22 bytes

    uint8_t pack2_voltage_Msb;  // BMU
    uint8_t pack2_voltage_Lsb;  // BMU
    uint8_t pack2Cell1_voltage_Msb;  // BMU
    uint8_t pack2Cell1_voltage_Lsb;  // BMU
    uint8_t pack2Cell2_voltage_Msb;  // BMU
    uint8_t pack2Cell2_voltage_Lsb;  // BMU
    uint8_t pack2Cell3_voltage_Msb;  // BMU
    uint8_t pack2Cell3_voltage_Lsb;  // BMU
    uint8_t pack2Cell4_voltage_Msb;  // BMU
    uint8_t pack2Cell4_voltage_Lsb;  // BMU
    uint8_t pack2_current_Msb;  // BMU
    uint8_t pack2_current_Lsb;  // BMU
    uint8_t pack2Heater_voltage_Msb;  // BMU
    uint8_t pack2Heater_voltage_Lsb;  // BMU
    uint8_t pack2Heater_current_Msb;  // BMU
    uint8_t pack2Heater_current_Lsb;  // BMU
    uint8_t pack2Temp1_Msb;  // BMU
    uint8_t pack2Temp1_Lsb;  // BMU
    uint8_t pack2Temp2_Msb;  // BMU
    uint8_t pack2Temp2_Lsb;  // BMU   # total 42 bytes

    uint8_t pack3_voltage_Msb;  // BMU
    uint8_t pack3_voltage_Lsb;  // BMU
    uint8_t pack3Cell1_voltage_Msb;  // BMU
    uint8_t pack3Cell1_voltage_Lsb;  // BMU
    uint8_t pack3Cell2_voltage_Msb;  // BMU
    uint8_t pack3Cell2_voltage_Lsb;  // BMU
    uint8_t pack3Cell3_voltage_Msb;  // BMU
    uint8_t pack3Cell3_voltage_Lsb;  // BMU
    uint8_t pack3Cell4_voltage_Msb;  // BMU
    uint8_t pack3Cell4_voltage_Lsb;  // BMU
    uint8_t pack3_current_Msb;  // BMU
    uint8_t pack3_current_Lsb;  // BMU
    uint8_t pack3Heater_voltage_Msb;  // BMU
    uint8_t pack3Heater_voltage_Lsb;  // BMU
    uint8_t pack3Heater_current_Msb;  // BMU
    uint8_t pack3Heater_current_Lsb;  // BMU
    uint8_t pack3Temp1_Msb;  // BMU
    uint8_t pack3Temp1_Lsb;  // BMU
    uint8_t pack3Temp2_Msb;  // BMU
    uint8_t pack3Temp2_Lsb;  // BMU   # total 62 bytes

    uint8_t bmuPcbTemp_Msb;  // BMU
    uint8_t bmuPcbTemp_Lsb;  // BMU   # total 64 bytes

    uint8_t checksum;  // total 65 bytes
} analogHkData_t;

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;

    uint8_t epsMode;

    uint8_t pack1_soc;
    uint8_t pack1_nCycles_Msb;
    uint8_t pack1_nCycles_Lsb;
    uint8_t pack1_maxTemp1_Msb;
    uint8_t pack1_maxTemp1_Lsb;
    uint8_t pack1_maxTemp2_Msb;
    uint8_t pack1_maxTemp2_Lsb;
    uint8_t pack1_minTemp1_Msb;
    uint8_t pack1_minTemp1_Lsb;
    uint8_t pack1_minTemp2_Msb;
    uint8_t pack1_minTemp2_Lsb;  // total 14 bytes

    uint8_t pack2_soc;
    uint8_t pack2_nCycles_Msb;
    uint8_t pack2_nCycles_Lsb;
    uint8_t pack2_maxTemp1_Msb;
    uint8_t pack2_maxTemp1_Lsb;
    uint8_t pack2_maxTemp2_Msb;
    uint8_t pack2_maxTemp2_Lsb;
    uint8_t pack2_minTemp1_Msb;
    uint8_t pack2_minTemp1_Lsb;
    uint8_t pack2_minTemp2_Msb;
    uint8_t pack2_minTemp2_Lsb;  // total 25 bytes

    uint8_t pack3_soc;
    uint8_t pack3_nCycles_Msb;
    uint8_t pack3_nCycles_Lsb;
    uint8_t pack3_maxTemp1_Msb;
    uint8_t pack3_maxTemp1_Lsb;
    uint8_t pack3_maxTemp2_Msb;
    uint8_t pack3_maxTemp2_Lsb;
    uint8_t pack3_minTemp1_Msb;
    uint8_t pack3_minTemp1_Lsb;
    uint8_t pack3_minTemp2_Msb;
    uint8_t pack3_minTemp2_Lsb;  // total 36 bytes

    uint8_t checksum;  // total 37 bytes
} digitalHkData_t;

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;

    uint8_t chargerConfig;
    uint8_t pack1_currentLimit_Msb;
    uint8_t pack1_currentLimit_Lsb;
    uint8_t pack2_currentLimit_Msb;
    uint8_t pack2_currentLimit_Lsb;
    uint8_t pack3_currentLimit_Msb;
    uint8_t pack3_currentLimit_Lsb;  // total 9 bytes

    uint8_t heaterConfig;
    uint8_t heater_minTempActivation_Msb;
    uint8_t heater_minTempActivation_Lsb;
    uint8_t heater_maxTempDeactivation_Msb;
    uint8_t heater_maxTempDeactivation_Lsb;  // total 14 bytes

    uint8_t nrmlModeVoltageThreshold_Msb;
    uint8_t nrmlModeVoltageThreshold_Lsb;
    uint8_t safeModeVoltageThreshold_Msb;
    uint8_t safeModeVoltageThreshold_Lsb;
    uint8_t crtcModeVoltageThreshold_Msb;
    uint8_t crtcModeVoltageThreshold_Lsb;  // total 20 bytes

    uint8_t checksum;  // total 21 bytes
} configData_t;


//*****************************************************************************
// List of Enumerations
//*****************************************************************************
typedef enum {
    FULL_MODE       = 0x00,
    NORMAL_MODE     = 0x20,
    SAFE_MODE       = 0x40,
    CRITICAL_MODE   = 0x60,
    INIT_MODE       = 0x80,
} batteryModeList_t;

// ****************************************************************************
// sendData
// @brief Send command or data package. This also includes error detection
// computation.
// @param [uartPort] .:. the target uart port
// @param [pcktdata] .:. the message to be sent
// @param [pcktLen] .:. the message size
// @return none
// ****************************************************************************
uint8_t sendData
(
    uint8_t uartPort,
    uint8_t* pcktdata,
    uint8_t pcktLen
);

// ****************************************************************************
// (CODE 0xA1) Reset Boards
// @brief performs SW reset of all boards.
// @test_cmd
// - {0x01, 0xA1, 0xA0}
// ****************************************************************************
uint8_t resetCmd
(
    void
);

// ****************************************************************************
// (CODE 0xB0) Clear HK data
// @brief clears all stored Hk data (including Analog and Digital).
// @test_cmd
// - {0x01, 0xB0, 0xB1}
// ****************************************************************************
uint8_t clearHkCmd
(
    void
);

// ****************************************************************************
// (CODE 0xB1) Restore PDU to default configuration
// @brief restore to default configuration
// @test_cmd
// - {0x01, 0xB1, 0xB0}
// ****************************************************************************
uint8_t restoreConfigCmd
(
    void
);

// ****************************************************************************
// (CODE 0xC1) Set heater with time delay
// @brief sets the target battery heater.
// @test_cmd
// - {0x04, 0xC1, 0x00, 0x80, 0xFF, 0xBA}
// ****************************************************************************
uint8_t setHeaterCmd
(
    void
);

// ****************************************************************************
// (CODE 0xD0) Set SOH period
// @brief Configure self-health check timer, also updates ADC measurements.
// ****************************************************************************
uint8_t setSohPeriod
(
    void
);

// ****************************************************************************
// (CODE 0xD1), SET HEATER CONFIG
// @brief Configures heater controller configuration
// ****************************************************************************
uint8_t setHeaterConfig
(
    void
);

// ****************************************************************************
// (CODE 0xD2), SET OPERATIONAL MODES
// @brief This cmd set EPS100 voltage thresholds. These values are used to
//      determine EPS100 operation conditions (for example, some of switchable
//      outputs are disabled).
// ****************************************************************************
uint8_t setOperationalMode
(
    void
);

// ****************************************************************************
// (CODE 0xD3) SET CHARGING CONFIG
// @brief Update charging config
// ****************************************************************************
uint8_t setChargingConfig
(
    void
);

// ****************************************************************************
// Get ADC data
// @brief Prepare and send analog housekeeping.
// @param none
// @return none
// ****************************************************************************
uint8_t getAdcData
(
    void
);

// ****************************************************************************
// Initialize analog housekeeping
// @brief Reset analog housekeeping contents.
// @param [analogHk] .:. the housekeeping variable
// @return none
// ****************************************************************************
void initAnalogHkPckt
(
    analogHkData_t* analogHk
);

// ****************************************************************************
// Send digital housekeeping package
// @brief Prepare and send digital housekeeping.
// @param none
// @return none
// ****************************************************************************
uint8_t getDigitalHkdata
(
    void
);

// ****************************************************************************
// Initialize digital housekeeping
// @brief Reset digital housekeeping contents.
// @param [digitalHk] .:. the housekeeping variable
// @return none
// ****************************************************************************
void initDigitalHkPckt
(
    digitalHkData_t* digitalHk
);

// ****************************************************************************
// Send configuration data.
// @brief Prepare and send BMU configuration data.
// @param none
// @return none
// ****************************************************************************
uint8_t getConfigData
(
    void
);



//*****************************************************************************
//
// Timer callback function
//
//*****************************************************************************


typedef struct CALLBACKFUNCTION_T
{
    uint8_t (*pfunc)(uint8_t, uint8_t);
    uint8_t channel;
    uint8_t action;
    uint8_t occupied;
} callbackfunction_t;


void timerCallback(TimerHandle_t xTimer);

//*****************************************************************************
// List of Global variables
//*****************************************************************************
extern analogHkData_t analogHkDataPckt;
extern digitalHkData_t digitalHkDataPckt;
extern configData_t bmuConfig;


#endif /* SENDTELECMD_H_ */
