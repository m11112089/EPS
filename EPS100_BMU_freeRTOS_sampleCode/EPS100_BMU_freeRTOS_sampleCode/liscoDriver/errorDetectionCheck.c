/*
 * errorDetectionCheck.c
 *
 *  Created on: Dec 18, 2023
 *      Author: bensh
 */

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <errorDetectionCheck.h>

// ****************************************************************************
// See errorDetectionCheck.h for details of how to use this function.
// ****************************************************************************
uint8_t checksumOperation(uint8_t checksumData, uint8_t byte, uint8_t checksumMode) {
    switch (checksumMode) {
        case XOR_MODE:
            checksumData ^= byte;
            break;
        default:
            break;
    }
    return checksumData;
}
