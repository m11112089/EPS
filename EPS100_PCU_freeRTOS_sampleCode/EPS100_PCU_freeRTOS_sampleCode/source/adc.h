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
#include <adc128.h>
//#include <msp430_uart.h>
#include <msp430_adc12.h>
//#include <msp430_i2c.h>
#include <sendTelemetry.h>

//*****************************************************************************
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
// DEFINES
//*****************************************************************************
#define RESISTOR_10_NK 10
#define SYS_3V3     3300

#define MAX4137_GAIN            2
#define MAX4137_DIV             1
#define MAX4137_ISNS_OFFSET     106 //116

//*****************************************************************************
// the internal reference voltage is 2.56V
//*****************************************************************************
#define VREF_17V    28160
#define VREF_3V3    5120  // for MCU 3V3 through ADC128

#define VREF_CUR    2560

#define VREF_2V5    2500  // for MSP430 calibration
#define VREF_2V56   2560  // for MSP430 calibration

#define ADC12_RESOLUTION 12
#define ADC128_RESOLUTION 16

//*****************************************************************************
// STRUCTS
//*****************************************************************************
typedef struct resistanceTable {
    int8_t Temp;
    float  resistance;
} resistanceTable_t;

//*****************************************************************************
// @brief gets all ADC measurements.
// @param none
// @return TBD
//*****************************************************************************
int getAllAdcData(void);

//*****************************************************************************
// @brief gets the target ADC measurement.
// @param none
// @return TBD
//*****************************************************************************
void adc12Read
(
    uint8_t adc12Channel,
    uint8_t *vol
);

void adc12_read_all(void);

//*****************************************************************************
// @brief reads the target ADC via adc128.
// @param none
// @return TBD
//*****************************************************************************
uint8_t* adc128Read
(
    uint8_t adcChannel,
    uint8_t *vol
);

//*****************************************************************************
// @brief converts the target ADC measurement to mV.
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
// @brief converts the ADC measurements to mA.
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

//*****************************************************************************
// @brief estimates temperature based on RT resistance.
// @param [rtResistance] .:. the measured resistance
// @return the estimated temperature
//*****************************************************************************
uint16_t findClosestTemperature(float rtResistance);

//*****************************************************************************
// @brief perform temperature estimation based on the measured voltage.
// @param [adcData] .:. the measured voltage
// @param [vref] .:. adc reference voltage
// @param [adcResolution] .:. adc resolution
// @param [rh] .:.
// @return the estimated temperature
//*****************************************************************************
uint16_t adcToMiliVolts_12bits_RT
(
    uint8_t* adcData,
    uint16_t vref,
    uint8_t adcResolution,
    uint32_t rh
);

#endif /* ADC_H_ */
