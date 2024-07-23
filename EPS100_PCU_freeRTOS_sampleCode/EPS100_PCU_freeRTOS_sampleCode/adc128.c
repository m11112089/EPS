/*
 * lpdu_adc128.c
 *
 *  Created on: Jul 26, 2023
 *      Author: bensh
 */

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <adc12.h>
#include <adc128.h>
#include <global.h>
#include <interfaceI2c.h>
#include <interfaceUart.h>

//*****************************************************************************
// List of Variables
//*****************************************************************************

//*****************************************************************************
// List of Functions
//*****************************************************************************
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
            //  @ channel#1 .:. CN1_CN3_BCR_VSNS
            //  @ channel#2 .:. CN1_CN3_BCR_ISNS
            //  @ channel#3 .:. CN4_VBUS_VSNS
            //  @ channel#4 .:. CN4_VBUS_ISNS
            //  @ channel#5 .:. MCU_VSNS
            //  @ channel#6 .:. MCU_ISNS
            //  @ channel#7 .:. VREF_ADC128_VSNS
            //  @ channel#8 .:. PCBA_TEMP
            I2C_Master_WriteReg(ADC128_0_ADDR, ADV_CONFIG_REG, adc128_mode0, sizeof(adc128_mode0));
            I2C_Master_WriteReg(ADC128_0_ADDR, CONVERSION_RATE_REG, measurement_mode, sizeof(measurement_mode));
            I2C_Master_WriteReg(ADC128_0_ADDR, CONFIG_REG, startADC, sizeof(startADC));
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

#ifdef ENABLE_DATA_TRANSMISSION
    EUSCI_A_UART_transmitData(EUSCI_A3_BASE, revisionIdReg[0]);
#endif

    if (*revisionIdReg == 0x09) {
        return 0;
    } else {
        return 1;
    }
}
