/**
 * ************************************************************************
 * 
 * @file msp430_adc12.h
 * @brief This file contains functions of operating adc12 in msp430fr5994.
 * @author bensh / Wayne Lee
 * @date 2024-08-06
 * 
 * ************************************************************************
 * @copyright Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef ADC12_H_
#define ADC12_H_


// List of Includes
#include <source/adc.h>
#include <source/global.h>


/**
 * ************************************************************************
 * @brief Selects the target pin and configures as tertiary module function.
 * @details Selects the target MSP430 pin and configures it as tertiary module function. 
 * For more information, please check the MSP430FR5994 datasheet.
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 * 
 * @param[in] adcChannel : the enumerator of adcMeasurements_t.
 * 
 * @return 0 on success; otherwise, to be defined
 * 
 * @todo Verify the change from uint8_t to enum is workable
 * 
 * ************************************************************************
 */
int configPinAsAdc(adcMeasurements_t adcChannel);


/**
 * ************************************************************************
 * @brief Configure adc12
 * @details Configure the adc12 modules in MSP430FR5994.
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 * 
 * @param[in] none
 * 
 * @return 0 on success; otherwise, to be defined
 * 
 * ************************************************************************
 */
int adc12Config(void);


/**
 * ************************************************************************
 * @brief Configure adc12 memory control.
 * @details Configure each adc12 memory in MSP430FR5994. This configuration
 *  allows to select where each adc measurement should be allocated.
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 * 
 * @param[in] none
 * 
 * @return 0 on success; otherwise, to be defined
 * 
 * 
 * ************************************************************************
 */
int adc12ChannelReference(void);


/**
 * ************************************************************************
 * @brief Initialize MSP430 adc12 module
 * @details Initializes MSP430 12-bit ADC module. 
 *  The initialization includes: pin and adc12 configuration.
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 * 
 * @param[in] none
 * 
 * @return 0 on success; otherwise, to be defined
 * 
 * @todo check the functionality
 * 
 * ************************************************************************
 */
int adc12Init(void);


#endif /* ADC12_H_ */
