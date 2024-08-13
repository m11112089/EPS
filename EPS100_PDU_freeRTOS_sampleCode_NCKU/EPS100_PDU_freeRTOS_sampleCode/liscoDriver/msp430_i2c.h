/**
 * ************************************************************************
 * 
 * @file msp430_i2c.h
 * @brief This file contains functions of controlling i2c in msp430fr5994.
 * @author bensh / Wayne Lee
 * @date 2024-08-12
 * 
 * ************************************************************************
 * @copyright Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef INTERFACEI2C_H_
#define INTERFACEI2C_H_


// List of Includes
#include <msp430_uart.h>
#include <global.h>

//*****************************************************************************
// I2C Interface
// @brief This enumeration specifies all selectable I2C ports.
//*****************************************************************************
typedef enum {
    B0_I2C = 0,
    B1_I2C = 1,
    B2_I2C = 2,
    B3_I2C = 3,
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

typedef enum I2C_SlaveByteCtrl{
    MST_LEN_BYTE,
    MST_DATA_BYTE,
    MST_CHECK_BYTE,
    SLV_TM_DATA,
} I2C_Control;


/**
 * ************************************************************************
 * @brief Initialize the target I2C interface.
 * @details This function initializes the target I2C interface. 
 *  The initialization configures the baudrate speed and the I2C mode.
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 * 
 * @param[in] i2cBaseAddress : three possible choices.
 * @param[in] i2cBaudrate : baudrate speed.
 * @param[in] i2cMode : Master/Slave Mode.
 * 
 * @return none
 * 
 * @todo functionality of B3_I2C is not implemented yet.
 * 
 * ************************************************************************
 */
void i2cInit(
    i2c_BaseAddress_t i2cBaseAddress,
    i2c_Baudrate_t i2cBaudrate,
    i2c_Mode_t i2cMode);


/**
 * ************************************************************************
 * @brief Write a value to the target register of the slave device via i2c.
 * @details Start a i2c communication from the master to write a value 
 *  to the target register of the slave device.
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 * 
 * @param[in] dev_addr : target slave address.
 * @param[in] reg_addr : target register.
 * @param[in] reg_data : the pointer to the register data.
 * @param[in] count : size of the data to be transmitted (bytes).
 * 
 * @return none
 * 
 * @todo functionality of B3_I2C is not implemented yet.
 * 
 * ************************************************************************
 */
I2C_Mode I2C_Master_WriteReg(
    uint8_t dev_addr,   
    uint8_t reg_addr,   
    uint8_t *reg_data,  
    uint8_t count);


/**
 * ************************************************************************
 * @brief Read a value of the target device.
 * @details Start a i2c communication from the master to read a value 
 *  from the target register of the slave device.
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 * 
 * @param[in] dev_addr : target slave address.
 * @param[in] reg_addr : target register.
 * @param[in] count : size of the data to be transmitted (bytes).
 * @param[in] timeout : out of the waiting time (ms).
 * 
 * @return TBD
 * 
 * @todo The timeout termination is not implemented.
 * 
 * ************************************************************************
 */
I2C_Mode I2C_Master_ReadReg_with_timeout(
    uint8_t dev_addr,
    uint8_t reg_addr,
    uint8_t count,
    uint32_t timeout);

//*****************************************************************************
// @brief slave returns telemetry after receving read command.
// @param none
// @return none
//*****************************************************************************

/**
 * ************************************************************************
 * @brief Slave returns telemetry after receving read command.
 * @details 
 * 
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 * 
 * @param[in] TBD TBD
 * 
 * @return TBD
 * 
 * @todo The function is not implemented.
 * 
 * ************************************************************************
 */
void I2C_Slave_ProcessAsohCmd
(
    void
);

//*****************************************************************************
// Copy the source array (or part of it) and move it to destination array
//
// @brief Copy/Paste array contents.
// @param *source Source array
// @param *dest Destination array
// @param count The size of the data to be received
// @return I2C_Mode Indicates the transmission stage
//*****************************************************************************

/**
 * ************************************************************************
 * @brief Copy/Paste array contents.
 * @details Copy the source array (or part of it) and move it to destination
 *  array.
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 * 
 * @param[in] source : pointer of the source array.
 * @param[in] dest : pointer of the destination array.
 * @param[in] count : size of the data to be received (bytes).
 * 
 * @return I2C_Mode : indicates the transmission stage
 * 
 * ************************************************************************
 */
void CopyArray
(
    uint8_t *source,
    uint8_t *dest,
    uint8_t count
);

void CopyArray_with_delay
(
    uint8_t *source,
    uint8_t *dest,
    uint8_t count
);

#endif /* INTERFACEI2C_H_ */
