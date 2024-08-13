/**
 * ************************************************************************
 * 
 * @file adc.h
 * @brief This file contains functions of adc measurements..
 * @author bensh / Wayne Lee
 * @date 2024-08-07
 * 
 * ************************************************************************
 * @copyright Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef ADC_H_
#define ADC_H_


// List of Includes
#include <adc128.h>
#include <msp430_adc12.h>
#include <msp430_i2c.h>
#include <msp430_uart.h>
#include <global.h>


/**
 * ************************************************************************
 * @brief Enumerate the available adc channels
 * @details This enumeration specifies the available adc channels, including
 *  adc12 and adc128.
 * @author Wayne Lee
 * @date 2024-08-07
 * 
 * ************************************************************************
 */
typedef enum adcChannels{
    VREF_2V5_VSNS      = 0,  // ADC12 CH 2  :: Gain 1
    PCBA_TEMP          = 1,  // ADC0  CH 7  :: PCBA Temp

    CN22_VSYS_ISNS     = 2,  // ADC12 CH 3  :: Gain 0.01*I*80
    CN22_VSYS_VSNS     = 3,  // ADC0  CH 0  :: Gain 57/10
    CN26_VBAT_ISNS     = 4,  // ADC12 CH 4  :: Gain 0.01*I*80
    CN26_VBAT_VSNS     = 5,  // ADC1  CH 0  :: Gain 57/10
    CN31_VBAT_ISNS     = 6,  // ADC12 CH 5  :: Gain 0.01*I*80
    CN31_VBAT_VSNS     = 7,  // ADC1  CH 1  :: Gain 57/10

    CONV_12V_ISNS      = 8,  // ADC0  CH 4  :: Gain 0.01*I*80
    CONV_12V_VSNS      = 9,  // ADC0  CH 1  :: Gain 57/10
    CN33_SW1_12V_ISNS  = 10, // ADC0  CH 5  :: Gain 0.01*I*80
    CN33_SW1_12V_VSNS  = 11, // ADC1  CH 2  :: Gain 57/10
    CN35_SW2_12V_ISNS  = 12, // ADC0  CH 6  :: Gain 0.01*I*80
    CN35_SW2_12V_VSNS  = 13, // ADC1  CH 3  :: Gain 57/10

    CONV_5V_ISNS       = 14, // ADC12 CH 6  :: Gain 0.01*I*80
    CONV_5V_VSNS       = 15, // ADC0  CH 2  :: Gain 94/57
    CN36_5V_ALW1_ISNS  = 16, // ADC12 CH 7  :: Gain 0.01*I*80
    CN36_5V_ALW1_VSNS  = 17, // ADC1  CH 4  :: Gain 94/47
    CN31_5V_ALW2_ISNS  = 18, // ADC12 CH 8  :: Gain 0.01*I*80
    CN31_5V_ALW2_VSNS  = 19, // ADC1  CH 5  :: Gain 94/47
    CN30_5V_SW1_ISNS   = 20, // ADC12 CH16  :: Gain 0.01*I*80
    CN30_5V_SW1_VSNS   = 21, // ADC1  CH 0  :: Gain 94/47
    CN30_5V_SW2_ISNS   = 22, // ADC12 CH17  :: Gain 0.01*I*80
    CN30_5V_SW2_VSNS   = 23, // ADC1  CH 0  :: Gain 94/47
    CN30_5V_SW3_ISNS   = 24, // ADC12 CH18  :: Gain 0.01*I*80
    CN30_5V_SW3_VSNS   = 25, // ADC1  CH 0  :: Gain 94/47
    CN38_5V_SW4_ISNS   = 26, // ADC12 CH19  :: Gain 0.01*I*80
    CN38_5V_SW4_VSNS   = 27, // ADC1  CH 0  :: Gain 94/47

    CONV_3V3_ISNS      = 28, // ADC12 CH 9  :: Gain 0.01*I*80
    CONV_3V3_VSNS      = 29, // ADC0  CH 3  :: Gain 94/57
    CN39_3V3_ALW1_ISNS = 30, // ADC12 CH10  :: Gain 0.01*I*80
    CN39_3V3_ALW1_VSNS = 31, // ADC1  CH 6  :: Gain 94/47
    CN31_3V3_ALW2_ISNS = 32, // ADC12 CH11  :: Gain 0.01*I*80
    CN31_3V3_ALW2_VSNS = 33, // ADC1  CH 7  :: Gain 94/47
    CN30_3V3_SW1_ISNS  = 34, // ADC12 CH12  :: Gain 0.01*I*80
    CN30_3V3_SW1_VSNS  = 35, // ADC1  CH 0  :: Gain 94/47
    CN30_3V3_SW2_ISNS  = 36, // ADC12 CH13  :: Gain 0.01*I*80
    CN30_3V3_SW2_VSNS  = 37, // ADC1  CH 0  :: Gain 94/47
    CN30_3V3_SW3_ISNS  = 38, // ADC12 CH14  :: Gain 0.01*I*80
    CN30_3V3_SW3_VSNS  = 39, // ADC1  CH 0  :: Gain 94/47
    CN37_3V3_SW4_ISNS  = 40, // ADC12 CH15  :: Gain 0.01*I*80
    CN37_3V3_SW4_VSNS  = 41, // ADC1  CH 0  :: Gain 94/47
} adcMeasurements_t;


/**
 * ************************************************************************
 * @brief Reads all ADC measurements.
 * @details This function get all ADC measurements on the PDU board.
 * @author bensh
 * @date 2023-07-23
 * 
 * ************************************************************************
 * 
 * @param[in] none
 * 
 * @return 0 on success; otherwise, to be defined.
 * 
 * ************************************************************************
 */
int getAllAdcData(void);


/**
 * ************************************************************************
 * @brief Read ADC measured values from adc12.
 * @details This function reads voltages/currents/temperature from adc12.
 * @author bensh
 * @date 2024-08-07
 * 
 * ************************************************************************
 * 
 * @param[in] 
 * 
 * @return 
 * 
 * @todo 
 * 
 * ************************************************************************
 */
uint8_t* adc12Read
(
    uint8_t adc12Channel,
    uint8_t *vol
);

//*****************************************************************************
// Get the target  ADC measurement via adc128.
//
// @brief This function reads the target ADC.
// @param none
// @return TBD
//*****************************************************************************
uint8_t* adc128Read
(
    uint8_t adcChannel,
    uint8_t *vol
);

//*****************************************************************************
// Convert the target ADC measurement to mV.
//
// @brief This function converts the ADC measurements to mV.
// @param none
// @return The adc measurement in 16-bits format and in mV units.
//*****************************************************************************
uint16_t adcToMiliVolts
(
    uint8_t* adcData,
    uint16_t vref,
    uint8_t adcResolution
);

//*****************************************************************************
// Convert the target ADC measurement to mA.
//
// @brief This function converts the ADC measurements to mA.
// @param none
// @return The adc measurement in 16-bits format and in mV units.
//*****************************************************************************
uint16_t adcToMiliAmperes
(
    uint8_t* adcData,
    uint16_t vref,
    uint8_t adcResolution,
    uint16_t gain,
    uint16_t div,
    uint16_t offset
);

/**
 * ************************************************************************
 * @brief Estimate the temperature
 * @details Estimate the PCBA temperature based on RT resistance
 * @author bensh
 * @date 2024-08-07
 * 
 * ************************************************************************
 * 
 * @param[in] targetResistance Comment: resistance of the on-board resistor(s) 
 * 
 * @return closest interger temperature 
 * 
 * ************************************************************************
 */
int8_t findClosestTemperature(float targetResistance);

//*****************************************************************************
// Find PCBA temperature
//*****************************************************************************
uint16_t adcToMiliVolts_12bits_RT
(
    uint8_t* adcData,
    uint16_t vref,
    uint8_t adcResolution,
    uint32_t rh
);

#endif /* ADC_H_ */
