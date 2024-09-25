/**
 * ************************************************************************
 * 
 * @file adc128.h
 * @brief This file contains functions of operating adc128d818.
 * @details 
 * @author bensh / Wayne Lee
 * @date 2024-08-13
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef ADC128_H_
#define ADC128_H_


// List of Includes
#include "liscoDriver/msp430_adc12.h"
#include "liscoDriver/msp430_i2c.h"
#include "liscoDriver/msp430_uart.h"
#include "source/global.h"


// List of available adc128d818 slave addresses.
/** Reference designator = U68, Slave address (I2C): 001_1101 */
#define ADC128_0_ADDR 0x1D
/** Reference designator = U61, Slave address (I2C): 001_1111 */
#define ADC128_1_ADDR 0x1F
/** Reference designator = U15, Slave address (I2C): 011_0101 */
#define ADC128_2_ADDR 0x35


/**
 * ************************************************************************
 * @brief emumerate the available adc128 devices
 * @author bensh
 * @date 2023-07-26
 * 
 * ************************************************************************
 * 
 * @todo Complete the documentation of the list
 * 
 * ************************************************************************
 */
typedef enum ADC128_DEVICES{
    /** TBD */
    adc128_0 = ADC128_0_ADDR,
    /** TBD */
    adc128_1 = ADC128_1_ADDR,
    /** TBD */
    adc128_2 = ADC128_2_ADDR,
} adc128_device_t;


/**
 * ************************************************************************
 * @brief emumerate the adc128 channels
 * @author bensh
 * @date 2023-07-26
 * 
 * ************************************************************************
 * 
 * @todo Complete the documentation of the list
 * 
 * ************************************************************************
 */
typedef enum ADC128_CHANNELS{
    /** TBD */
    adc128_channel0 = 0,
    /** TBD */
    adc128_channel1 = 1,
    /** TBD */
    adc128_channel2 = 2,
    /** TBD */
    adc128_channel3 = 3,
    /** TBD */
    adc128_channel4 = 4,
    /** TBD */
    adc128_channel5 = 5,
    /** TBD */
    adc128_channel6 = 6,
    /** TBD */
    adc128_channel7 = 7,
} adc128_channel_t;


// List of adc128d818 registers.
#define CONFIG_REG                      0x00
#define INTERRUPT_STATUS_REG            0x01
#define INTERRUPT_MASK_REG              0x03
#define CONVERSION_RATE_REG             0x07
#define CHANNEL_DISABLE_REG             0x08
#define ONE_SHOT_REG                    0x09
#define DEEP_SHUTDOWN_REG               0x0A
#define ADV_CONFIG_REG                  0x0B
#define BUSY_STATUS_REG                 0x0C
#define CHANNEL_READINGS_REG_0          0x20
#define CHANNEL_READINGS_REG_1          0x21
#define CHANNEL_READINGS_REG_2          0x22
#define CHANNEL_READINGS_REG_3          0x23
#define CHANNEL_READINGS_REG_4          0x24
#define CHANNEL_READINGS_REG_5          0x25
#define CHANNEL_READINGS_REG_6          0x26
#define CHANNEL_READINGS_REG_7          0x27
#define LIMIT_REG_2A                    0x2A
#define LIMIT_REG_2B                    0x2B
#define LIMIT_REG_2C                    0x2C
#define LIMIT_REG_2D                    0x2D
#define LIMIT_REG_2E                    0x2E
#define LIMIT_REG_2F                    0x2F
#define LIMIT_REG_30                    0x30
#define LIMIT_REG_31                    0x31
#define LIMIT_REG_32                    0x32
#define LIMIT_REG_33                    0x33
#define LIMIT_REG_34                    0x34
#define LIMIT_REG_35                    0x35
#define LIMIT_REG_36                    0x36
#define LIMIT_REG_37                    0x37
#define LIMIT_REG_38                    0x38
#define LIMIT_REG_39                    0x39
#define MANUFACTURER_ID_REG             0x3E
#define REVISION_ID_REG                 0x3F



/* ADC128D818 Operational Modes
 *  @brief ADC128D818 operational modes
 *      (register: 0x0B , using the internal reference voltage)
 *  - bit[0]: External reference enable 
 *   - 0 (disable, 2.56 V internal V_ref), 
 *   - 1 (enable, external V_ref) 
 *  - bit[2:1]: Mode select
 *   - 00 (7 voltage + 1 temperature measurement),
 *   - 01 (8 voltage measurement),
 *   - 10 (4 pseudo-differential voltage measurement),
 *   - 11 (2 pseudo-differential + 2 voltage measurement)
 *  - bit[7:3]: Reserved
*/

/** 7 voltage + 1 temperature measurement
 *  - Mode: 0000_0000
 *  - bit[0]: 0 (disable, 2.56 V internal V_ref)
 *  - bit[2:1]: 00 (7 voltage + 1 temperature measurement)
 *  - bit[7:3]: 00000 (reserved)
 */
#define ADC128_MODE0 0x00
/** 8 voltage measurement
 *  - Mode: 0000_0010
 *  - bit[0]: 0 (disable, 2.56 V internal V_ref)
 *  - bit[2:1]: 01 (8 voltage measurement)
 *  - bit[7:3]: 00000 (reserved)
 */
#define ADC128_MODE1 0x02
/** 4 pseudo-differential voltage measurement
 *  - Mode: 0000_0100
 *  - bit[0]: 0 (disable, 2.56 V internal V_ref)
 *  - bit[2:1]: 10 (4 pseudo-differential voltage measurement)
 *  - bit[7:3]: 00000 (reserved)
 */
#define ADC128_MODE2 0x04
/** 2 pseudo-differential + 2 voltage measurement
 *  - Mode: 0000_0110
 *  - bit[0]: 0 (disable, 2.56 V internal V_ref)
 *  - bit[2:1]: 11 (2 pseudo-differential + 2 voltage measurement)
 *  - bit[7:3]: 00000 (reserved)
 */
#define ADC128_MODE3 0x06


// the internal reference voltage is 2.56V
#define MAX4173_GAIN        50    // MAX4173 amplyfies the measure voltage
#define ISNS_RESISTOR       0.01  // MAX4173 measures the resistor voltage
#define ADC128_VREF         2.56

#define VREF_12V            14592
#define VREF_LT3120_PROG    4670
#define VREF_5V             5120
#define VREF_3V3            5120
#define VREF_CUR            2560  //2560/(MAX4173_GAIN*ISNS_RESISTOR)
#define VREF_2V5            2500
//#define VREF_2V56           2560

#define ADC12_RESOLUTION    12
#define ADC128_RESOLUTION   16


// ADC current sense OFFSET
#define RESISTOR_10_NK 10
#define SYS_3V3     3300

#define TPS26602_10K_GAIN       3
#define TPS26602_10K_DIV        2
#define TPS26602_10K_OFFSET     26
#define TPS26602_12V_GAIN       2
#define TPS26602_12V_DIV        1
#define TPS26602_12V_OFFSET     22
#define TPS26602_22K_GAIN       5
#define TPS26602_22K_DIV        8
#define TPS26602_22K_OFFSET     50
#define MAX4137_GAIN            2
#define MAX4137_DIV             1
#define MAX4137_ISNS_OFFSET     116


/**
 * ************************************************************************
 * @brief Initialize adc128 devices.
 * @details Initialize adc128 devices, using i2c interface. \n
 *  Suggested initialization sequence: \n
 *   - Power on the device, then wait for at least 33 ms.
 *   - Check the BUSY_STATUS_REG register. If 1, wait until 0.
 *   - Write the ADV_CONFIG_REG register with the desired operational mode.
 *     See the ADC128D818 Operational Modes section for more information.
 *   - Write the CONVERSION_RATE_REG register with the desired measurement mode.
 * @author bensh
 * @date 2023-07-26
 * 
 * ************************************************************************
 * 
 * @param[in] adc128Device : target adc128 device (adc128_device_t).
 * 
 * @return none
 * 
 * @todo Verify if adc128 is working or not.
 * @note Make sure to initialize I2C interface first.
 * 
 * ************************************************************************
 */
void adc128Init(adc128_device_t adc128Device);


/**
 * ************************************************************************
 * @brief Check adc128 status.
 * @details  Verify the selected adc128if it is working or not.
 * @author Wayne Lee
 * @date 2024-08-13
 * 
 * ************************************************************************
 * 
 * @param[in] adc128Device : target adc128 device (adc128_device_t).
 * 
 * @return TBD
 * 
 * @todo Check the functionality of the adc128.
 * 
 * ************************************************************************
 */
uint8_t checkAdc128Status(adc128_device_t adc128Device);

#endif 
