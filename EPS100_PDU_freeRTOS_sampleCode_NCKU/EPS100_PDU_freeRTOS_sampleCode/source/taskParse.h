/*
 * taskParse.h
 *
 *  Created on: Apr 2, 2024
 *      Author: bensh
 */

#ifndef SOURCE_TASKPARSE_H_
#define SOURCE_TASKPARSE_H_

#include <global.h>
#include <msp430_i2c.h>

void taskParse(void *pvParameters);

uint8_t computeTmChecksum
(
     uint8_t* pcktData,
     uint8_t pcktLen
);

void I2C_Slave_ProcessCMD(uint8_t cmd);
void CopyArray_B1(uint8_t *source, uint8_t *dest, uint8_t count);
void I2C_Slave_TransactionDone(uint8_t cmd);


#endif /* SOURCE_TASKPARSE_H_ */
