/*
 * bmu_bq40z50.h
 *
 *  Created on: Sep 7, 2023
 *      Author: bensh
 */

#ifndef BMU_BQ40Z50_H_
#define BMU_BQ40Z50_H_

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
    BAT_MONITOR_1 = 1,  // CN27 & CN28
    BAT_MONITOR_2 = 2,  // CN29 & CN32
    BAT_MONITOR_3 = 3,  // CN34 & CN42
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
// Battery Monitor Initialization
//
// @brief This function turns ON or OFF the target battery monitor.
// @param [batMonitor] The target battery monitor (bq40z50_list_t)
// @return NONE
//*****************************************************************************
void batMonitorInit
(
    uint8_t batMonitor
);

//*****************************************************************************
// battery Monitor Enable
//
// @brief This function turns ON or OFF the target battery monitor.
// @param [batMonitor] The target battery monitor (bq40z50_list_t)
// @oaram [enableState] Enable state (bq40z50_enable_status_t)
// @return NONE
//*****************************************************************************
void batMonitorEnable
(
    uint8_t batMonitor,
    uint8_t enableState
);

//*****************************************************************************
// battery Monitor Reset
//
// @brief This function resets the target battery monitor.
// @param [batMonitor] The target battery monitor (bq40z50_list_t)
// @return NONE
//*****************************************************************************
void batMonitorRst
(
    uint8_t batMonitor
);

#endif /* BMU_BQ40Z50_H_ */
