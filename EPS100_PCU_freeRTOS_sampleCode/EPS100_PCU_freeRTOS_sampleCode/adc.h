/*
 * adc.h
 *
 *  Created on: Oct 11, 2023
 *      Author: bensh
 */

#ifndef ADC_H_
#define ADC_H_

#include <global.h>
#include <adc12.h>
#include <adc128.h>
#include <interfaceUart.h>
#include <interfaceI2c.h>
#include <sendTelemetry.h>

//*****************************************************************************
// On the PDU board, there are several ADC measurement available. They are
// listed below.
// @brief This enumeration specifies the available adc channels (including
// adc12 and adc128).
//*****************************************************************************
typedef enum {
    VREF_2V5_VSNS,  //  ADC12  //
    SPX_VSNS,
    SPX_MPPT_VSNS,
    SPX_BCR_VSNS,
    SPX_ISNS,
    SPX_MPPT_ISNS,
    SPY_VSNS,
    SPY_MPPT_VSNS,
    SPY_BCR_VSNS,
    SPY_ISNS,
    SPY_MPPT_ISNS,
    SPZ_VSNS,
    SPZ_MPPT_VSNS,
    SPZ_BCR_VSNS,
    SPZ_ISNS,
    SPZ_MPPT_ISNS,
    CN1_CN3_BCR_VSNS,  //  ADC128  //
    CN1_CN3_BCR_ISNS,
    CN4_VBUS_VSNS,
    CN4_VBUS_ISNS,
    MCU_VSNS,
    MCU_ISNS,
    VREF_ADC128_VSNS,
    PCBA_TEMP,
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
    uint8_t adcResolution
);

#endif /* ADC_H_ */
