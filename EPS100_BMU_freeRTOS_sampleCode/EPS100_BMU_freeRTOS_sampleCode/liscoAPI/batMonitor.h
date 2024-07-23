/*
 * batMonitor.h
 *
 *  Created on: Sep 7, 2023
 *      Author: bensh
 */

#ifndef BATMONITOR_H_
#define BATMONITOR_H_

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <global.h>
#include <bq40z50.h>

//*****************************************************************************
// Battery Monitor List
// @brief This enumeration specifies the each battery monitor on the board..
//*****************************************************************************
typedef enum {
    CN28_BQ40Z50_1 = 1,
    CN32_BQ40Z50_2 = 2,
    CN42_BQ40Z50_3 = 3,
} bq40z50_list_t;

//*****************************************************************************
// Battery Monitor BQ40Z50 Turn ON/OFF
// @brief This enumeration specifies the power state of each battery monitor.
//*****************************************************************************
typedef enum {
    MONITOR_ENABLE = 1,
    MONITOR_DISABLE = 2,
} bq40z50_enable_status_t;

//*****************************************************************************
// battery Monitor Enable
//
// @brief This function turns ON or OFF the target battery monitor.
// @param output_channel :: the target battery monitor (bq40z50_list_t)
// @oaram switch_state :: ON/OFF state (bq40z50_enable_status_t)
// @return NONE
//*****************************************************************************
void batMonitorEnable
(
    uint8_t output_channel,
    uint8_t switch_state
);

//*****************************************************************************
// MSP430 Gpio Initialization for battery monitors
//
// @brief This function turns ON or OFF the target battery monitor.
// @param output_channel :: the target battery monitor (bq40z50_list_t)
// @oaram switch_state :: ON/OFF state (bq40z50_enable_status_t)
// @return NONE
//*****************************************************************************
void rstBatMonitor
(
    void
);

//*****************************************************************************
// Battery Monitor Initialization
//
// @brief This function turns ON or OFF the target battery monitor.
// @param output_channel :: the target battery monitor (bq40z50_list_t)
// @oaram switch_state :: ON/OFF state (bq40z50_enable_status_t)
// @return NONE
//*****************************************************************************
void initBatMonitor
(
    uint8_t batMonitor
);

#endif /* BATMONITOR_H_ */
