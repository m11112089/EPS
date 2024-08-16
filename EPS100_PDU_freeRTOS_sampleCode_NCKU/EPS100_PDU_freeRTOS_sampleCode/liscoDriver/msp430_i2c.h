/**
 * ************************************************************************
 * 
 * @file msp430_i2c.h
 * @brief This file contains functions of controlling the i2c interface in
 *  msp430fr5994.
 * @author bensh / Wayne Lee
 * @date 2024-08-12
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef INTERFACEI2C_H_
#define INTERFACEI2C_H_


// List of Includes
#include "msp430_uart.h"
#include "source/global.h"


/**
 * ************************************************************************
 * @brief Enumerate the available i2c ports
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 * 
 * @todo Complete the documentation
 * 
 * ************************************************************************
 */
typedef enum I2C_PORT {
    /** ADC128 I2C address */
    B0_I2C = 0,
    /** OBC I2C address (CN40) */
    B1_I2C = 1,
    /** Reserved I2C address (CN57) */
    B2_I2C = 2,
    /** TBD */
    B3_I2C = 3,
} i2c_BaseAddress_t;


/**
 * ************************************************************************
 * @brief Enumerate the available i2c baudrate speeds
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 */
typedef enum I2C_BAUDRATE {
    /** 100 kHz baudrate */
    I2C_BAUDRATE_100KHZ = 0,
    /** 400 kHz baudrate */
    I2C_BAUDRATE_400KHZ = 1,
} i2c_Baudrate_t;


/**
 * ************************************************************************
 * @brief Enumerate the Master/Slave mode of the i2c communication
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 */
typedef enum I2C_MODE {
    /** Set as the master */
    MASTER_MODE = 0,
    /** Set as the slave */
    SLAVE_MODE = 1,
} i2c_Mode_t;


/**
 * ************************************************************************
 * @brief Enumerate the state machine of the i2c communication 
 *  (maybe? annotated by Wayne Lee)
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 * 
 * @todo Complete the documentation
 * 
 * ************************************************************************
 */
typedef enum I2C_ModeEnum{
    /** I2C bus is idle */
    IDLE_MODE,
    /** I2C bus does not acknowledge */
    NACK_MODE,
    /** TBC */
    TX_REG_ADDRESS_MODE,
    /** TBC */
    RX_REG_ADDRESS_MODE,
    /** TBC */
    TX_DATA_MODE,
    /** TBC */
    RX_DATA_MODE,
    /** TBC */
    SWITCH_TO_RX_MODE,
    /** TBC */
    SWITCH_TO_TX_MODE,
    /** I2C bus is timeout (TBC) */
    TIMEOUT_MODE,
} I2C_Mode;


/**
 * ************************************************************************
 * @brief Enumerate the attributes of the i2c communication
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 */
typedef enum I2C_SlaveByteCtrl{
    /** Length of bytes sent by master */
    MST_LEN_BYTE,
    /** Length of data sent by master */
    MST_DATA_BYTE,
    /** Length of checksum sent by master */
    MST_CHECK_BYTE,
    /** Length of bytes sent by slave */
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
    i2c_Mode_t i2cMode
);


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
 * @return the state of the i2c communication. (I2C_Mode)
 * 
 * @todo functionality of B3_I2C is not implemented yet.
 * 
 * ************************************************************************
 */
I2C_Mode I2C_Master_WriteReg(
    uint8_t dev_addr,   
    uint8_t reg_addr,   
    uint8_t *reg_data,  
    uint8_t count
);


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
 * @return the state of the i2c communication. (I2C_Mode)
 * 
 * @todo The timeout termination is not implemented.
 * 
 * ************************************************************************
 */
I2C_Mode I2C_Master_ReadReg_with_timeout(
    uint8_t dev_addr,
    uint8_t reg_addr,
    uint8_t count,
    uint32_t timeout
);


/**
 * ************************************************************************
 * @brief Slave returns telemetry after receving read command.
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
void I2C_Slave_ProcessAsohCmd(void);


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
 * @return the state of the i2c communication. (I2C_Mode)
 * 
 * ************************************************************************
 */
void CopyArray(
    uint8_t *source,
    uint8_t *dest,
    uint8_t count
);

/**
 * ************************************************************************
 * @brief Copy/Paste array contents with a delay time
 *  Please use CopyArray().
 * @author Wayne Lee
 * @date 2024-08-13
 * 
 * ************************************************************************
 * 
 * @param[in] source : pointer of the source array.
 * @param[in] dest : pointer of the destination array.
 * @param[in] count : size of the data to be received (bytes).
 * 
 * @return the state of the i2c communication. (I2C_Mode)
 * 
 * @deprecated The function seems to be deprecated and not be implemented.
 * 
 * ************************************************************************
 */
void CopyArray_with_delay(
    uint8_t *source,
    uint8_t *dest,
    uint8_t count
);

#endif 
