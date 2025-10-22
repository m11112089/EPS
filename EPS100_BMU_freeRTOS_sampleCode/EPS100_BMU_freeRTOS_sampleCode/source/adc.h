/*
 * adc.h
 *
 *  Created on: Oct 11, 2023
 *      Author: bensh
 */

#ifndef ADC_H_
#define ADC_H_

//*****************************************************************************
// INCLUDES
//*****************************************************************************
#include <global.h>
#include <msp430_adc12.h>
#include <msp430_uart.h>
#include <msp430_i2c.h>

//*****************************************************************************
// DEFINES
//*****************************************************************************
#define MAX4173_GAIN        50    // MAX4173 amplyfies the measure voltage
#define ISNS_RESISTOR       0.01  // MAX4173 measures the resistor voltage
#define ADC128_VREF         2.56

#define VREF_BAT            28160
#define VREF_12V            14592

#define VREF_LT3120_PROG    4670
#define VREF_5V             5000 // = 2.5 * 1000 * 2// 5120
#define VREF_3V3            5120
#define VREF_CUR            2500/(50*ISNS_RESISTOR) //2560/(50*ISNS_RESISTOR)
#define VREF_2V5            2500

#define ADC12_RESOLUTION    12
#define ADC128_RESOLUTION   16

//*****************************************************************************
// ADC current sense OFFSET
//*****************************************************************************
#define RESISTOR_10_NK 10
#define SYS_3V3     3300

#define MAX4137_GAIN            1
#define MAX4137_DIV             1
#define MAX4137_ISNS_OFFSET     0xC6
#define MAX4137_ISNS_OFFSET_2   0x153
#define MAX4137_ISNS_OFFSET_3   0xCB


//*****************************************************************************
// STRUCTS
//*****************************************************************************
typedef struct resistanceTable {
    int8_t Temp;
    float  resistance;
} resistanceTable_t;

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
int getAllAdcData
(
    void
);

void adc12ReadAll(void);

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
    uint8_t adcResolution,
    uint16_t gain,
    uint16_t div,
    uint16_t offset
);

//*****************************************************************************
// Estimate the PCBA temperature based on RT resistance
//*****************************************************************************
uint16_t findClosestTemperature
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

#endif /* ADC_H_ */
