/*
 * pcu_i2c.h
 *
 *  Created on: Jul 21, 2023
 *      Author: bensh
 */

#ifndef INTERFACEI2C_H_
#define INTERFACEI2C_H_

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <global.h>

//*****************************************************************************
// I2C Interface
// @brief This enumeration specifies all selectable I2C ports.
//*****************************************************************************
typedef enum {
    ADC_B0_I2C = 0,
    CN40_B1_I2C = 1,
    CN57_B2_I2C = 2,
} i2c_BaseAddress_t;

//*****************************************************************************
// I2C Baudrate
// @brief This enumeration specifies all available I2C baudrate speeds.
//*****************************************************************************
typedef enum {
    I2C_BAUDRATE_100KHZ = 0,
    I2C_BAUDRATE_400KHZ = 1,
} i2c_Baudrate_t;

//*****************************************************************************
// I2C Master/Slave Mode
// @brief This enumeration specifies I2C operational modes.
//*****************************************************************************
typedef enum {
    MASTER_MODE = 0,
    SLAVE_MODE = 1,
} i2c_Mode_t;

//*****************************************************************************
// I2C Mode
// @brief This enumeration specifies I2C transmission modes.
//*****************************************************************************
typedef enum I2C_ModeEnum{
    IDLE_MODE,
    NACK_MODE,
    TX_REG_ADDRESS_MODE,
    RX_REG_ADDRESS_MODE,
    TX_DATA_MODE,
    RX_DATA_MODE,
    SWITCH_TO_RX_MODE,
    SWITHC_TO_TX_MODE,
    TIMEOUT_MODE,
} I2C_Mode;

//*****************************************************************************
// I2C Initialization
//
// @brief This function initializes the target I2C interface. The initialization
// configures the baudrate speed and the I2C mode.
// @param i2cBaseAddress The board has three possible choices (i2c_BaseAddress_t)
// @param i2cBaudrate The baudrate speed (i2c_Baudrate_t)
// @param i2cMode Master/Slave Mode (i2c_masterMode_t)
// @return TBD
//*****************************************************************************
void i2c_init
(
    i2c_BaseAddress_t i2cBaseAddress,
    i2c_Baudrate_t i2cBaudrate,
    i2c_Mode_t i2cMode
);

//*****************************************************************************
// Write a value to the target register of the target device.
//
// @brief This function writes a value to the target device.
// @param dev_addr The target slave address
// @param reg_addr The target register
// @param reg_data The value
// @param count The size of the data to be transmitted
// @return TBD
//*****************************************************************************
I2C_Mode I2C_Master_WriteReg
(   
    i2c_BaseAddress_t bus,
    uint8_t dev_addr,   //slave_addr
    uint8_t reg_addr,   //reg_addr
    uint8_t *reg_data,  //txdata
    uint8_t count       //len
);

//*****************************************************************************
// Read a value of the target register of the target device.
//
// @brief This function read a value of the target device.
// @param dev_addr The target slave address
// @param reg_addr The target register
// @param count The size of the data to be received
// @param timeout
// @return TBD
//*****************************************************************************
I2C_Mode I2C_Master_ReadReg
(   
    i2c_BaseAddress_t bus,
    uint8_t dev_addr,
    uint8_t reg_addr,
    uint8_t count
);

void CopyArray
(
    uint8_t *source,
    uint8_t *dest,
    uint8_t count
);

#endif /* INTERFACEI2C_H_ */
