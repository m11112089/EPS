/*
 * pcuDefaultConfig.h
 *
 *  Created on: Mar 20, 2024
 *      Author: bensh
 */

#ifndef PCUDEFAULTCONFIG_H_
#define PCUDEFAULTCONFIG_H_

#include <global.h>

// *** DEFAULT_IN_CH_CONFIG_MSB ***********************************************
// [bit 15-14] 10 - SPX enabled
// [bit 13-12] 10 - SPY enabled
// [bit 11-10] 10 - SPZ enabled
// [bit  9- 8] 10 - Charger#1 Enabled
// ****************************************************************************
#define DEFAULT_IN_CH_CONFIG_MSB 0xAA

// *** DEFAULT_IN_CH_CONFIG_LSB ***********************************************
// [bit  7- 6] 10 - Charger#2 Enabled
// [bit  5- 4] 10 - Charger#3 Enabled
// [bit  3- 0] RSVD
// ****************************************************************************
#define DEFAULT_IN_CN_CONFIG_LSB 0xA0

// *** DEFAULT_PWR_SRC_CONFIG *************************************************
// [bit     7]  0 - CN4 enabled
// [bit     6]  1 - CN3 disabled
// [bit  5- 4] 01 - Power source from batteries
// [bit  3- 0] RSVD
// ****************************************************************************
#define DEFAULT_PWR_SRC_CONFIG   0x50

// *** DEFAULT_CHARGING_CONFIG ************************************************
// [bit     7]  0 - HW MPPTX enabled
// [bit     6]  0 - HW MPPTY enabled
// [bit     5]  0 - HW MPPTZ enabled
// [bit  4- 0] RSVD
// ****************************************************************************
#define DEFAULT_CHARGING_CONFIG   0x00

#endif /* PCUDEFAULTCONFIG_H_ */
