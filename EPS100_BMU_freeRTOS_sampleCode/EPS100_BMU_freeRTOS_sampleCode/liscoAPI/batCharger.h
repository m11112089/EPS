/*
 * batCharger.h
 *
 *  Created on: Sep 6, 2023
 *      Author: bensh
 */

#ifndef BATCHARGER_H_
#define BATCHARGER_H_

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <global.h>
#include <bq25798.h>

//*****************************************************************************
// Output power switch ON/OFF
// @brief This enumeration specifies the state of each output power channel.
//*****************************************************************************
/*typedef enum {
    switchON = 1,
    switchOFF = 2,
} switch_status_t;*/

//*****************************************************************************
// Enable Charge
// @brief This enumeration specifies the charging state.
//*****************************************************************************
typedef enum {
    ENABLE_CHARGE = 1,
    DISABLE_CHARGE = 2,
} enable_charge_status_t;

//*****************************************************************************
// Enable Charge
// @brief This enumeration specifies the discharging state.
//*****************************************************************************
typedef enum {
    ENABLE_SHIP_MODE = 1,
    DISABLE_SHIP_MODE = 2,
} ship_mode_t;

//*****************************************************************************
// Enable Charging Current Limiter
// @brief This enumeration specifies the current limiter state.
//*****************************************************************************
typedef enum {
    ENABLE_CURRENT_LIMIT = 1,
    DISABLE_CURRENT_LIMIT = 2,
} enable_current_limit_t;

//*****************************************************************************
// Battery Charger
// @brief This enumeration specifies the target battery charger.
//*****************************************************************************
typedef enum {
    BQ25798_1 = 1,
    BQ25798_2 = 2,
    BQ25798_3 = 3,
} battery_charger_list;

//*****************************************************************************
// Battery Charger Interrupt
// @brief This enumeration specifies the target battery charger.
//*****************************************************************************
typedef enum {
    ENABLE_CHARGER_INTERRUPT = 1,
    DISABLE_CHARGER_INTERRUPT = 2,
    CLEAR_CHARGER_INTERRUPT = 3,
} battery_charger_interrupt_list;

//*****************************************************************************
// charger interrupt
// @brief Enables/Disables battery charger interrupt.
// @param [batCharger] .:. the targer charger
// @return result
//*****************************************************************************
bool chargerInterrupt
(
    uint8_t batCharger,
    uint8_t batInterrupt
);

//*****************************************************************************
// Charger interrupt Initialization
// @brief Initialize battery charger interrupt.
// @param [batCharger] .:. the targer charger
// @return result
//*****************************************************************************
bool initChargerInterrupt
(
    uint8_t batCharger
);

//*****************************************************************************
// Enable Charger
//
// @brief Enables/Disables battery charging mode.
// @param [batCharger] .:. the target charger
// @param [enableState] .:. charging state
// @return TBD
//*****************************************************************************
bool enableBatCharger
(
    uint8_t batCharger,
    uint8_t enableState
);

//*****************************************************************************
// Enable ship mode
//
// @brief Enables/Disables battery charger ship mode.
// @param [batCharger] .:. the target charger
// @param [enableState] .:. ship mode state
// @return TBD
//*****************************************************************************
bool selectShipMode
(
    uint8_t batCharger,
    uint8_t enableState
);

//*****************************************************************************
// Enable current limiter
//
// @brief Enables/Disables battery charger current limiter.
// @param [batCharger] .:. the target charger
// @param [enableState] .:. current limiter state
// @return TBD
//*****************************************************************************
bool enableCurrentLimiter
(
    uint8_t output_channel,
    uint8_t enable_state
);

//*****************************************************************************
// Battery Charger Initialization
//
// @brief At POR (power-on reset), MCU performs initialization of battery
// charger. This includes GPIO pins and charger registers configuration.
// @param NONE
// @return TBD
//*****************************************************************************
bool initBatCharger
(
    uint8_t batCharger
);

#endif /* BATCHARGER_H_ */
