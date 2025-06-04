/*
 * bmu_bq25798.h
 *
 *  Created on: Sep 6, 2023
 *      Author: bensh
 */

#ifndef BMU_BQ25798_H_
#define BMU_BQ25798_H_

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <global.h>
#include <bq25798.h>

//*****************************************************************************
// EN/DIS battery charger
// @brief This enumeration specifies the state of each output power channel.
//*****************************************************************************
typedef enum {
    ENABLE_CHARGE = 1,
    DISABLE_CHARGE = 2,
} enable_charge_status_t;

//*****************************************************************************
// EN/DIS ship mode
// @brief This enumeration specifies the state of each output power channel.
//*****************************************************************************
typedef enum {
    ENABLE_SHIP_MODE = 1,
    DISABLE_SHIP_MODE = 2,
} ship_mode_t;

//*****************************************************************************
// EN/DIS current limit
// @brief This enumeration specifies the state of each output power channel.
//*****************************************************************************
typedef enum {
    ENABLE_CURRENT_LIMIT = 1,
    DISABLE_CURRENT_LIMIT = 2,
} enable_current_limit_t;

//*****************************************************************************
// Target charger
// @brief This enumeration specifies the state of each output power channel.
//*****************************************************************************
typedef enum {
    CHARGER_1 = 1,  // output to CN27
    CHARGER_2 = 2,  // output to CN29
    CHARGER_3 = 3,  // output to CN34
} battery_charger_list;

typedef enum {
    ENABLE_INPUT_CN21,
    DISABLE_INPUT_CN21,
};

//*****************************************************************************
// Battery Charger Initialization
// @brief performs charger initialization.
// @param [charger] The target battery charger.
// @return [result] The initialization result.
//*****************************************************************************
uint8_t batChargerInit(battery_charger_list charger);

//*****************************************************************************
// Battery Charger Current Limiter
// @brief the host can control the charger output current. However this value
//  is limited by ILIM resistor (check the circuit schematic for more details)
// @param [charger] The target battery charger.
// @param [currentLimitState] Current limit state.
// @return [result] The initialization result.
//*****************************************************************************
uint8_t enableCurrentLimiter
(
    uint8_t charger,
    uint8_t currentLimitState
);

//*****************************************************************************
// Battery Charger Ship Mode
// @brief the host can enable/disable ship mode. This function switch off the
//  BMU board output power.
// @param [charger] The target battery charger.
// @param [shipModeState] Ship Mode state.
// @return [result] The initialization result.
//*****************************************************************************
uint8_t selectShipMode
(
    uint8_t charger,
    uint8_t shipModeState
);

uint8_t enableCN21(uint8_t state);

//*****************************************************************************
// EN/DIS Charging
// @brief the host can manually disable battery charging.
// @param [charger] The target battery charger.
// @param [chargingState] Charging state.
// @return [result] The initialization result.
//*****************************************************************************
uint8_t enableBatteryCharging
(
    uint8_t charger,
    uint8_t chargingState
);

#endif /* BMU_BQ25798_H_ */
