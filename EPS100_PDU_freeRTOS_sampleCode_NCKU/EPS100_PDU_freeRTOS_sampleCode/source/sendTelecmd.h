/**
 * ************************************************************************
 * 
 * @file sendTelecmd.h
 * @brief This file contains functions of the UART debug utility.
 * @author Wayne Lee
 * @date 2024-08-16 (Created: 2023-11-14)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef SENDTELECMD_H_
#define SENDTELECMD_H_


// List of Includes
#include "FreeRTOS.h"
#include "timers.h"
#include "liscoDriver/msp430_i2c.h"
#include "liscoDriver/msp430_uart.h"
#include "source/global.h"
#include "source/adc.h"
#include "source/pduPowerDistributionControl.h"
#include "source/taskCheck.h"
#include "source/taskPcu.h"
#include "source/pduDefaultConfig.h"
#include "source/taskSoh.h"

#define PROCESS_SWITCH(data, en, bit, func, id) \
    if (((data) & (1 << (bit))) && ((en) & (1 << (bit)))) { \
        func((id), SWITCH_ON); \
    } else { \
        func((id), SWITCH_OFF); \
    }


// List of Enumerations
typedef enum {
    CRITICAL_MODE = 0x00,
    SAFE_MODE     = 0x20,
    NORMAL_MODE   = 0x40,
    FULL_MODE     = 0x60,
    INIT_MODE     = 0x80,
} batteryModeList_t;

/* Defined in msp430_uart.h */
//typedef enum {
//    A0_UART = 0,
//    A1_UART = 1,
//    A2_UART = 2,
//    A3_UART = 3,
//} uart_BaseAddress_t;

// List of Functions
/**
 * ************************************************************************
 * @brief Reset the boards. (code: 0xA1)
 * @details This function performs SW reset of all boards.
 * @author 
 * @date 2024-08-16
 * 
 * ************************************************************************
 * 
 * @param[in] none
 * 
 * @return none
 * 
 * @todo Implement the function.
 * 
 * ************************************************************************
 */
void resetCmd(void);

// ****************************************************************************
// (CODE 0xB0) Clear HK data
// @brief clears all stored Hk data (including Analog and Digital).
// @test_cmd
// - {0x01, 0xB0, 0xB1}
// ****************************************************************************
void clearHkCmd
(
    void
);

// ****************************************************************************
// (CODE 0xB1) Restore PDU to default configuration
// @brief restore to default configuration
// @test_cmd
// - {0x01, 0xB1, 0xB0}
// ****************************************************************************
void restoreConfig
(
    void
);

// ****************************************************************************
// (CODE 0xC1) Set heater with time delay
// @brief sets the target battery heater.
// @test_cmd
// - {0x04, 0xC1, 0x00, 0x80, 0xFF, 0xBA}
// ****************************************************************************
#define SET_HEATER_PCKT_LEN 0x04  // length is 4 bytes (or 04h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t targetHeater;
    uint8_t heaterState;
    uint8_t heaterDelay;
    uint8_t checksum;
} setHeaterCmd_t;

typedef struct CALLBACKFUNCTION_T
{
    uint8_t (*pfunc)(uint8_t, uint8_t);
    uint8_t channel;
    uint8_t action;
    uint8_t occupied;
} callbackfunction_t;

void timerCallback(TimerHandle_t xTimer);

void setHeaterCmd(const uint8_t *buffer_value);

// ****************************************************************************
// (CODE 0xC3) Set input channel with time delay
//
// @brief sets the target solar panel input channel.
// @action
// - Send SET_INPUT_CMD
// @test_cmd
// - {0x04, 0xC3, 0x00, 0x00, 0x00, 0x00}
// ****************************************************************************
#define SET_INPUT_PCKT_LEN 0x04  // length is 4 bytes (or 04h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t targetInput;
    uint8_t inputState;
    uint8_t inputDelay;
    uint8_t checksum;
} setInputCmd_t;

void setInputCmd(const uint8_t *buffer_value);

// ****************************************************************************
// (CODE 0xC4) Set all output channels
// @brief sets all outpus channels.
// @test_cmd
// - {0x03, 0xC4, 0xFF, 0xFF, 0x00}
// ****************************************************************************
void setAllOutputCmd(const uint8_t *buffer_value);

// ****************************************************************************
// (CODE 0xC5) Set output channel with time delay
// @brief sets the target output channel.
// @test_cmd
// - {0x04, 0xC5, 0x00, 0x00, 0x00, 0x00}
// ****************************************************************************
void setOutputCmd(const uint8_t *buffer_value);

// ****************************************************************************
// (CODE 0xD0) Set SOH period
// @brief Configure self-health check timer, also updates ADC measurements.
// ****************************************************************************
#define SET_SOH_TIMER_LEN 0x02

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t sohPeriod;
    uint8_t checksum;
} setSohTimer_t;

void setSohPeriod(const uint8_t *buffer_value);

// ****************************************************************************
// (CODE 0xD1), SET HEATER CONFIG
// @brief configures heater controller configuration
// @test_cmd
// - {0x06, 0xD1, 0x00, 0x00, 0x00, 0x00, 0x00, 0x25}
// ****************************************************************************
#define HEATER_CONFIG_PCKT_LEN 0x06  // length is 8 bytes (or 08h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t heaterConfig;
    uint8_t minTempHeaterActivation_Msb;
    uint8_t minTempHeaterActivation_Lsb;
    uint8_t maxTempHeaterDeactivation_Msb;
    uint8_t maxTempHeaterDeactivation_Lsb;
    uint8_t checksum;
} heaterConfig_t;

void setHeaterConfig
(
    const uint8_t *buffer_value
);

// ****************************************************************************
// (CODE 0xD2), SET OPERATIONAL MODES
// @brief This cmd set EPS100 voltage thresholds. These values are used to
//      determine EPS100 operation conditions (for example, some of switchable
//      outputs are disabled).
// @test_cmd
// - {0x09, 0x25, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2C}
// ****************************************************************************
void setOperationalMode(const uint8_t *buffer_value);

// ****************************************************************************
// (CODE 0xD3) SET CHARGING CONFIG
// @brief Update charging config
// @test_cmd
// - {0x02, 0x75, 0x00, 0x77}
// ****************************************************************************
#define CHG_CONFIG_PCKT_LEN 0x0B  // length is 11 bytes (or 0Bh)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t inChannel_Msb;
    uint8_t inChannel_Lsb;
    uint8_t powerSource;
    uint8_t chargerConfig;
    uint8_t charger1CurrentLim_Msb;
    uint8_t charger1CurrentLim_Lsb;
    uint8_t charger2CurrentLim_Msb;
    uint8_t charger2CurrentLim_Lsb;
    uint8_t charger3CurrentLim_Msb;
    uint8_t charger3CurrentLim_Lsb;
    uint8_t checksum;
} chgConfig_t;

void setChargingConfig(const uint8_t *buffer_value);

// ****************************************************************************
// (CODE 0xE0) send Analog Adc
// @brief Send analog housekeeping.
// @test_cmd
// - {0x01, 0xE0, 0xE1}
// ****************************************************************************
#define ANALOG_HK_PCKT_LEN 0x9B // length is 155 bytes (or 9Bh)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;

    uint8_t spx_voltage_Msb;  // PCU
    uint8_t spx_voltage_Lsb;  // PCU
    uint8_t spx_current_Msb;  // PCU
    uint8_t spx_current_Lsb;  // PCU
    uint8_t mpptx_voltage_Msb;  // PCU
    uint8_t mpptx_voltage_Lsb;  // PCU
    uint8_t mpptx_current_Msb;  // PCU
    uint8_t mpptx_current_Lsb;  // PCU

    uint8_t spy_voltage_Msb;  // PCU
    uint8_t spy_voltage_Lsb;  // PCU
    uint8_t spy_current_Msb;  // PCU
    uint8_t spy_current_Lsb;  // PCU
    uint8_t mppty_voltage_Msb;  // PCU
    uint8_t mppty_voltage_Lsb;  // PCU
    uint8_t mppty_current_Msb;  // PCU
    uint8_t mppty_current_Lsb;  // PCU

    uint8_t spz_voltage_Msb;  // PCU
    uint8_t spz_voltage_Lsb;  // PCU
    uint8_t spz_current_Msb;  // PCU
    uint8_t spz_current_Lsb;  // PCU
    uint8_t mpptz_voltage_Msb;  // PCU
    uint8_t mpptz_voltage_Lsb;  // PCU
    uint8_t mpptz_current_Msb;  // PCU
    uint8_t mpptz_current_Lsb;  // PCU  # total 26 bytes

    uint8_t CN30SW1_3V3_voltage_Msb; //
    uint8_t CN30SW1_3V3_voltage_Lsb; //
    uint8_t CN30SW2_3V3_voltage_Msb; //
    uint8_t CN30SW2_3V3_voltage_Lsb; //
    uint8_t CN30SW3_3V3_voltage_Msb; //
    uint8_t CN30SW3_3V3_voltage_Lsb; //
    uint8_t CN37SW4_3V3_voltage_Msb; //
    uint8_t CN37SW4_3V3_voltage_Lsb; //
    uint8_t CN30SW1_5V_voltage_Msb; //
    uint8_t CN30SW1_5V_voltage_Lsb; //
    uint8_t CN30SW2_5V_voltage_Msb; //
    uint8_t CN30SW2_5V_voltage_Lsb; //
    uint8_t CN30SW3_5V_voltage_Msb; //
    uint8_t CN30SW3_5V_voltage_Lsb; //
    uint8_t CN38SW4_5V_voltage_Msb; //
    uint8_t CN38SW4_5V_voltage_Lsb; //
    uint8_t CN33SW1_12V_voltage_Msb; //
    uint8_t CN33SW1_12V_voltage_Lsb; //
    uint8_t CN35SW2_12V_voltage_Msb; //
    uint8_t CN35SW2_12V_voltage_Lsb; //
    uint8_t CN39ALW1_3V3_voltage_Msb; //
    uint8_t CN39ALW1_3V3_voltage_Lsb; //
    uint8_t CN31ALW2_3V3_voltage_Msb; //
    uint8_t CN31ALW2_3V3_voltage_Lsb; //
    uint8_t CN36ALW1_5V_voltage_Msb; //
    uint8_t CN36ALW1_5V_voltage_Lsb; //
    uint8_t CN31ALW2_5V_voltage_Msb; //
    uint8_t CN31ALW2_5V_voltage_Lsb; //
    uint8_t CN26ALW1_VBAT_voltage_Msb; //
    uint8_t CN26ALW1_VBAT_voltage_Lsb; //
    uint8_t CN31ALW2_VBAT_voltage_Msb; //
    uint8_t CN31ALW2_VBAT_voltage_Lsb; //  # total 58 bytes

    uint8_t CN30SW1_3V3_current_Msb; //
    uint8_t CN30SW1_3V3_current_Lsb; //
    uint8_t CN30SW2_3V3_current_Msb; //
    uint8_t CN30SW2_3V3_current_Lsb; //
    uint8_t CN30SW3_3V3_current_Msb; //
    uint8_t CN30SW3_3V3_current_Lsb; //
    uint8_t CN37SW4_3V3_current_Msb; //
    uint8_t CN37SW4_3V3_current_Lsb; //

    uint8_t CN30SW1_5V_current_Msb; //
    uint8_t CN30SW1_5V_current_Lsb; //
    uint8_t CN30SW2_5V_current_Msb; //
    uint8_t CN30SW2_5V_current_Lsb; //
    uint8_t CN30SW3_5V_current_Msb; //
    uint8_t CN30SW3_5V_current_Lsb; //
    uint8_t CN38SW4_5V_current_Msb; //
    uint8_t CN38SW4_5V_current_Lsb; //

    uint8_t CN33SW1_12V_current_Msb; //
    uint8_t CN33SW1_12V_current_Lsb; //
    uint8_t CN35SW2_12V_current_Msb; //
    uint8_t CN35SW2_12V_current_Lsb; //
    uint8_t CN39ALW1_3V3_current_Msb; //
    uint8_t CN39ALW1_3V3_current_Lsb; //
    uint8_t CN31ALW2_3V3_current_Msb; //
    uint8_t CN31ALW2_3V3_current_Lsb; //

    uint8_t CN36ALW1_5V_current_Msb; //
    uint8_t CN36ALW1_5V_current_Lsb; //
    uint8_t CN31ALW2_5V_current_Msb; //
    uint8_t CN31ALW2_5V_current_Lsb; //
    uint8_t CN26ALW1_VBAT_current_Msb; //
    uint8_t CN26ALW1_VBAT_current_Lsb; //
    uint8_t CN31ALW2_VBAT_current_Msb; //
    uint8_t CN31ALW2_VBAT_current_Lsb; //  # total 90 bytes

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
    uint8_t pack1Temp2_Lsb;  // BMU   # total 110 bytes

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
    uint8_t pack2Temp2_Lsb;  // BMU   # total 130 bytes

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
    uint8_t pack3Temp2_Lsb;  // BMU   # total 150 bytes

    uint8_t pcuPcbTemp_Msb;  // BMU
    uint8_t pcuPcbTemp_Lsb;  // BMU
    uint8_t pduPcbTemp_Msb;  // BMU
    uint8_t pduPcbTemp_Lsb;  // BMU
    uint8_t bmuPcbTemp_Msb;  // BMU
    uint8_t bmuPcbTemp_Lsb;  // BMU   # total 156 bytes

    uint8_t checksum;  //  # total 157 bytes
} analogHkData_t;

void sendAnalogHkData
(
    void
);

// ****************************************************************************
// (CODE 0xE1) send Digital Adc
// @brief Send digital housekeeping.
// @test_cmd
// - {0x01, 0xE1, 0xE0}
// ****************************************************************************
#define DIGITAL_HK_PCKT_LEN 0x4A  // length is 74 bytes (or 4Ah)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;

    uint8_t epsMode;
    uint8_t nBoots_Msb;  //
    uint8_t nBoots_Lsb;  //
    uint8_t lastBootReason;
    uint8_t RSVD_1;
    uint8_t RSVD_2;
    uint8_t RSVD_3;
    uint8_t RSVD_4;

    uint8_t pack1_soc;
    uint8_t pack1_nCycles_Msb;
    uint8_t pack1_nCycles_Lsb;
    uint8_t pack1maxBatTemp1_Msb;  // from BMU/BQ40z50
    uint8_t pack1maxBatTemp1_Lsb;  // from BMU/BQ40z50
    uint8_t pack1maxBatTemp2_Msb;  // from BMU/BQ40z50
    uint8_t pack1maxBatTemp2_Lsb;  // from BMU/BQ40z50
    uint8_t pack1minBatTemp1_Msb;  // from BMU/BQ40z50
    uint8_t pack1minBatTemp1_Lsb;  // from BMU/BQ40z50
    uint8_t pack1minBatTemp2_Msb;  // from BMU/BQ40z50
    uint8_t pack1minBatTemp2_Lsb;  // from BMU/BQ40z50

    uint8_t pack2_soc;
    uint8_t pack2_nCycles_Msb;
    uint8_t pack2_nCycles_Lsb;
    uint8_t pack2maxBatTemp1_Msb;  // from BMU/BQ40z50
    uint8_t pack2maxBatTemp1_Lsb;  // from BMU/BQ40z50
    uint8_t pack2maxBatTemp2_Msb;  // from BMU/BQ40z50
    uint8_t pack2maxBatTemp2_Lsb;  // from BMU/BQ40z50
    uint8_t pack2minBatTemp1_Msb;  // from BMU/BQ40z50
    uint8_t pack2minBatTemp1_Lsb;  // from BMU/BQ40z50
    uint8_t pack2minBatTemp2_Msb;  // from BMU/BQ40z50
    uint8_t pack2minBatTemp2_Lsb;  // from BMU/BQ40z50

    uint8_t pack3_soc;
    uint8_t pack3_nCycles_Msb;
    uint8_t pack3_nCycles_Lsb;
    uint8_t pack3maxBatTemp1_Msb;  // from BMU/BQ40z50
    uint8_t pack3maxBatTemp1_Lsb;  // from BMU/BQ40z50
    uint8_t pack3maxBatTemp2_Msb;  // from BMU/BQ40z50
    uint8_t pack3maxBatTemp2_Lsb;  // from BMU/BQ40z50
    uint8_t pack3minBatTemp1_Msb;  // from BMU/BQ40z50
    uint8_t pack3minBatTemp1_Lsb;  // from BMU/BQ40z50
    uint8_t pack3minBatTemp2_Msb;  // from BMU/BQ40z50
    uint8_t pack3minBatTemp2_Lsb;  // from BMU/BQ40z50

    uint8_t nLatchUps_3V3_Sw1_Msb;
    uint8_t nLatchUps_3V3_Sw1_Lsb;
    uint8_t nLatchUps_3V3_Sw2_Msb;
    uint8_t nLatchUps_3V3_Sw2_Lsb;
    uint8_t nLatchUps_3V3_Sw3_Msb;
    uint8_t nLatchUps_3V3_Sw3_Lsb;
    uint8_t nLatchUps_3V3_Sw4_Msb;
    uint8_t nLatchUps_3V3_Sw4_Lsb;
    uint8_t nLatchUps_5V_Sw1_Msb;
    uint8_t nLatchUps_5V_Sw1_Lsb;
    uint8_t nLatchUps_5V_Sw2_Msb;
    uint8_t nLatchUps_5V_Sw2_Lsb;
    uint8_t nLatchUps_5V_Sw3_Msb;
    uint8_t nLatchUps_5V_Sw3_Lsb;
    uint8_t nLatchUps_5V_Sw4_Msb;
    uint8_t nLatchUps_5V_Sw4_Lsb;
    uint8_t nLatchUps_12V_Sw1_Msb;
    uint8_t nLatchUps_12V_Sw1_Lsb;
    uint8_t nLatchUps_12V_Sw2_Msb;
    uint8_t nLatchUps_12V_Sw2_Lsb;
    uint8_t nLatchUps_3V3_Alw1_Msb;
    uint8_t nLatchUps_3V3_Alw1_Lsb;
    uint8_t nLatchUps_3V3_Alw2_Msb;
    uint8_t nLatchUps_3V3_Alw2_Lsb;
    uint8_t nLatchUps_5V_Alw1_Msb;
    uint8_t nLatchUps_5V_Alw1_Lsb;
    uint8_t nLatchUps_5V_Alw2_Msb;
    uint8_t nLatchUps_5V_Alw2_Lsb;
    uint8_t nLatchUps_Unreg_Alw1_Msb;
    uint8_t nLatchUps_Unreg_Alw1_Lsb;
    uint8_t nLatchUps_Unreg_Alw2_Msb;
    uint8_t nLatchUps_Unreg_Alw2_Lsb;

    uint8_t checksum;  // total 76 bytes
} digitalHkData_t;

void getDigitalHkdata
(
    void
);

// ****************************************************************************
// (CODE 0xE2) Get configuration data
// @brief Send configuration data.
// @test_cmd
// - {0x01, 0xE2, 0xE3}
// ****************************************************************************
#define CONFIG_DATA_PCKT_LEN 0x22  // length is 34 bytes (or 22h)

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;

    // PCU board Config (4 bytes)
    uint8_t input_Channels_Msb;
    uint8_t input_Channels_Lsb;
    uint8_t powersource;
    uint8_t chargerConfig;

    // BMU board Config (9 bytes)
    uint8_t charger1_current_Msb;
    uint8_t charger1_current_Lsb;
    uint8_t charger2_current_Msb;
    uint8_t charger2_current_Lsb;
    uint8_t charger3_current_Msb;
    uint8_t charger3_current_Lsb;
    uint8_t heaterConfig;
    uint8_t minTempHeaterActivation_Msb;
    uint8_t minTempHeaterActivation_Lsb;
    uint8_t maxTempHeaterDeactivation_Msb;
    uint8_t maxTempHeaterDeactivation_Lsb;

    // PDU board Config (18 bytes)
    uint8_t nrmlModeVoltageThreshold_Msb;
    uint8_t nrmlModeVoltageThreshold_Lsb;
    uint8_t safeModeVoltageThreshold_Msb;
    uint8_t safeModeVoltageThreshold_Lsb;
    uint8_t crtcModeVoltageThreshold_Msb;
    uint8_t crtcModeVoltageThreshold_Lsb;
    uint8_t RSVD_1;
    uint8_t outputChannelController;
    uint8_t fullModeOutputConfig_Msb;
    uint8_t fullModeOutputConfig_Lsb;
    uint8_t nrmlModeOutputConfig_Msb;
    uint8_t nrmlModeOutputConfig_Lsb;
    uint8_t safeModeOutputConfig_Msb;
    uint8_t safeModeOutputConfig_Lsb;
    uint8_t ctrcModeOutputConfig_Msb;
    uint8_t ctrcModeOutputConfig_Lsb;
    uint8_t initModeOutputConfig_Msb;
    uint8_t initModeOutputConfig_Lsb;

    uint8_t checksum;  // total 33 bytes
} configData_t;

void getConfigData
(
    void
);

// ****************************************************************************
// (CODE 0xE3) Get EPS version
// @brief Send analog housekeeping.
// @test_cmd
// - {0x01, 0xE3, 0xE2}
// ****************************************************************************
#define EPS_VERSION_PCKT_LEN 0x03

typedef struct {
    uint8_t pcktLen;
    uint8_t cmdCode;
    uint8_t epsHwVersion;
    uint8_t epsSwVersion;
    uint8_t checksum;
} epsVersion_t;

void getVersion
(
    void
);

// ****************************************************************************
// @brief Prepare and send analog housekeeping.
// @param none
// @return none
// ****************************************************************************
void getAdcData
(
    void
);


/**
 * ************************************************************************
 * @brief Send command or data package. It includes error detection 
 *  computation.
 * @author bensh / Wayne Lee
 * @date 2024-08-16
 * 
 * ************************************************************************
 * 
 * @param[in] uartPort : the target uart port
 * @param[in] pcktdata : the message to be sent
 * @param[in] pcktLen : the message size
 * 
 * @return none
 * 
 * @todo 
 * 
 * ************************************************************************
 */
void sendData(
    // uart_BaseAddress_t uartPort,
    uint8_t uartPort,
    uint8_t* pcktdata,
    uint8_t pcktLen
);

// ****************************************************************************
// @brief Reset analog housekeeping contents.
// @param [analogHk] .:. the housekeeping variable
// @return none
// ****************************************************************************
void initAnalogHkPckt
(
    analogHkData_t* analogHk
);

// ****************************************************************************
// @brief Reset digital housekeeping contents.
// @param [digitalHk] .:. the housekeeping variable
// @return none
// ****************************************************************************
void initDigitalHkPckt(digitalHkData_t* digitalHk);



// ****************************************************************************
// @brief This is the function that would open/close the output port based on the criteria of 0xC4 and 0xD2
//        It is used inside the taskSOH function
// @param none
// @return none
// ****************************************************************************
void setOutputWorkHorse(void);


void WatchdogControl(const uint8_t *buffer_value);

// List of Variables
extern analogHkData_t analogHkDataPckt;
extern digitalHkData_t digitalHkDataPckt;
extern configData_t pduConfig;
extern epsVersion_t epsVersion;


#endif 
