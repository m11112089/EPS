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

//*****************************************************************************
// Battery Pack
// @brief This enumeration specifies the target battery pack.
//*****************************************************************************
typedef enum {
    PACK_1 = 1,
    PACK_2 = 2,
    PACK_3 = 3,
} battery_pack_list;

//*****************************************************************************
// Enable Heater
// @brief This enumeration specifies the heater status.
//*****************************************************************************
typedef enum {
    TURN_ON_HEATER = 1,
    TURN_OFF_HEATER = 2,
} heater_status_list;

//*****************************************************************************
// Enable Heater
//
// @brief Turns ON/OFF heater of the target battery pack.
// @param [batPack] .:. the target battery pack
// @param [heaterStatus] .:. the heater status (ON/OFF)
// @return result
//*****************************************************************************
bool enableBatHeater
(
    uint8_t batPack,
    uint8_t heaterStatus
);

#endif /* LISCOAPI_BATHEATER_H_ */
