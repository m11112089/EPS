/**
 * ************************************************************************
 * 
 * @file pduDefaultConfig.h
 * @brief This file contains the default configuration of the PDU.
 * @details The head file contains the default configuration of the PDU.
 *  The details of the configuration can be found in the developer guide 
 *  and i2c protocol.
 * @author bensh / Wayne Lee
 * @date 2024-08-14 (created: 2024-03-20)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef SOURCE_PDUDEFAULTCONFIG_H_
#define SOURCE_PDUDEFAULTCONFIG_H_


// Voltage threshold from Full mode to Normal mode. ***********************
/** Voltage threshold (full -> normal): 0x3CF0 (hex) = 15600 (dec). \n
 *  Most significiant byte: 0x3C.
 */
#define DEFAULT_NRML_MODE_VOLT_THRESHOLD_MSB 0x3C
/** Voltage threshold (full -> normal): 0x3CF0 (hex) = 15600 (dec). \n
 *  Most significiant byte: 0xF0.
 */
#define DEFAULT_NRML_MODE_VOLT_THRESHOLD_LSB 0xF0
// ************************************************************************


// Voltage threshold from Normal mode to Safe mode. ***********************
/** Voltage threshold (normal -> safe): 0x3520 (hex) = 13600 (dec). \n
 *  Most significiant byte: 0x35.
 */
#define DEFAULT_SAFE_MODE_VOLT_THRESHOLD_MSB 0x35
/** Voltage threshold (normal -> safe): 0x3520 (hex) = 13600 (dec). \n
 *  Most significiant byte: 0x20.
 */
#define DEFAULT_SAFE_MODE_VOLT_THRESHOLD_LSB 0x20
// ************************************************************************


// Voltage threshold from Safe mode to Critical mode. *********************
/** Voltage threshold (normal -> safe): 0x2D50 (hex) = 11600 (dec). \n
 *  Most significiant byte: 0x2D.
 */
#define DEFAULT_CRTC_MODE_VOLT_THRESHOLD_MSB 0x2D
/** Voltage threshold (normal -> safe): 0x2D50 (hex) = 11600 (dec). \n
 *  Most significiant byte: 0x2D.
 */
#define DEFAULT_CRTC_MODE_VOLT_THRESHOLD_LSB 0x50
// ************************************************************************


// Default setting of output channels *************************************
/** Default configuration under Full mode: \n
 * [bit 15] (H1.48,       Sw#1 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 14] (H1.50,       Sw#2 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 13] (H1.52,       Sw#3 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 12] (CN37,        Sw#4 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 11] (H1.47,       Sw#1 5V   ) 0: to disable OR 1: to enable \n
 * [bit 10] (H1.49,       Sw#2 5V   ) 0: to disable OR 1: to enable \n
 * [bit 09] (H1.51,       Sw#3 5V   ) 0: to disable OR 1: to enable \n
 * [bit 08] (CN38,        Sw#4 5V   ) 0: to disable OR 1: to enable \n
 * [bit 07] (CN33,        Sw#1 12V  ) 0: to disable OR 1: to enable \n
 * [bit 06] (CN35,        Sw#1 12V  ) 0: to disable OR 1: to enable \n
 * [bit 05] (CN39,        Al#1 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 04] (CN31.27/28,  Al#2 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 03] (CN36,        Al#1 5V   ) 0: to disable OR 1: to enable \n
 * [bit 02] (CN31.25/26,  Al#2 5V   ) 0: to disable OR 1: to enable \n
 * [bit 01] (CN26,        Al#1 Unreg) 0: to disable OR 1: to enable \n
 * [bit 00] (CN31.45/46,  Al#2 Unreg) 0: to disable OR 1: to enable
 */
#define DEFAULT_FULL_MODE_CONFIG_MSB          0xFF
/** Please see the explanation in DEFAULT_FULL_MODE_CONFIG_MSB. */
#define DEFAULT_FULL_MODE_CONFIG_LSB          0xFF


/** Default configuration under Normal mode: \n 
 * [bit 15] (H1.48,       Sw#1 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 14] (H1.50,       Sw#2 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 13] (H1.52,       Sw#3 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 12] (CN37,        Sw#4 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 11] (H1.47,       Sw#1 5V   ) 0: to disable OR 1: to enable \n
 * [bit 10] (H1.49,       Sw#2 5V   ) 0: to disable OR 1: to enable \n
 * [bit 09] (H1.51,       Sw#3 5V   ) 0: to disable OR 1: to enable \n
 * [bit 08] (CN38,        Sw#4 5V   ) 0: to disable OR 1: to enable \n
 * [bit 07] (CN33,        Sw#1 12V  ) 0: to disable OR 1: to enable \n
 * [bit 06] (CN35,        Sw#1 12V  ) 0: to disable OR 1: to enable \n
 * [bit 05] (CN39,        Al#1 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 04] (CN31.27/28,  Al#2 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 03] (CN36,        Al#1 5V   ) 0: to disable OR 1: to enable \n
 * [bit 02] (CN31.25/26,  Al#2 5V   ) 0: to disable OR 1: to enable \n
 * [bit 01] (CN26,        Al#1 Unreg) 0: to disable OR 1: to enable \n
 * [bit 00] (CN31.45/46,  Al#2 Unreg) 0: to disable OR 1: to enable
 */
#define DEFAULT_NRML_MODE_CONFIG_MSB         0xFF
/** Please see the explanation in DEFAULT_NRML_MODE_CONFIG_MSB. */
#define DEFAULT_NRML_MODE_CONFIG_LSB         0xFF


/** Default configuration under Safe mode: \n 
 * [bit 15] (H1.48,       Sw#1 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 14] (H1.50,       Sw#2 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 13] (H1.52,       Sw#3 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 12] (CN37,        Sw#4 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 11] (H1.47,       Sw#1 5V   ) 0: to disable OR 1: to enable \n
 * [bit 10] (H1.49,       Sw#2 5V   ) 0: to disable OR 1: to enable \n
 * [bit 09] (H1.51,       Sw#3 5V   ) 0: to disable OR 1: to enable \n
 * [bit 08] (CN38,        Sw#4 5V   ) 0: to disable OR 1: to enable \n
 * [bit 07] (CN33,        Sw#1 12V  ) 0: to disable OR 1: to enable \n
 * [bit 06] (CN35,        Sw#1 12V  ) 0: to disable OR 1: to enable \n
 * [bit 05] (CN39,        Al#1 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 04] (CN31.27/28,  Al#2 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 03] (CN36,        Al#1 5V   ) 0: to disable OR 1: to enable \n
 * [bit 02] (CN31.25/26,  Al#2 5V   ) 0: to disable OR 1: to enable \n
 * [bit 01] (CN26,        Al#1 Unreg) 0: to disable OR 1: to enable \n
 * [bit 00] (CN31.45/46,  Al#2 Unreg) 0: to disable OR 1: to enable
 */
#define DEFAULT_SAFE_MODE_CONFIG_MSB         0x00
/** Please see the explanation in DEFAULT_SAFE_MODE_CONFIG_MSB. */
#define DEFAULT_SAFE_MODE_CONFIG_LSB         0x3C


/** Default configuration under Critical mode: \n 
 * [bit 15] (H1.48,       Sw#1 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 14] (H1.50,       Sw#2 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 13] (H1.52,       Sw#3 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 12] (CN37,        Sw#4 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 11] (H1.47,       Sw#1 5V   ) 0: to disable OR 1: to enable \n
 * [bit 10] (H1.49,       Sw#2 5V   ) 0: to disable OR 1: to enable \n
 * [bit  9] (H1.51,       Sw#3 5V   ) 0: to disable OR 1: to enable \n
 * [bit  8] (CN38,        Sw#4 5V   ) 0: to disable OR 1: to enable \n
 * [bit  7] (CN33,        Sw#1 12V  ) 0: to disable OR 1: to enable \n
 * [bit  6] (CN35,        Sw#1 12V  ) 0: to disable OR 1: to enable \n
 * [bit  5] (CN39,        Al#1 3V3  ) 0: to disable OR 1: to enable \n
 * [bit  4] (CN31.27/28,  Al#2 3V3  ) 0: to disable OR 1: to enable \n
 * [bit  3] (CN36,        Al#1 5V   ) 0: to disable OR 1: to enable \n
 * [bit  2] (CN31.25/26,  Al#2 5V   ) 0: to disable OR 1: to enable \n
 * [bit  1] (CN26,        Al#1 Unreg) 0: to disable OR 1: to enable \n
 * [bit  0] (CN31.45/46,  Al#2 Unreg) 0: to disable OR 1: to enable
 */
#define DEFAULT_CRTC_MODE_CONFIG_MSB         0x00
/** Please see the explanation in DEFAULT_CRTC_MODE_CONFIG_MSB. */
#define DEFAULT_CRTC_MODE_CONFIG_LSB         0x3C


/** Configuration for initialization: \n 
 * [bit 15] (H1.48,       Sw#1 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 14] (H1.50,       Sw#2 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 13] (H1.52,       Sw#3 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 12] (CN37,        Sw#4 3V3  ) 0: to disable OR 1: to enable \n
 * [bit 11] (H1.47,       Sw#1 5V   ) 0: to disable OR 1: to enable \n
 * [bit 10] (H1.49,       Sw#2 5V   ) 0: to disable OR 1: to enable \n
 * [bit  9] (H1.51,       Sw#3 5V   ) 0: to disable OR 1: to enable \n
 * [bit  8] (CN38,        Sw#4 5V   ) 0: to disable OR 1: to enable \n
 * [bit  7] (CN33,        Sw#1 12V  ) 0: to disable OR 1: to enable \n
 * [bit  6] (CN35,        Sw#1 12V  ) 0: to disable OR 1: to enable \n
 * [bit  5] (CN39,        Al#1 3V3  ) 0: to disable OR 1: to enable \n
 * [bit  4] (CN31.27/28,  Al#2 3V3  ) 0: to disable OR 1: to enable \n
 * [bit  3] (CN36,        Al#1 5V   ) 0: to disable OR 1: to enable \n
 * [bit  2] (CN31.25/26,  Al#2 5V   ) 0: to disable OR 1: to enable \n
 * [bit  1] (CN26,        Al#1 Unreg) 0: to disable OR 1: to enable \n
 * [bit  0] (CN31.45/46,  Al#2 Unreg) 0: to disable OR 1: to enable
 */
#define DEFAULT_INIT_MODE_CONFIG_MSB         0x00
/** Please see the explanation in DEFAULT_INIT_MODE_CONFIG_MSB. */
#define DEFAULT_INIT_MODE_CONFIG_LSB         0x3C
// ************************************************************************

#endif /* SOURCE_PDUDEFAULTCONFIG_H_ */
