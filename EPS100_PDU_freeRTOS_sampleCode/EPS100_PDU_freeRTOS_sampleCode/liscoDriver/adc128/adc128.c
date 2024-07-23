/*
 * lpdu_adc128.c
 *
 *  Created on: Jul 26, 2023
 *      Author: bensh
 */

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <adc128.h>

//*****************************************************************************
// List of Variables
//*****************************************************************************
extern uint8_t startADC[1];

#pragma PERSISTENT( adc128_mode1 )
uint8_t adc128_mode1[1] = {ADC128_MODE1};

#pragma PERSISTENT( adc128_mode0 )
uint8_t adc128_mode0[1] = {ADC128_MODE0};

#pragma PERSISTENT( measurement_mode )
uint8_t measurement_mode[1] = {0x01};

#pragma PERSISTENT( startADC )
uint8_t startADC[1] = {0x01};

//*****************************************************************************
// See lpdu_adc128.h for details of how to use this function.
//*****************************************************************************
void adc128Init
(
    uint8_t adc128Device
)
{
    //  # Initialize variables #  //
    //uint8_t adc128_mode1[1] = {ADC128_MODE1};  // 8 voltage measurements.
    //uint8_t adc128_mode0[1] = {ADC128_MODE0};  // 7 voltage + 1 temp measurements.

    //uint8_t measurement_mode[1] = {0x01};  // Single shot or continuous measurement.
    //uint8_t startADC[1] = {0x01};

    switch (adc128Device)
    {
        case adc128_0:
            //  # Initiliaze ADC128D818 #1 #  //
            //  @ brief
            //  @ channel#1 .:. Vsys Voltage
            //  @ channel#2 .:. 12V Converter Voltage
            //  @ channel#3 .:. 5V Converter Voltage
            //  @ channel#4 .:. 3V3 Converter Voltage
            //  @ channel#5 .:. 12V Converter Current
            //  @ channel#6 .:. 12V SW1 Current
            //  @ channel#7 .:. 12V SW2 Current
            //  @ channel#8 .:. PCBA Temperature
            I2C_Master_WriteReg(ADC128_0_ADDR, ADV_CONFIG_REG, adc128_mode0, sizeof(adc128_mode0));
            I2C_Master_WriteReg(ADC128_0_ADDR, CONVERSION_RATE_REG, measurement_mode, sizeof(measurement_mode));
            I2C_Master_WriteReg(ADC128_0_ADDR, CONFIG_REG, startADC, sizeof(startADC));
            break;
        case adc128_1:
            //  # Initialize ADC128D818 #2 #  //
            //  @ brief
            //  @ channel#1 .:. BAT AlwaysON1 Voltage
            //  @ channel#2 .:. BAT AlwaysON2 Voltage
            //  @ channel#3 .:. 12V Switchable1 Voltage
            //  @ channel#4 .:. 12V Switchable2 Voltage
            //  @ channel#5 .:. 5V AlwaysON1 Voltage
            //  @ channel#6 .:. 5V AlwaysON2 Voltage
            //  @ channel#7 .:. 3V3 AlwaysON1 Voltage
            //  @ channel#8 .:. 3V3 AlwaysON2 Voltage
            I2C_Master_WriteReg(ADC128_1_ADDR, ADV_CONFIG_REG, adc128_mode1, sizeof(adc128_mode1));
            I2C_Master_WriteReg(ADC128_1_ADDR, CONVERSION_RATE_REG, measurement_mode, sizeof(measurement_mode));
            I2C_Master_WriteReg(ADC128_1_ADDR, CONFIG_REG, startADC, sizeof(startADC));
            break;
        case adc128_2:
            //  # Initialize ADC128D818 #3 #  //
            //  @ brief
            //  @ channel#1 .:. 5V Switchable1 Voltage
            //  @ channel#2 .:. 5V Switchable1 Voltage
            //  @ channel#3 .:. 5V Switchable1 Voltage
            //  @ channel#4 .:. 5V Switchable1 Voltage
            //  @ channel#5 .:. 3V3 Switchable1 Voltage
            //  @ channel#6 .:. 3V3 Switchable1 Voltage
            //  @ channel#7 .:. 3V3 Switchable1 Voltage
            //  @ channel#8 .:. 3V3 Switchable1 Voltage
            I2C_Master_WriteReg(ADC128_2_ADDR, ADV_CONFIG_REG, adc128_mode1, sizeof(adc128_mode1));
            I2C_Master_WriteReg(ADC128_2_ADDR, CONVERSION_RATE_REG, measurement_mode, sizeof(measurement_mode));
            I2C_Master_WriteReg(ADC128_2_ADDR, CONFIG_REG, startADC, sizeof(startADC));
            break;
        default:
            break;
    }

}

//*****************************************************************************
// See lpdu_adc128.h for details of how to use this function.
//*****************************************************************************
uint8_t revisionIdReg[1];

uint8_t checkAdc128Status
(
    uint8_t adc128Device
)
{
    I2C_Master_ReadReg_with_timeout(ADC128_2_ADDR, REVISION_ID_REG, sizeof(revisionIdReg), 100);
    CopyArray(ReceiveBuf, revisionIdReg, sizeof(revisionIdReg));

    EUSCI_A_UART_transmitData(EUSCI_A3_BASE, revisionIdReg[0]);
#ifdef ENABLE_DATA_TRANSMISSION
    EUSCI_A_UART_transmitData(EUSCI_A3_BASE, revisionIdReg[0]);
#endif

    if (*revisionIdReg == 0x09) {
        return 0;
    } else {
        return 1;
    }
}
