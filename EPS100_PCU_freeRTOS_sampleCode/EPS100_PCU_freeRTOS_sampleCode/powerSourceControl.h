/*
 * pcu_powerControl.h
 *
 *  Created on: Jul 19, 2023
 *      Author: bensh
 */

#ifndef DRIVER_pcu_powerControl_h
#define DRIVER_pcu_powerControl_h

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <global.h>

//*****************************************************************************
// Output power switch ON/OFF
// @brief This enumeration specifies the state of each output power channel.
//*****************************************************************************
typedef enum {
    switchLOW = 1,
    switchHIGH = 2,
} switch_status_t;

//*****************************************************************************
// Vbus Select Vbat(from batteries) / VBCR(from solar panels)
// @brief This enumeration specifies the state of each output power channel.
//*****************************************************************************
typedef enum {
    switchToBatteries = 1,
    switchToPanels = 2,
} vbus_selection_t;

//*****************************************************************************
// Select Switchable Output power
// @brief This enumeration specifies selectable output channels.
//*****************************************************************************
typedef enum {
    BCR = 1,
    BUS = 2,
    VBUS_SELECT = 3,
    SPX_MPPT = 4,
    SPX_BCR = 5,
    SPY_MPPT = 6,
    SPY_BCR = 7,
    SPZ_MPPT = 8,
    SPZ_BCR = 9,
} output_channel_t;

//*****************************************************************************
// GPIO Initialization
//
// @brief This function initializes every single GPIO that control power
// output. All GPIO pins are set as output. Always-ON outputs are turned ON
// during initialization and switchable outputs remain turn off.
// @param NONE
// @return TBD
//*****************************************************************************
void powerConditioningInit
(
    void
);

//*****************************************************************************
// Switch ON/OFF Switchable Power Output
//
// @brief This functions allows to switch ON/OFF switchable power output. This
// is done by setting GPIO pins related to each power output.
// @param output_channel The target power output. (e.g. output_channel_t)
// @param switch_state Turn ON/OFF the target output. (e.g. switch_status_t)
// @return TBD
//*****************************************************************************

int powerSwitchControl
(
    uint8_t output_channel,
    uint8_t switch_state
);

//*****************************************************************************
// Enable or Disable MPPT channel
//
// @brief This functions enables or disables the target MPPT channel.
// @param outputChannel The target MPPT channel (mpptChannel_t)
// @param switchState Switch ON/OFF (mpptEnable_t)
// @return TBD
//*****************************************************************************
typedef enum {
    MPPT_X_AXIS = 1,
    MPPT_Y_AXIS = 2,
    MPPT_Z_AXIS = 3,
} mpptChannel_t;

typedef enum {
    ENABLE_MPPT = 1,
    DISABLE_MPPT = 2,
} mpptEnable_t;

int mpptEnable
(
    uint8_t mpptChannel,
    uint8_t mpptEnable
);

//*****************************************************************************
// Enable or Disable Input channel
//
// @brief This functions enables or disables the target power input channel.
// @param outputChannel The target input channel (inputChannel_t)
// @param switchState Switch ON/OFF (inputEnable_t)
// @return TBD
//*****************************************************************************
typedef enum {
    INPUT_X_AXIS = 1,
    INPUT_Y_AXIS = 2,
    INPUT_Z_AXIS = 3,
} solarInputChannel_t;

typedef enum {
    ENABLE_INPUT = 1,
    DISABLE_INPUT = 2,
} inputEnable_t;

int powerInputSwitch
(
    uint8_t inputChannel,
    uint8_t inputEnable
);

//*****************************************************************************
// Enable or Disable Output channel
//
// @brief This functions enables or disables the target power output channel.
// @param outputChannel The target output channel (outputChannel_t)
// @param switchState Switch ON/OFF (outputEnable_t)
// @return TBD
//*****************************************************************************
typedef enum {
    CN3_TO_EXT_DEVICE = 1,
    CN4_TO_PDU = 2,
} outputChannel_t;

typedef enum {
    ENABLE_OUTPUT = 1,
    DISABLE_OUTPUT = 2,
} outputEnable_t;

int powerOutputSwitch
(
    uint8_t outputChannel,
    uint8_t outputEnable
);

//*****************************************************************************
// Enable or Disable Output channel
//
// @brief This functions enables or disables the target power output channel.
// @param outputChannel The target output channel (outputChannel_t)
// @return TBD
//*****************************************************************************
typedef enum {
    SWITCH_TO_PANELS = 1,
    SWITCH_TO_BATTERIES = 2,
} pathSelect_t;

int powerPathSelect
(
    uint8_t pathSelect
);

#endif /* DRIVER_pcu_powerControl_h_ */
