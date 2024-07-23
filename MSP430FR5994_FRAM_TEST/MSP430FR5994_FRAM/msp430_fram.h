/*
 * msp430_fram.h
 *
 *  Created on: Feb 23, 2024
 *      Author: bensh
 */

#ifndef MSP430_FRAM_H_
#define MSP430_FRAM_H_

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <tiDriver/driverlib.h>
#include <msp430.h>

// ****************************************************************************
// enableFramProtection
// @brief Enable protection of the entire FRAM memory.
// @param None
// @return Result
// ****************************************************************************
int enableFramProtection(void);

// ****************************************************************************
// disableFramProtection
// @brief Disable protection of the entire FRAM memory.
// @param None
// @return Result
// ****************************************************************************
int disableFramProtection(void);

// ****************************************************************************
// enableFramProtectionInterrupt
// @brief Enable interrupt of the FRAM memory protection.
// @param None
// @return Result
// ****************************************************************************
int enableFramProtectionInterrupt(void);

// ****************************************************************************
// disableFramProtectionInterrupt
// @brief Disable interrupt of the FRAM memory protection.
// @param None
// @return Result
// ****************************************************************************
int disableFramProtectionInterrupt(void);

// ****************************************************************************
// framWrite8
// @brief Write uint8 array at the desired memory address.
// @param [srcData] The data to be written
// @param [dstAddr]
// @return Result
// ****************************************************************************
void framWrite8
(
    uint8_t *srcData,
    uint8_t *dstAddr,
    uint16_t dataLen
);

#endif /* MSP430_FRAM_H_ */
