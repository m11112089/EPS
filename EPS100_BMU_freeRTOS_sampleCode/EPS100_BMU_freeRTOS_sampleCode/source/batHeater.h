/*
 * batHeater.h
 *
 *  Created on: Dec 19, 2023
 *      Author: bensh
 */

#ifndef LISCOAPI_BATHEATER_H_
#define LISCOAPI_BATHEATER_H_

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <global.h>

#define MIN_VALID_TEMP 2081  // -65 deg
#define MAX_VALID_TEMP 3981  // 125 deg

//*****************************************************************************
// Battery Pack
// @brief This enumeration specifies the target battery pack.
//*****************************************************************************
typedef enum {
    PACK_1 = 1,
    PACK_2 = 2,
    PACK_3 = 3,
} pack_list_t;

//*****************************************************************************
// Enable Heater
// @brief This enumeration specifies the heater status.
//*****************************************************************************
typedef enum {
    TURN_ON_HEATER = 1,
    TURN_OFF_HEATER = 2,
    AUTO_HEATER = 3,
} heater_status_list_t;

//*****************************************************************************
// Enable Heater
// @brief Turns ON/OFF heater of the target battery pack.
// @param batPack .:. the target battery pack (pack_list_t)
// @param heaterStatus .:. the heater status (ON/OFF) or AUTO mode.
//  (heater_status_list_t)
// @return result
//*****************************************************************************
uint8_t enableBatHeater
(
    uint8_t batPack,
    uint8_t heaterStatus
);

//*****************************************************************************
// Heater Controller
// @brief The heater control algorithm.
// @param batPack .:. the target battery pack (pack_list_t)
// @param batTemp1 .:. temperature from BQ40z50 TS1 & TS2
// @param batTemp2 .:. temperature from BQ04z50 TS3 & TS4
//*****************************************************************************
uint8_t heaterController
(
    uint8_t batPack,
    uint8_t batTemp1[2],
    uint8_t batTemp2[2]
);

//*****************************************************************************
// Set Battery Heater
// @brief Set the battery heater 
//*****************************************************************************
uint8_t set_battery_heater
(
    uint8_t heater_ch, 
    uint8_t heater_state
);



//*****************************************************************************
//Heater Self Check
// @brief Check the battery temperature and turn on/off the heater controller
//*****************************************************************************


uint8_t heaterSelfCheck(
    void
);


//*****************************************************************************
// TempCheck
// @brief Update the battery temperature
//*****************************************************************************


uint8_t TempCheck(
    void
);


#endif /* LISCOAPI_BATHEATER_H_ */


// ****************************************************************************
// 
// @brief  Heater pack status
// @param heaterPackStatus .:. To know each heater is ON or OFF
// ****************************************************************************
 extern uint8_t heaterPackStatus[3];
 

