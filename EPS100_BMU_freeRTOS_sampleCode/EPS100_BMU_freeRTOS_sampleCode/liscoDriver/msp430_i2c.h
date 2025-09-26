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


// ISR selection (internal or external, default: external)
// To use internal ISR, comment out the following line.
#define I2C_EXTERNAL_ISR


// List of Includes
#include "source/global.h"


/**
 * ************************************************************************
 * @brief Enumerate the available i2c ports
 *  Devices include BPU 1~3 (SMBus) and BQ25798 1~3 (I2C).
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 */
typedef enum TWI_PORT {
    /** BPU 1 (SMbus) and a BQ25798 (I2C) */
    CN28_B0_I2C = 0,
    /** BPU 2 (SMbus) and a BQ25798 (I2C) */
    CN32_B1_I2C = 1,
    /** BPU 3 (SMbus) and a BQ25798 (I2C) */
    CN42_B2_I2C = 2,
} i2c_BaseAddress_t;


/**
 * *****************************************************************************
 * @brief Enumerate the hardware register bundle of the i2c module
 * @author Wayne Lee
 * @date 2025-09-26
 * 
 * *****************************************************************************
 */
typedef struct {
    volatile uint16_t* UCBxCTLW0;   // UCB0CTLW0, UCB1CTLW0, UCB2CTLW0
    volatile uint16_t* UCBxCTLW1;   // UCB0CTLW1, UCB1CTLW1, UCB2CTLW1
    volatile uint16_t* UCBxBRW;     // UCB0BRW, UCB1BRW, UCB2BRW
    volatile uint16_t* UCBxIE;      // UCB0IE, UCB1IE, UCB2IE
    volatile uint16_t* UCBxIFG;
    volatile uint16_t* UCBxI2CSA;
    volatile uint16_t* UCBxRXBUF;
    volatile uint16_t* UCBxTXBUF;
    volatile uint16_t* UCBxIV;
} i2c_hw_regs_t;


/**
 * ************************************************************************
 * @brief Enumerate the available i2c baudrate speeds
 * @author bensh
 * @date 2023-07-21
 * ************************************************************************
 * 
 * @note The setting of the baudrate on BMU is limited to 100 kHz due to the
 *  hardware limitation of SMBus (BQ25798).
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
 * *****************************************************************************
 * @brief get the hardware register bundle of the target i2c bus
 * @details This function returns the hardware register bundle of the specified
 *  I2C bus.
 * @author Wayne Lee
 * @date 2025-09-26
 * 
 * *****************************************************************************
 * 
 * @param[in] bus : target i2c bus (CN28_B0_I2C, CN32_B1_I2C, CN42_B2_I2C).
 * 
 * @return pointer to the hardware register bundle of the specified I2C bus.
 * 
 * *****************************************************************************
 */
const i2c_hw_regs_t* get_i2c_hw_instance(i2c_BaseAddress_t bus);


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
 * @param[in] hw : pointer to the hardware register bundle.
 * @param[in] i2cBaseAddress : three possible choices.
 * @param[in] i2cBaudrate : baudrate speed.
 * @param[in] i2cMode : Master/Slave Mode.
 * 
 * @return none
 * 
 * ************************************************************************
 */
void bmu_i2c_init(
    const i2c_hw_regs_t* hw,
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


void CopyArray
(
    uint8_t *source,
    uint8_t *dest,
    uint8_t count
);

#endif 
