/**
 * ************************************************************************
 * 
 * @file taskParse.h
 * @brief This file defines a FreeRTOS task to handle the I2C command 
 *  parsing routine from the I2C master device (i.e., OBC100).
 * @details The details of each command please see the I2C protocol.pdf.
 * @author bensh / Wayne Lee
 * @date 2024-08-16 (Created: 2024-04-02)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */

#ifndef SOURCE_TASKPARSE_H_
#define SOURCE_TASKPARSE_H_

// List of Includes
#include "source/global.h"
#include "liscoDriver/msp430_i2c.h"


/**
 * ************************************************************************
 * @brief Parse the command from the I2C master device and execute the 
 *  corresponding command.
 * @details This function creates a FreeRTOS task and a I2C queue to handle
 *  the I2C command from the I2C master device (i.e., OBC100). Implementation
 *  of the task is divded into two modes: 
 *  - RX_REG_ADDRESS_MODE
 *  - RX_DATA_MODE
 *  
 *  In the RX_REG_ADDRESS_MODE, the task calls the I2C_Slave_ProcessCMD().
 *  In the RX_DATA_MODE, the task calls the I2C_Slave_TransactionDone().
 * 
 *  Please see the corresponding functions for more details.
 * 
 * @author bensh
 * @date 2024-04-02
 * 
 * ************************************************************************
 * 
 * @param[in] pvParameters : the pointer to the parameters of the task.
 * 
 * @bug I2C bus halts too long when the commands 0xE0, 0xE1, and 0xE2 are 
 *  received. It is because of the delay in the communication to acquire the
 *  data from the ADC on other boards via RS-422.
 * 
 * @todo Develop the rest of functions to parse the I2C command and execute
 *  the corresponding command.
 * 
 * ************************************************************************
 */
void taskParse(void *pvParameters);


/**
 * ************************************************************************
 * @brief Computes the checksum for a given packet of data.
 *
 * @details This function calculates the checksum by performing a bitwise 
 *  XOR operation on all the bytes in the packet, except the last byte. The 
 *  checksum is used to verify the integrity of the data.
 * @author bensh
 * @date 2024-04-02
 * 
 * ************************************************************************
 * 
 * @param[in] pcktData : pointer to the packet data as an array of uint8_t.
 * @param[in] pcktLen : length of the packet in bytes.
 *
 * @return the computed checksum as a uint8_t value.
 *
 * @note The checksum is calculated by XORing each byte in the packet, 
 *  excluding the last byte. This method can help detect data corruption 
 *  during transmission.
 *
 * ************************************************************************
 */
uint8_t computeTmChecksum(uint8_t* pcktData, uint8_t pcktLen);

/**
 * ************************************************************************
 * @brief Process the command received from the I2C master device.
 * @details This function is called when the PDU I2C bus in the 
 *  RX_REG_ADDRESS_MODE.
 * @author Wayne Lee
 * @date 2024-08-16
 * 
 * ************************************************************************
 * 
 * @param[in] cmd : the command received from the I2C master device.
 * 
 * @return none
 * 
 * @todo Develop the rest of functions to parse the I2C command and execute.
 * 
 * ************************************************************************
 */
void I2C_Slave_ProcessCMD(uint8_t cmd);


/**
 * ************************************************************************
 * @brief Copy the data array from the source (buffer) to the destination.
 * @author bensh / Wayne Lee
 * @date 2024-04-02
 * 
 * ************************************************************************
 * 
 * @param[in] source : pointer of the source array.
 * @param[in] dest : pointer of the destination array.
 * @param[in] count : size of the data to be received (bytes).
 * 
 * @return the state of the i2c communication. (I2C_Mode)
 * 
 * @deprecated The function seems to be deprecated and not be used.
 * 
 * ************************************************************************
 */
void CopyArray_B1(uint8_t *source, uint8_t *dest, uint8_t count);


/**
 * ************************************************************************
 * @brief Execute the corresponding operations when receiving the data.
 * @details This function is called when the PDU I2C bus in the RX_DATA_MODE.
 * @author bensh
 * @date 2024-04-02
 * 
 * ************************************************************************
 * 
 * @param[in] cmd : the command received from the I2C master device.
 * 
 * @return none
 * 
 * @todo Develop the rest of functions to parse the I2C command and execute.
 * 
 * ************************************************************************
 */
void I2C_Slave_TransactionDone(uint8_t cmd);


#endif