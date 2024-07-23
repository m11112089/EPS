/*
 * errorDetectionCheck.h
 *
 *  Created on: Dec 18, 2023
 *      Author: bensh
 */

#ifndef LISCODRIVER_ERRORDETECTIONCHECK_H_
#define LISCODRIVER_ERRORDETECTIONCHECK_H_

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <global.h>

// ****************************************************************************
// error Detection Operation
//
// @brief This function checks every incoming byte. If the obtained checksum
// byte does not match the package check byte, the package is discarded.
// @param checksumData .:. the obtained checksum byte
// @param byte .:. the incoming byte
// @param checksumMode .:. the error detection operator
// @return checksumData .:. the obtained checksum byte
// ****************************************************************************
uint8_t checksumOperation
(
    uint8_t checksumData,
    uint8_t byte,
    uint8_t checksumMode
);

#endif /* LISCODRIVER_ERRORDETECTIONCHECK_H_ */
