/*
 * bmuDefaultConfig.h
 *
 *  Created on: Mar 21, 2024
 *      Author: bensh
 */

#ifndef LISCOAPI_BMUDEFAULTCONFIG_H_
#define LISCOAPI_BMUDEFAULTCONFIG_H_

// *** DEFAULT_CHARGING_CONFIG ************************************************
// [bit     7]  0 - HW MPPTX enabled,     1 - SW MPPT CHG#1
// [bit     6]  0 - HW MPPTY enabled,     1 - SW MPPT CHG#2
// [bit     5]  0 - HW MPPTZ enabled,     1 - SW MPPT CHG#3
// [bit     4]  0 - CHG#1 JEITA enabled , 1 - CHG#1 JEITA disabled
// [bit     3]  0 - CHG#1 JEITA enabled , 1 - CHG#1 JEITA disabled
// [bit     2]  0 - CHG#1 JEITA enabled , 1 - CHG#1 JEITA disabled
// [bit 1 - 0]  RSVD
// ****************************************************************************
#define DEFAULT_CHARGING_CONFIG   0x00

// *** DEFAULT_PACK1_CHG_CURRENT_LIMIT ****************************************
// Charging current limit of Charger#1.
// (hex) 0xFCE0 = (dec) 800 mA (in two's complement format)
// ****************************************************************************
#define DEFAULT_PACK1_CHG_CURRENT_LIMIT_MSB 0x03
#define DEFAULT_PACK1_CHG_CURRENT_LIMIT_LSB 0x20

// *** DEFAULT_PACK2_CHG_CURRENT_LIMIT ****************************************
// Charging current limit of Charger#2.
// (hex) 0xFCE0 = (dec) 800 mA (in two's complement format)
// ****************************************************************************
#define DEFAULT_PACK2_CHG_CURRENT_LIMIT_MSB 0x03
#define DEFAULT_PACK2_CHG_CURRENT_LIMIT_LSB 0x20

// *** DEFAULT_PACK3_CHG_CURRENT_LIMIT ****************************************
// Charging current limit of Charger#3.
// (hex) 0xFCE0 = (dec) 800 mA (in two's complement format)
// ****************************************************************************
#define DEFAULT_PACK3_CHG_CURRENT_LIMIT_MSB 0x03
#define DEFAULT_PACK3_CHG_CURRENT_LIMIT_LSB 0x20

// *** DEFAULT_HEATER_CONFIG **************************************************
// [bit  7- 6]  00 - CTRL enabled, 01 - DIS, 10 - EN, 11 - RSVD
// [bit  5- 4]  00 - CTRL enabled, 01 - DIS, 10 - EN, 11 - RSVD
// [bit  3- 2]  00 - CTRL enabled, 01 - DIS, 10 - EN, 11 - RSVD
// [bit  1- 0] RSVD
// ****************************************************************************
#define DEFAULT_HEATER_CONFIG   0x00

// *** DEFAULT_MIN_TEMP_HEATER_ACTIVATION *************************************
// Minimum temperature for heater activation.
// - bit step : 0.1K
// (hex) 0x0AAB = (dec) 273.1 Kelvin
// ****************************************************************************
#define DEFAULT_MIN_TEMP_HEATER_ACTIVATION_MSB   0x0A
#define DEFAULT_MIN_TEMP_HEATER_ACTIVATION_LSB   0xAB

// *** DEFAULT_MAX_TEMP_HEATER_DEACTIVATION *************************************
// Maximum temperature for heater deactivation.
// - bit step : 0.1K
// (hex) 0x0B0F = (dec) 283.1 Kelvin
// ****************************************************************************
#define DEFAULT_MAX_TEMP_HEATER_DEACTIVATION_MSB 0x0B
#define DEFAULT_MAX_TEMP_HEATER_DEACTIVATION_LSB 0x0F

// *** DEFAULT_NRML_MODE_VOLT_THRESHOLD ***************************************
// Voltage threshold from Full mode to Normal mode.
// (hex) 0x3CF0 = (dec) 15600
// ****************************************************************************
#define DEFAULT_NRML_MODE_VOLT_THRESHOLD_MSB 0x3C
#define DEFAULT_NRML_MODE_VOLT_THRESHOLD_LSB 0xF0

// *** DEFAULT_SAFE_MODE_VOLT_THRESHOLD ***************************************
// Voltage threshold from Normal mode to Safe mode.
// (hex) 0x3520 = (dec) 13600
// ****************************************************************************
#define DEFAULT_SAFE_MODE_VOLT_THRESHOLD_MSB 0x35
#define DEFAULT_SAFE_MODE_VOLT_THRESHOLD_LSB 0x20

// *** DEFAULT_CRTC_MODE_VOLT_THRESHOLD ***************************************
// Voltage threshold from Safe mode to Critical mode.
// (hex) 0x3520 = (dec) 13600
// ****************************************************************************
#define DEFAULT_CRTC_MODE_VOLT_THRESHOLD_MSB 0x2D
#define DEFAULT_CRTC_MODE_VOLT_THRESHOLD_LSB 0x50

#endif /* LISCOAPI_BMUDEFAULTCONFIG_H_ */
