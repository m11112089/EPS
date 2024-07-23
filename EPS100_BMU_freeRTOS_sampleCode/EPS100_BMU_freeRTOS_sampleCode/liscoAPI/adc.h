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
#include <global.h>
#include <adc12.h>
#include <interfaceUart.h>
#include <interfaceI2c.h>

//*****************************************************************************
// the internal reference voltage is 2.56V
//*****************************************************************************
#define ADC128_VREF 2.56

#define VREF_BAT    28160
#define VREF_12V    14592
#define VREF_LT3120_PROG    4670
#define VREF_5V     5120
#define VREF_3V3    5120
#define VREF_CUR    1250
#define VREF_2V5    2500

#define ADC12_RESOLUTION    12
#define ADC128_RESOLUTION   16

//*****************************************************************************
// @brief This enumeration specifies the available adc channels (including
// adc12, charger and gauge).
//*****************************************************************************
typedef enum {
    VREF_2V5_VSNS,  // A2
    PCBA_TEMP,  // A11

    MCU_3V3_VSNS,  // A3
    MCU_3V3_ISNS,  // A4

    DELIVERED_POWER_PACK1_VSNS,  // A12
    DELIVERED_POWER_PACK1_ISNS,  // A13
    DELIVERED_POWER_PACK2_VSNS,  // A14
    DELIVERED_POWER_PACK2_ISNS,  // A15
    DELIVERED_POWER_PACK3_VSNS,  // A18
    DELIVERED_POWER_PACK3_ISNS,  // A19

    HEATER_PACK1_VSNS,  // A5
    HEATER_PACK1_ISNS,  // A6
    HEATER_PACK2_VSNS,  // A7
    HEATER_PACK2_ISNS,  // A8
    HEATER_PACK3_VSNS,  // A9
    HEATER_PACK3_ISNS,  // A10

    // Also include here ADC measurements from each charger and gauge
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
    uint8_t adcResolution
);

#endif /* ADC_H_ */
