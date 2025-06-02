/**
 * ************************************************************************
 * 
 * @file adc.h
 * @brief This file contains functions of adc measurements.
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
#include "source/global.h"
#include "liscoDriver/msp430_adc12.h"
#include "liscoDriver/msp430_i2c.h"
#include "liscoDriver/msp430_uart.h"
#include "liscoDriver/adc128/adc128.h"

// Enumeration of adc channels is defined in /liscoDriver/msp430_adc12.h
typedef enum ADC_CHANNELS adcMeasurements_t;



/**
 * ************************************************************************
 * @Structure of current amplifier parameters 
 * @author Mike Hsu
 * @date 2025-02-19
 * 
 * ************************************************************************
 * 
 * @note The adc measured voltage can be converted to the loading current with a current amplifier.
 * Therefore, we collect all the parameters for each type of current amplifer.
 * 
 * ************************************************************************
 */

typedef struct {
  uint16_t gain2toExp;
  uint8_t _2exponential;
  int16_t offset;
  uint16_t failureThreshold;
}currentAmplifier;


/**
 * ************************************************************************
 * @brief Structure of resistance table
 * @author Wayne Lee
 * @date 2024-08-14
 * 
 * ************************************************************************
 * 
 * @note See source/adc.c also for the details of the table.
 * 
 * ************************************************************************
 */
typedef struct RESISTANCE_TABLE {
    /** Corresponding temperature */
    int8_t Temp;
    /** Resistance */
    float  resistance;
} resistanceTable_t;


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
 * @param[in] adc12Channel : the channel of the ADC12.
 * 
 * @return the pointer of the ADC data array (uint8_t x2).
 * 
 * @todo Complete the function.
 * 
 * ************************************************************************
 */
uint8_t* adc12Read(
    adcMeasurements_t adc12Channel,
    uint8_t *vol
);

void adc12ReadAll(void);

//*****************************************************************************
// Get the target  ADC measurement via adc128.
//
// @brief This function reads the target ADC.
// @param none
// @return TBD
//*****************************************************************************
uint8_t* adc128Read(
    adcMeasurements_t adcChannel,
    uint8_t *vol
);


/**
 * ************************************************************************
 * @brief Convert the ADC value to voltage (mV).
 * @details This function converts the ADC value from the target ADC to 
 *  voltage (mV) .
 * @author bensh
 * @date 2023-07-13
 * 
 * ************************************************************************
 * 
 * @param[in] adcData : pointer of the ADC data array.
 * @param[in] vref : reference voltage of the ADC.
 * @param[in] adcResolution : resolution of the ADC.
 * 
 * @return voltage in mV (16-bit format).
 * 
 * @todo Complete the function.
 * 
 * ************************************************************************
 */
uint16_t adcToMiliVolts(
    uint8_t* adcData,
    uint16_t vref,
    uint8_t adcResolution
);


/**
 * ************************************************************************
 * @brief Convert the ADC value to current (mA).
 * @details This function converts the ADC value from the target ADC to 
 *  current (mA) .
 * @author bensh
 * @date 2023-07-13
 * 
 * ************************************************************************
 * 
 * @param[in] uint8_t* adcData : pointer of the ADC data array.
 * @param[in] uint16_t vref : reference voltage of the ADC.
 * @param[in] uint8_t adcResolution : resolution of the ADC.
 * @param[in] currentAmplifier amp :  Collection of the parameters of the ampplifier to transform the measured ADC MiliVolts into the estimated loading current (mA) 
 * @return current in mA (16-bit format).
 * 
 * ************************************************************************
 */

uint16_t adcToMiliAmperes(
    uint8_t* adcData,
    uint16_t vref,
    uint8_t adcResolution,
    currentAmplifier amp
);

/**
 * ************************************************************************
 * @brief Calculate the temperature based on the RT resistance.
 * @details Find the PCBA closest temperature based on RT resistance
 * @author bensh
 * @date 2023-07-23
 * 
 * ************************************************************************
 * 
 * @param[in] targetResistance : resistance of the on-board resistor(s) 
 * 
 * @return closest interger temperature 
 * 
 * ************************************************************************
 */
uint16_t findClosestTemperature(float targetResistance);


/**
 * ************************************************************************
 * @brief Calculate the temperature based on the RT resistance.
 * @details Find the PCBA closest temperature based on RT resistance
 * @author bensh
 * @date 2023-07-23
 * 
 * ************************************************************************
 * 
 * @param[in] adcData : pointer of the ADC data array.
 * @param[in] vref : reference voltage of the ADC.
 * @param[in] adcResolution : resolution of the ADC.
 * @param[in] rh : unknown
 * 
 * @return closest interger temperature 
 * 
 * @todo Find out what is the rh.
 * 
 * ************************************************************************
 */
uint16_t adcToMiliVolts_12bits_RT(
    uint8_t *adcData,
    uint16_t vref,
    uint8_t adcResolution,
    uint32_t rh);


#endif 
