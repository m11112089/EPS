/*
 * pduPowerDistributionControl.h
 *
 *  Created on: Jul 19, 2023
 *      Author: bensh
 */

#ifndef DRIVER_pduPowerDistributionControl_h
#define DRIVER_pduPowerDistributionControl_h

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <global.h>

//*****************************************************************************
// Output power switch ON/OFF
// @brief This enumeration specifies the state of each output power channel.
//*****************************************************************************
typedef enum {
    SWITCH_ON = 1,
    SWITCH_OFF = 2,
} switch_status_t;

//*****************************************************************************
// Switch ON/OFF Switchable Power Output
//
// @brief This functions allows to switch ON/OFF switchable power output. This
// is done by setting GPIO pins related to each power output.
// @param output_channel The target power output. (e.g. output_channel_t)
// @param switch_state Turn ON/OFF the target output. (e.g. switch_status_t)
// @return TBD
//*****************************************************************************
typedef enum {
    CN30_3V3SW1 = 1,
    CN30_3V3SW2 = 2,
    CN30_3V3SW3 = 3,
    CN37_3V3SW4 = 4,
    CN30_5VSW1 = 5,
    CN30_5VSW2 = 6,
    CN30_5VSW3 = 7,
    CN38_5VSW4 = 8,
    CN33_12VSW1 = 9,
    CN35_12VSW2 = 10,
} output_channel_t;

int enableSwitchableOutput
(
    uint8_t outputChannel,
    uint8_t switchState
);

//*****************************************************************************
// Switch ON/OFF Always-ON Power Output
//
// @brief This functions allows to switch ON/OFF always-ON power output. This
// is done by setting GPIO pins related to each power output.
// @param output_channel The target power output. (e.g. output_channel_t)
// @param switch_state Turn ON/OFF the target output. (e.g. switch_status_t)
// @return TBD
//*****************************************************************************
typedef enum {
    CN26_VBAT = 1,
    CN31_VBAT = 2,
    CN33CN35_12V = 3,
    CN39_3V3 = 4,
    CN31_3V3 = 5,
    CN36_5V = 6,
    CN31_5V = 7,
} efuse_t;

int enableAlwaysonOutput
(
    uint8_t outputChannel,
    uint8_t switchState
);

#endif /* DRIVER_pduPowerDistributionControl_h_ */
