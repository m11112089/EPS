/*
 * lpdu_adc128.h
 *
 *  Created on: Jul 26, 2023
 *      Author: bensh
 */

#ifndef ADC128_H_
#define ADC128_H_

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <msp430_adc12.h>
#include <msp430_i2c.h>
#include <msp430_uart.h>
#include <source/global.h>

//*****************************************************************************
// Select available adc128d818
// @brief This enumeration specifies the available adc128d818 devices.
//*****************************************************************************
typedef enum {
    adc128_0 = 0,
    adc128_1 = 1,
    adc128_2 = 2,
} adc_device_t;

//*****************************************************************************
// Select available adc128d818 channels
// @brief This enumeration specifies the available adc128d818 channels.
//*****************************************************************************
typedef enum {
    adc128_channel0 = 0,
    adc128_channel1 = 1,
    adc128_channel2 = 2,
    adc128_channel3 = 3,
    adc128_channel4 = 4,
    adc128_channel5 = 5,
    adc128_channel6 = 6,
    adc128_channel7 = 7,
} adc_channel_t;

//*****************************************************************************
// List of available adc128d818 slave addresses.
//*****************************************************************************
#define ADC128_0_ADDR 0x1D
#define ADC128_1_ADDR 0x1F
#define ADC128_2_ADDR 0x35

//*****************************************************************************
// adc128d818 registers.
//*****************************************************************************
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

//*****************************************************************************
// adc128d818 operational modes (using the internal reference voltage)
//*****************************************************************************
#define ADC128_MODE0 0x00
#define ADC128_MODE1 0x02
#define ADC128_MODE2 0x04
#define ADC128_MODE3 0x06

//*****************************************************************************
// the internal reference voltage is 2.56V
//*****************************************************************************
#define MAX4173_GAIN        50    // MAX4173 amplyfies the measure voltage
#define ISNS_RESISTOR       0.01  // MAX4173 measures the resistor voltage
#define ADC128_VREF         2.56

#define VREF_12V            14592
#define VREF_LT3120_PROG    4670
#define VREF_5V             5120
#define VREF_3V3            5120
#define VREF_CUR            2560//2560/(MAX4173_GAIN*ISNS_RESISTOR)
#define VREF_2V5            2500
//#define VREF_2V56           2560

#define ADC12_RESOLUTION    12
#define ADC128_RESOLUTION   16

//*****************************************************************************
// ADC current sense OFFSET
//*****************************************************************************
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

typedef struct resistanceTable {
    int8_t Temp;
    float  resistance;
} resistanceTable_t;

//*****************************************************************************
// Initialize adc128 devices. Make sure to initialize I2C interface first.
//
// @brief Verify if adc128 is working or not
// @param adc_number The target adc128 device.
// @return TBD
//*****************************************************************************
void adc128Init
(
    uint8_t adc128Device
);

//*****************************************************************************
// Check adc128 status. Verify if it is working or not
//
// @brief Verify if adc128 is working or not
// @param adc_number The target adc128 device.
// @return TBD
//*****************************************************************************
uint8_t checkAdc128Status
(
    uint8_t adc128Device
);

#endif /* ADC128_H_ */
