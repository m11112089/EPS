/*
 * adc.h
 *
 *  Created on: Oct 11, 2023
 *      Author: bensh
 */

#ifndef ADC_H_
#define ADC_H_

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <adc128.h>
#include <msp430_adc12.h>
#include <msp430_i2c.h>
#include <msp430_uart.h>
#include <global.h>

//*****************************************************************************
// @brief This enumeration specifies the available adc channels (including
// adc12 and adc128).
//*****************************************************************************
typedef enum {
    VREF_2V5_VSNS,  // ADC12 CH2  :: Gain 1
    PCBA_TEMP,                                      // ADC0 CH7  :: PCBA Temp

    CN22_VSYS_ISNS,  // ADC12 CH3  :: Gain 0.01*I*80
    CN22_VSYS_VSNS,                              // ADC0 CH0  :: Gain 57/10
    CN26_VBAT_ISNS,  // ADC12 CH4  :: Gain 0.01*I*80
    CN26_VBAT_VSNS,                 // ADC1 CH 0  :: Gain 57/10
    CN31_VBAT_ISNS,  // ADC12 CH5  :: Gain 0.01*I*80
    CN31_VBAT_VSNS,                 // ADC1 CH 1  :: Gain 57/10

    CONV_12V_ISNS,                                  // ADC0 CH4  :: Gain 0.01*I*80
    CONV_12V_VSNS,                                  // ADC0 CH1  :: Gain 57/10
    CN33_SW1_12V_ISNS,                              // ADC0 CH5  :: Gain 0.01*I*80
    CN33_SW1_12V_VSNS,                  // ADC1 CH 2  :: Gain 57/10
    CN35_SW2_12V_ISNS,                              // ADC0 CH6  :: Gain 0.01*I*80
    CN35_SW2_12V_VSNS,                  // ADC1 CH 3  :: Gain 57/10

    CONV_5V_ISNS,  // ADC12 CH6  :: Gain 0.01*I*80
    CONV_5V_VSNS,                                   // ADC0 CH2  :: Gain 94/57
    CN36_5V_ALW1_ISNS,  // ADC12 CH7  :: Gain 0.01*I*80
    CN36_5V_ALW1_VSNS,                   // ADC1 CH 4  :: Gain 94/47
    CN31_5V_ALW2_ISNS,  // ADC12 CH8  :: Gain 0.01*I*80
    CN31_5V_ALW2_VSNS,                   // ADC1 CH 5  :: Gain 94/47
    CN30_5V_SW1_ISNS,  // ADC12 CH16  :: Gain 0.01*I*80
    CN30_5V_SW1_VSNS,        // ADC1 CH 0  :: Gain 94/47
    CN30_5V_SW2_ISNS,  // ADC12 CH17  :: Gain 0.01*I*80
    CN30_5V_SW2_VSNS,        // ADC1 CH 0  :: Gain 94/47
    CN30_5V_SW3_ISNS,  // ADC12 CH18  :: Gain 0.01*I*80
    CN30_5V_SW3_VSNS,        // ADC1 CH 0  :: Gain 94/47
    CN38_5V_SW4_ISNS,  // ADC12 CH19  :: Gain 0.01*I*80
    CN38_5V_SW4_VSNS,        // ADC1 CH 0  :: Gain 94/47

    CONV_3V3_ISNS,  // ADC12 CH9  :: Gain 0.01*I*80
    CONV_3V3_VSNS,                                  // ADC0 CH3  :: Gain 94/57
    CN39_3V3_ALW1_ISNS,  // ADC12 CH10  :: Gain 0.01*I*80
    CN39_3V3_ALW1_VSNS,                  // ADC1 CH 6  :: Gain 94/47
    CN31_3V3_ALW2_ISNS,  // ADC12 CH11  :: Gain 0.01*I*80
    CN31_3V3_ALW2_VSNS,                  // ADC1 CH 7  :: Gain 94/47
    CN30_3V3_SW1_ISNS,  // ADC12 CH12  :: Gain 0.01*I*80
    CN30_3V3_SW1_VSNS,       // ADC1 CH 0  :: Gain 94/47
    CN30_3V3_SW2_ISNS,  // ADC12 CH13  :: Gain 0.01*I*80
    CN30_3V3_SW2_VSNS,       // ADC1 CH 0  :: Gain 94/47
    CN30_3V3_SW3_ISNS,  // ADC12 CH14  :: Gain 0.01*I*80
    CN30_3V3_SW3_VSNS,       // ADC1 CH 0  :: Gain 94/47
    CN37_3V3_SW4_ISNS,  // ADC12 CH15  :: Gain 0.01*I*80
    CN37_3V3_SW4_VSNS,       // ADC1 CH 0  :: Gain 94/47
} adcMeasurements_t;

//*****************************************************************************
// Get all ADC measurements on the PDU board.
//
// @brief This function reads all ADC measurements.
// @param none
// @return TBD
//*****************************************************************************
int getAllAdcData(void);

//*****************************************************************************
// Get the target  ADC measurement via adc12.
//
// @brief This function reads the target ADC.
// @param none
// @return TBD
//*****************************************************************************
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

#endif /* ADC_H_ */
