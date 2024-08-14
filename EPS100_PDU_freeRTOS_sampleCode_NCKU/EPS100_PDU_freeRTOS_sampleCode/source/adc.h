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
#include "liscoDriver/msp430_adc12.h"
#include <msp430_i2c.h>
#include <msp430_uart.h>
#include <global.h>

// Enumeration of adc channels is defined in ./liscotech/msp430_adc12.h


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
