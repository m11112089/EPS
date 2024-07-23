/*
 * pduDefaultConfig.h
 *
 *  Created on: Mar 20, 2024
 *      Author: bensh
 */

#ifndef SOURCE_PDUDEFAULTCONFIG_H_
#define SOURCE_PDUDEFAULTCONFIG_H_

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

// *** DEFAULT_FULL_MODE_CONFIG ***********************************************
// [bit 15] (H1.48, Sw#1 3V3) 0: to disable OR 1: to enable
// [bit 14] (H1.50, Sw#2 3V3) 0: to disable OR 1: to enable
// [bit 13] (H1.52, Sw#3 3V3) 0: to disable OR 1: to enable
// [bit 12] (CN37,  Sw#4 3V3) 0: to disable OR 1: to enable
// [bit 11] (H1.47, Sw#1 5V ) 0: to disable OR 1: to enable
// [bit 10] (H1.49, Sw#2 5V ) 0: to disable OR 1: to enable
// [bit  9] (H1.51, Sw#3 5V ) 0: to disable OR 1: to enable
// [bit  8] (CN38,  Sw#4 5V ) 0: to disable OR 1: to enable
// [bit  7] (CN33,  Sw#1 12V) 0: to disable OR 1: to enable
// [bit  6] (CN35,  Sw#1 12V) 0: to disable OR 1: to enable
// [bit  5] (CN39,        Al#1 3V3  ) 0: to disable OR 1: to enable
// [bit  4] (CN31.27/28,  Al#2 3V3  ) 0: to disable OR 1: to enable
// [bit  3] (CN36,        Al#1 5V   ) 0: to disable OR 1: to enable
// [bit  2] (CN31.25/26,  Al#2 5V   ) 0: to disable OR 1: to enable
// [bit  1] (CN26,        Al#1 Unreg) 0: to disable OR 1: to enable
// [bit  0] (CN31.45/46,  Al#2 Unreg) 0: to disable OR 1: to enable
// ****************************************************************************
#define DEFAULT_FULL_MODE_CONFIG_MSB          0xFF
#define DEFAULT_FULL_MODE_CONFIG_LSB          0xFF

// *** DEFAULT_NRML_MODE_CONFIG ***********************************************
// [bit 15] (H1.48, Sw#1 3V3) 0: to disable OR 1: to enable
// [bit 14] (H1.50, Sw#2 3V3) 0: to disable OR 1: to enable
// [bit 13] (H1.52, Sw#3 3V3) 0: to disable OR 1: to enable
// [bit 12] (CN37,  Sw#4 3V3) 0: to disable OR 1: to enable
// [bit 11] (H1.47, Sw#1 5V ) 0: to disable OR 1: to enable
// [bit 10] (H1.49, Sw#2 5V ) 0: to disable OR 1: to enable
// [bit  9] (H1.51, Sw#3 5V ) 0: to disable OR 1: to enable
// [bit  8] (CN38,  Sw#4 5V ) 0: to disable OR 1: to enable
// [bit  7] (CN33,  Sw#1 12V) 0: to disable OR 1: to enable
// [bit  6] (CN35,  Sw#1 12V) 0: to disable OR 1: to enable
// [bit  5] (CN39,        Al#1 3V3  ) 0: to disable OR 1: to enable
// [bit  4] (CN31.27/28,  Al#2 3V3  ) 0: to disable OR 1: to enable
// [bit  3] (CN36,        Al#1 5V   ) 0: to disable OR 1: to enable
// [bit  2] (CN31.25/26,  Al#2 5V   ) 0: to disable OR 1: to enable
// [bit  1] (CN26,        Al#1 Unreg) 0: to disable OR 1: to enable
// [bit  0] (CN31.45/46,  Al#2 Unreg) 0: to disable OR 1: to enable
// ****************************************************************************
#define DEFAULT_NRML_MODE_CONFIG_MSB         0xFF
#define DEFAULT_NRML_MODE_CONFIG_LSB         0xFF

// *** DEFAULT_SAFE_MODE_CONFIG ***********************************************
// [bit 15] (H1.48, Sw#1 3V3) 0: to disable OR 1: to enable
// [bit 14] (H1.50, Sw#2 3V3) 0: to disable OR 1: to enable
// [bit 13] (H1.52, Sw#3 3V3) 0: to disable OR 1: to enable
// [bit 12] (CN37,  Sw#4 3V3) 0: to disable OR 1: to enable
// [bit 11] (H1.47, Sw#1 5V ) 0: to disable OR 1: to enable
// [bit 10] (H1.49, Sw#2 5V ) 0: to disable OR 1: to enable
// [bit  9] (H1.51, Sw#3 5V ) 0: to disable OR 1: to enable
// [bit  8] (CN38,  Sw#4 5V ) 0: to disable OR 1: to enable
// [bit  7] (CN33,  Sw#1 12V) 0: to disable OR 1: to enable
// [bit  6] (CN35,  Sw#1 12V) 0: to disable OR 1: to enable
// [bit  5] (CN39,        Al#1 3V3  ) 0: to disable OR 1: to enable
// [bit  4] (CN31.27/28,  Al#2 3V3  ) 0: to disable OR 1: to enable
// [bit  3] (CN36,        Al#1 5V   ) 0: to disable OR 1: to enable
// [bit  2] (CN31.25/26,  Al#2 5V   ) 0: to disable OR 1: to enable
// [bit  1] (CN26,        Al#1 Unreg) 0: to disable OR 1: to enable
// [bit  0] (CN31.45/46,  Al#2 Unreg) 0: to disable OR 1: to enable
// ****************************************************************************
#define DEFAULT_SAFE_MODE_CONFIG_MSB         0x00
#define DEFAULT_SAFE_MODE_CONFIG_LSB         0x3C

// *** DEFAULT_CRTC_MODE_CONFIG ***********************************************
// [bit 15] (H1.48, Sw#1 3V3) 0: to disable OR 1: to enable
// [bit 14] (H1.50, Sw#2 3V3) 0: to disable OR 1: to enable
// [bit 13] (H1.52, Sw#3 3V3) 0: to disable OR 1: to enable
// [bit 12] (CN37,  Sw#4 3V3) 0: to disable OR 1: to enable
// [bit 11] (H1.47, Sw#1 5V ) 0: to disable OR 1: to enable
// [bit 10] (H1.49, Sw#2 5V ) 0: to disable OR 1: to enable
// [bit  9] (H1.51, Sw#3 5V ) 0: to disable OR 1: to enable
// [bit  8] (CN38,  Sw#4 5V ) 0: to disable OR 1: to enable
// [bit  7] (CN33,  Sw#1 12V) 0: to disable OR 1: to enable
// [bit  6] (CN35,  Sw#1 12V) 0: to disable OR 1: to enable
// [bit  5] (CN39,        Al#1 3V3  ) 0: to disable OR 1: to enable
// [bit  4] (CN31.27/28,  Al#2 3V3  ) 0: to disable OR 1: to enable
// [bit  3] (CN36,        Al#1 5V   ) 0: to disable OR 1: to enable
// [bit  2] (CN31.25/26,  Al#2 5V   ) 0: to disable OR 1: to enable
// [bit  1] (CN26,        Al#1 Unreg) 0: to disable OR 1: to enable
// [bit  0] (CN31.45/46,  Al#2 Unreg) 0: to disable OR 1: to enable
// ****************************************************************************
#define DEFAULT_CRTC_MODE_CONFIG_MSB         0x00
#define DEFAULT_CRTC_MODE_CONFIG_LSB         0x3C

// *** DEFAULT_INIT_MODE_CONFIG ***********************************************
// [bit 15] (H1.48, Sw#1 3V3) 0: to disable OR 1: to enable
// [bit 14] (H1.50, Sw#2 3V3) 0: to disable OR 1: to enable
// [bit 13] (H1.52, Sw#3 3V3) 0: to disable OR 1: to enable
// [bit 12] (CN37,  Sw#4 3V3) 0: to disable OR 1: to enable
// [bit 11] (H1.47, Sw#1 5V ) 0: to disable OR 1: to enable
// [bit 10] (H1.49, Sw#2 5V ) 0: to disable OR 1: to enable
// [bit  9] (H1.51, Sw#3 5V ) 0: to disable OR 1: to enable
// [bit  8] (CN38,  Sw#4 5V ) 0: to disable OR 1: to enable
// [bit  7] (CN33,  Sw#1 12V) 0: to disable OR 1: to enable
// [bit  6] (CN35,  Sw#1 12V) 0: to disable OR 1: to enable
// [bit  5] (CN39,        Al#1 3V3  ) 0: to disable OR 1: to enable
// [bit  4] (CN31.27/28,  Al#2 3V3  ) 0: to disable OR 1: to enable
// [bit  3] (CN36,        Al#1 5V   ) 0: to disable OR 1: to enable
// [bit  2] (CN31.25/26,  Al#2 5V   ) 0: to disable OR 1: to enable
// [bit  1] (CN26,        Al#1 Unreg) 0: to disable OR 1: to enable
// [bit  0] (CN31.45/46,  Al#2 Unreg) 0: to disable OR 1: to enable
// ****************************************************************************
#define DEFAULT_INIT_MODE_CONFIG_MSB         0x00
#define DEFAULT_INIT_MODE_CONFIG_LSB         0x3C

#endif /* SOURCE_PDUDEFAULTCONFIG_H_ */
