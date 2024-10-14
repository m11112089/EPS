/**
 * ************************************************************************
 * 
 * @file pduPowerDistributionControl.h
 * @brief This file contains functions of controlling the on/off state of 
 *  the power distribution channels via GPIOs on MSP430FR5994.
 * @author Wayne Lee
 * @date 2024-08-15 (Created: 2023-07-19)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef DRIVER_pduPowerDistributionControl_h
#define DRIVER_pduPowerDistributionControl_h


// List of Includes
#include "global.h"


/**
 * ************************************************************************
 * @brief Enumerate the state of the power output
 * @details This enumeration specifies the state of each output power channel.
 * @author Wayne Lee
 * @date 2023-07-19
 * 
 * @todo Complete the documentation of the list
 * 
 * ************************************************************************
 */
typedef enum {
    SWITCH_ON = 1,
    SWITCH_OFF = 2,
} switch_status_t;


/**
 * ************************************************************************
 * @brief Enumerate the switchable channels of the power output
 * @details This enumeration specifies the switchable channels of the power 
 *  output.
 * @author Wayne Lee
 * @date 2023-07-19
 * 
 * @todo Complete the documentation of the list
 * 
 * ************************************************************************
 */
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
} switchable_channel_t;


/**
 * ************************************************************************
 * @brief Enumerate the always-on channels of the power output
 * @details This enumeration specifies the always-on channels of the power 
 *  output.
 * @author Wayne Lee
 * @date 2023-07-19
 * 
 * @todo Complete the documentation of the list
 * 
 * ************************************************************************
 */
typedef enum {
    CN26_VBAT = 1,
    CN31_VBAT = 2,
    CN33CN35_12V = 3,
    CN39_3V3 = 4,
    CN31_3V3 = 5,
    CN36_5V = 6,
    CN31_5V = 7,
} alwayson_channel_t;

typedef enum ALL_OUTPUT_CHANNEL_BIT_ASSIGN{
    CN30_P48    = 0x00,
    CN30_P50    = 0x10,
    CN30_P52    = 0x20,
    CN37        = 0x30,
    CN30_P47    = 0x40,
    CN30_P49    = 0x50,
    CN30_P51    = 0x60,
    CN38        = 0x70,
    CN33        = 0x80,
    CN35        = 0x90,
    CN39        = 0xA0,
    CN31_P27P28 = 0xB0,
    CN36        = 0xC0,
    CN31_P25P26 = 0xD0,
    CN26        = 0xE0,
    CN31_P45P46 = 0xF0,
} output_channel_bit_assign_t;

/**
 * ************************************************************************
 * @brief Switch ON/OFF switchable power output. 
 * @details This functions allows to switch ON/OFF switchable power output. 
 *  It is done by setting GPIO pins related to each power output.
 * @author Wayne Lee
 * @date 2024-07-19
 * 
 * ************************************************************************
 * 
 * @param[in] outputChannel : target power output channel (switchable_channel_t)
 * @param[in] switchState : turn ON/OFF the target output (switch_status_t)
 * 
 * @return 0 on success; otherwise, to be defined.
 * 
 * ************************************************************************
 */
uint8_t enableSwitchableOutput(
    uint8_t outputChannel,
    uint8_t switchState
);


/**
 * ************************************************************************
 * @brief Enable/Disable the always-on power output channel.
 * @details This functions allows to switch ON/OFF always-ON power output. 
 *  It is done by setting GPIO pins related to each power output.
 * @author Wayne Lee
 * @date 2024-07-19
 * 
 * ************************************************************************
 * 
 * @param[in] outputChannel : target power output channel (alwayson_channel_t)
 * @param[in] switchState : turn ON/OFF the target output (switch_status_t)
 * 
 * @return 0 on success; otherwise, to be defined.
 * 
 * ************************************************************************
 */
uint8_t enableAlwaysonOutput(
    uint8_t outputChannel,
    uint8_t switchState
);

#endif 
