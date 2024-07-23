/*
 * msp430_fram.c
 *
 *  Created on: Feb 23, 2024
 *      Author: bensh
 */

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <msp430_fram.h>

// ****************************************************************************
// Functions
// ****************************************************************************
uint8_t temp;
uint8_t temp2;
uint8_t temp1;

// ****************************************************************************
// See msp430_fram.h for details of how to use this function.
// ****************************************************************************
int enableFramProtection(void)
{
    // Enable global FRAM memory protection
    FRCTL0 = FRCTLPW | WPROT;

    return 0;
}

// ****************************************************************************
// See msp430_fram.h for details of how to use this function.
// ****************************************************************************
int disableFramProtection(void)
{
    // Enable global FRAM memory protection
    FRCTL0 = FRCTLPW;

    return 0;
}

// ****************************************************************************
// See msp430_fram.h for details of how to use this function.
// ****************************************************************************
int enableFramProtectionInterrupt(void)
{
    // Interrupt enable for global FRAM memory protection
    GCCTL0 |= WPIE;

    return 0;
}

// ****************************************************************************
// See msp430_fram.h for details of how to use this function.
// ****************************************************************************
int disableFramProtectionInterrupt(void)
{
    // Interrupt enable for global FRAM memory protection
    GCCTL0 &= ~WPIE;

    return 0;
}

// ****************************************************************************
// See msp430_fram.h for details of how to use this function.
// ****************************************************************************
void framWrite8
(
    uint8_t *srcData,
    uint8_t *dstAddr,
    uint16_t dataLen
)
{
    disableFramProtection();
    while (dataLen > 0) {
        *dstAddr++ = *srcData++;
        dataLen--;
    }
    enableFramProtection();
}

// ****************************************************************************
// See msp430_fram.h for details of how to use this function.
// ****************************************************************************
void framWrite16
(
    uint16_t *srcData,
    uint16_t *dstAddr,
    uint16_t dataLen
)
{
    disableFramProtection();
    while (dataLen > 0) {
        *dstAddr++ = *srcData++;
        dataLen--;
    }
    enableFramProtection();
}

// ****************************************************************************
// See msp430_fram.h for details of how to use this function.
// ****************************************************************************
void framWrite32
(
    uint32_t *srcData,
    uint32_t *dstAddr,
    uint16_t dataLen
)
{
    disableFramProtection();
    while (dataLen > 0) {
        *dstAddr++ = *srcData++;
        dataLen--;
    }
    enableFramProtection();
}
