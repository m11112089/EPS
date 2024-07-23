/*
 * adc12.h
 *
 *  Created on: Jul 21, 2023
 *      Author: bensh
 */

#ifndef ADC12_H_
#define ADC12_H_

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <source/adc.h>
#include <source/global.h>

//*****************************************************************************
// Initializes MSP430 12-bit ADC module. The initialization includes: pin and
// adc12 configuration.
//
// @brief Initialize MSP430 adc12 module
// @param none
// @return TBD
//*****************************************************************************
int adc12Init
(
    void
);

//*****************************************************************************
// Selects the target MSP430 pin and configures it as tertiary module function
// For more info, please check the MSP430 datasheet.
//
// @brief Selects the target pin and configures as tertiary module function.
// @param [adcChannel] The target MSP430 pin
// @return TBD
//*****************************************************************************
int configPinAsAdc
(
    uint8_t adcChannel
);

//*****************************************************************************
// Configures MSP430 adc12.
//
// @brief Configures MSP430 adc12 module
// @param none
// @return TBD
//*****************************************************************************
int adc12Config
(
    void
);

//*****************************************************************************
// Configures each adc12 memory. This configuration allows to select where each
// adc measurement should be allocated.
//
// @brief Configures adc12 memory control.
// @param none
// @return TBD
//*****************************************************************************
int adc12ChannelReference
(
    void
);

//*****************************************************************************
// Estimate the PCBA temperature based on RT resistance
//*****************************************************************************
int8_t findClosestTemperature
(
    float targetResistance
);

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

#endif /* ADC12_H_ */
