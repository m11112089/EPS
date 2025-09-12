/**
 * ************************************************************************
 * 
 * @file msp430_i2c.h
 * @brief This file contains functions of controlling the i2c interface in
 *  msp430fr5994.
 * @author bensh / Wayne Lee
 * @date 2025-05-06 (Created: 2023-07-21)
 * @version 1.0
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef MSP430_I2C_H_
#define MSP430_I2C_H_


// List of Includes
#include "source/global.h"


/**
 * ************************************************************************
 * @brief Enumerate the available i2c ports
 * @author bensh
 * @date 2023-07-21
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
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 */
typedef enum I2C_ModeEnum{
    /** I2C bus is idle */
    IDLE_MODE,
    /** I2C bus does not acknowledge */
    NACK_MODE,
    /** Transmitting register address */
    TX_REG_ADDRESS_MODE,
    /** Receiving register address */
    RX_REG_ADDRESS_MODE,
    /** Transmitting Data */
    TX_DATA_MODE,
    /** Receiving Data */
    RX_DATA_MODE,
    /** Switch to RX mode */
    SWITCH_TO_RX_MODE,
    /** Switch to TX mode */
    SWITHC_TO_TX_MODE,
    /** I2C bus is timeout */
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
 * ************************************************************************
 */
void i2c_init(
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
 * @param[in] bus : target i2c bus (CN28_B0_I2C, CN32_B1_I2C, CN42_B2_I2C).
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
    i2c_BaseAddress_t bus,
    uint8_t dev_addr,   //slave_addr
    uint8_t reg_addr,   //reg_addr
    uint8_t *reg_data,  //txdata
    uint8_t count       //len
);


/**
 * *****************************************************************************
 * @brief TBD
 * @details TBD
 * @author Wayne Lee
 * @date 2025-05-06
 * 
 * *****************************************************************************
 * 
 * @param[in] TBD
 * 
 * @return TBD
 * 
 * @deprecated 
 * 
 * *****************************************************************************
 */
I2C_Mode I2C_Master_WriteBlock(
        uint8_t dev_addr,   //slave_addr
        uint8_t command,   //reg_addr
        uint8_t *reg_addr,   //reg_addr
        uint8_t *reg_data,  //txdata
        uint8_t count       //len
);


/**
 * *****************************************************************************
 * @brief Read a value from the target register of the slave device via i2c.
 * @details Start a i2c communication from the master to read values from the 
 *  target register of the slave device.
 * @author Wayne Lee
 * @date 2025-05-06
 * 
 * *****************************************************************************
 * 
 * @param[in] bus : target i2c bus (CN28_B0_I2C, CN32_B1_I2C, CN42_B2_I2C).
 * @param[in] dev_addr : target slave address.
 * @param[in] reg_addr : target register.
 * @param[in] count : size of the data to be transmitted (bytes).
 * 
 * @return the state of the i2c communication. (I2C_Mode)
 * 
 * @return 
 * 
 * @todo 
 * 
 * *****************************************************************************
 */
I2C_Mode I2C_Master_ReadReg
(
        i2c_BaseAddress_t bus,
        uint8_t dev_addr,
        uint8_t reg_addr,
        uint8_t count
);


/**
 * *****************************************************************************
 * @brief enable the target I2C interface.
 * @author Wayne Lee
 * @date 2025-09-08
 * 
 * *****************************************************************************
 * 
 * @param[in] i2cBaseAddress : three possible choices.
 * 
 * *****************************************************************************
 */
inline void i2c_enable(
    i2c_BaseAddress_t i2cBaseAddress
);


/**
 * *****************************************************************************
 * @brief disable the target I2C interface.
 * @author Wayne Lee
 * @date 2025-09-08
 * 
 * *****************************************************************************
 * 
 * @param[in] i2cBaseAddress : three possible choices.
 * 
 * *****************************************************************************
 */
inline void i2c_disable(
    i2c_BaseAddress_t i2cBaseAddress
);


/**
 * *****************************************************************************
 * @brief set the interrupt for the target I2C interface.
 * @author Wayne Lee
 * @date 2025-09-08
 * 
 * *****************************************************************************
 * 
 * @param[in] i2cBaseAddress : three possible choices.
 * @param[in] mask : interrupt mask to be set.
 * 
 * Mask value is the logical OR of any of the following:
 *        - \b EUSCI_B_I2C_NAK_INTERRUPT - Not-acknowledge interrupt
 *        - \b EUSCI_B_I2C_ARBITRATIONLOST_INTERRUPT - Arbitration lost
 *           interrupt
 *        - \b EUSCI_B_I2C_STOP_INTERRUPT - STOP condition interrupt
 *        - \b EUSCI_B_I2C_START_INTERRUPT - START condition interrupt
 *        - \b EUSCI_B_I2C_TRANSMIT_INTERRUPT0 - Transmit interrupt0
 *        - \b EUSCI_B_I2C_TRANSMIT_INTERRUPT1 - Transmit interrupt1
 *        - \b EUSCI_B_I2C_TRANSMIT_INTERRUPT2 - Transmit interrupt2
 *        - \b EUSCI_B_I2C_TRANSMIT_INTERRUPT3 - Transmit interrupt3
 *        - \b EUSCI_B_I2C_RECEIVE_INTERRUPT0 - Receive interrupt0
 *        - \b EUSCI_B_I2C_RECEIVE_INTERRUPT1 - Receive interrupt1
 *        - \b EUSCI_B_I2C_RECEIVE_INTERRUPT2 - Receive interrupt2
 *        - \b EUSCI_B_I2C_RECEIVE_INTERRUPT3 - Receive interrupt3
 *        - \b EUSCI_B_I2C_BIT9_POSITION_INTERRUPT - Bit position 9 interrupt
 *        - \b EUSCI_B_I2C_CLOCK_LOW_TIMEOUT_INTERRUPT - Clock low timeout
 *           interrupt enable
 *        - \b EUSCI_B_I2C_BYTE_COUNTER_INTERRUPT - Byte counter interrupt
 *           enable
 * 
 * *****************************************************************************
 */
inline void i2c_set_interrupt(
    i2c_BaseAddress_t i2cBaseAddress,
    uint16_t mask
);


void CopyArray
(
    uint8_t *source,
    uint8_t *dest,
    uint8_t count
);

#endif 
