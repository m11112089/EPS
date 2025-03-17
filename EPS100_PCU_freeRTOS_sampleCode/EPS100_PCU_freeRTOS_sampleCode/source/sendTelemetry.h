/*
 * sendTelemetry.h
 *
 *  Created on: Nov 27, 2023
 *      Author: bensh
 */

#ifndef SENDTELEMETRY_H_
#define SENDTELEMETRY_H_

//*****************************************************************************
// INCLUDES
//*****************************************************************************
#include <global.h>
#include <taskCheck.h>
//#include <powerSourceControl.h>
#include <pcuDefaultConfig.h>
#include "FreeRTOS.h"
#include "timers.h"

//*****************************************************************************
// DEFINITIONS
//*****************************************************************************
#define ANALOG_HK_PCKT_LEN 0x1B  // length is 27 bytes (or 1Bh)
#define CONFIG_DATA_PCKT_LEN 0x05  // length is 5 bytes (or 5h)

//*****************************************************************************
// STRUCT
//*****************************************************************************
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
    uint8_t mpptz_current_Lsb;  // PCU

    uint8_t pcu_pcba_temp_Msb;  // PCU
    uint8_t pcu_pcba_temp_Lsb;  // PCU

    uint8_t checksum;
} analogHkData_t;

typedef struct
{
    uint8_t pcktLen;
    uint8_t cmdCode;

    uint8_t input_Channels_Msb;
    uint8_t input_Channels_Lsb;
    uint8_t powersource;
    uint8_t chargerConfig;

    uint8_t checksum;
} configData_t;

typedef struct CALLBACKFUNCTION_T
{
    int (*pfunc)(uint8_t, uint8_t);
    uint8_t channel;
    uint8_t action;
    uint8_t occupied;
} callbackfunction_t;

void timerCallback(TimerHandle_t xTimer);


// ****************************************************************************
// (CODE 0xA1) RST_CMD
// @brief: This command performs SW reset of the board.
// ****************************************************************************
void resetCmd
(
    void
);

// ****************************************************************************
// (CODE 0xB0) CLEAR_HK_CMD
// @brief: This command clears the stored HK data.
// ****************************************************************************
uint8_t clearHkData
(
    void
);

// ****************************************************************************
// (CODE 0xB1) RESTORE_CONFIG
// @brief: This command restores the default configuration.
// ****************************************************************************
uint8_t restoreConfig
(
    void
);

// ****************************************************************************
// (CODE 0xC3) SET_INPUT_CHANNELS
// @brief: This command turns ON/OFF the target input channel with given time
// delay.
// ****************************************************************************
uint8_t setInputChannel
(
    void
);

// ****************************************************************************
// (CODE 0xD0) SET_SOH_PERIOD
// @brief: This command sets the SOH period
// ****************************************************************************
uint8_t setSohPeriod
(
    void
);

// ****************************************************************************
// (CODE 0xD3) SET_CHG_CONFIG
// @brief: This command sets the SOH period
// ****************************************************************************
uint8_t setChgConfig
(
    void
);

// ****************************************************************************
// (CODE 0xE0) GET_ANALOG_HK
// @brief: Returns the current ADC data.
// @param none
// @return none
// ****************************************************************************
void sendAnalogHkData
(
    void
);

// ****************************************************************************
// (CODE 0xE2) GET_CONFIG
// @brief: Returns the current configuration data.
// @param none
// @return none
// ****************************************************************************
void sendConfigData
(
    void
);

// ****************************************************************************
// @brief clears analog housekeeping data.
// @param [analogHk] .:. hk data
// @return none
// ****************************************************************************
void initAnalogHk
(
    analogHkData_t* analogHk
);

// ****************************************************************************
// @brief Send command or data package. This also includes error detection
// computation.
// @param [uartPort] .:. the target uart port
// @param [pcktdata] .:. the message to be sent
// @param [pcktLen] .:. the message size
// @return none
// ****************************************************************************
void sendData
(
    uint8_t uartPort,
    uint8_t* pcktdata,
    uint8_t pcktLen
);

void WatchdogControl(void);

// ****************************************************************************
// EXTERNS
// ****************************************************************************
extern analogHkData_t analogHkDataPckt;
//extern digitalHkData_t digitalHkDataPckt;

#endif /* SENDTELEMETRY_H_ */
