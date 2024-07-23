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
#include <global.h>
#include <adc.h>

//*****************************************************************************
// @brief initializes MSP430 12-bit ADC module. The initialization includes:
//  pin and adc12 configuration.
// @param none
// @return TBD
//*****************************************************************************
uint8_t adc12Init
(
    void
);

//*****************************************************************************
// @brief Selects the target MSP430 pin and configures it as tertiary module
//  function. For more info, please check the MSP430 datasheet.
// @param [adcChannel] The target MSP430 pin
// @return TBD
//*****************************************************************************
uint8_t configPinAsAdc
(
    uint8_t adcChannel
);

//*****************************************************************************
// @brief Configures MSP430 adc12 module
// @param none
// @return TBD
//*****************************************************************************
uint8_t adc12Config
(
    void
);

//*****************************************************************************
// @brief Configures each adc12 memory. This configuration allows to select
//  where each adc measurement should be allocated.
// @param none
// @return TBD
//*****************************************************************************
uint8_t adc12ChannelReference
(
    void
);

#endif /* ADC12_H_ */
