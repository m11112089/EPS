/**
 * ************************************************************************
 * 
 * @file msp430_i2c.c
 * @brief This file contains the implement of operating the msp430fr5994
 *  i2c bus.
 * @details For the use of functions, please see msp430_i2c.h.
 * @author bensh / Wayne Lee
 * @date 2024-08-13 (Created: 2023-07-21)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


// List of Includes
#include <stdlib.h> // TODO: remove the malloc and free functions
#include "source/global.h"
#include "liscoDriver/msp430_i2c.h"
#include "liscoDriver/msp430_uart.h"
//#include "liscoDriver/bq25798.h"


// List of Variables
I2C_Mode MasterMode = IDLE_MODE;
uint8_t TransmitRegAddr = {0};
uint8_t ReceiveBuf[MAX_BUFFER_SIZE] = {0};
uint8_t RXByteCtr = 0;
uint8_t ReceiveIndex = 0;
uint8_t TransmitBuf[MAX_BUFFER_SIZE] = {0};
uint8_t TXByteCtr = 0;
uint8_t TransmitIndex = 0;
uint8_t rx_val = 0;

// Old Global variables
#define SLAVE_ADDR 0x48
uint8_t ReceiveRegAddr = 0;

// typedef of EUSCI_BX instance (register bundle, for i2c peripheral)
typedef struct {
    volatile uint16_t* UCBxCTLW0;   // UCB0CTLW0, UCB1CTLW0, UCB2CTLW0
    volatile uint16_t* UCBxCTLW1;   // UCB0CTLW1, UCB1CTLW1, UCB2CTLW1
    volatile uint16_t* UCBxBRW;     // UCB0BRW, UCB1BRW, UCB2BRW
    volatile uint16_t* UCBxIE;      // UCB0IE, UCB1IE, UCB2IE
    volatile uint16_t* UCBxIFG;
    volatile uint16_t* UCBxI2CSA;
    volatile uint16_t* UCBxI2COA0;  // UCB0I2COA0, UCB1I2COA0, UCB2I2COA0
} i2c_hw_regs_t;

// EUSCI_Bx instance (register bundle, for i2c peripheral)
static const i2c_hw_regs_t I2C_HW_B0 = {
        .UCBxCTLW0 = &UCB0CTLW0,
        .UCBxCTLW1 = &UCB0CTLW1,
        .UCBxBRW   = &UCB0BRW,
        .UCBxIE    = &UCB0IE,
        .UCBxIFG   = &UCB0IFG,
        .UCBxI2CSA = &UCB0I2CSA,
        .UCBxI2COA0 = &UCB0I2COA0
};

static const i2c_hw_regs_t I2C_HW_B1 = {
        .UCBxCTLW0 = &UCB1CTLW0,
        .UCBxCTLW1 = &UCB1CTLW1,
        .UCBxBRW   = &UCB1BRW,
        .UCBxIE    = &UCB1IE,
        .UCBxIFG   = &UCB1IFG,
        .UCBxI2CSA = &UCB1I2CSA,
        .UCBxI2COA0 = &UCB1I2COA0
};

static const i2c_hw_regs_t I2C_HW_B2 = {
        .UCBxCTLW0 = &UCB2CTLW0,
        .UCBxCTLW1 = &UCB2CTLW1,
        .UCBxBRW   = &UCB2BRW,
        .UCBxIE    = &UCB2IE,
        .UCBxIFG   = &UCB2IFG,
        .UCBxI2CSA = &UCB2I2CSA,
        .UCBxI2COA0 = &UCB2I2COA0
};


// I2C hardware initialization function
static inline void i2c_hw_init(
    const i2c_hw_regs_t* hw,
    bool isMaster,
    uint16_t baudSetting
)
{
    // Enable software reset
    *hw->UCBxCTLW0 = UCSWRST;  // Hold in reset
    // Set I2C mode and synchronous mode
    *hw->UCBxCTLW0 |= UCMODE_3 | UCSYNC;
    
    if (isMaster) {
        // Set I2C master mode and the clock source to SMCLK
        *hw->UCBxCTLW0 |= UCMST | UCSSEL__SMCLK;
        // Set timeout
        *hw->UCBxCTLW1 |= UCCLTO_3;  // Optional: set timeout
    } else {
        *hw->UCBxCTLW0 &= ~UCMST; 
        // Set I2C slave mode
        *hw->UCBxI2COA0 = SLAVE_ADDR | UCOAEN;
    }

    // Baudrate setting (depend on the clock source, = SMCLK / desired frequency)
    *hw->UCBxBRW = baudSetting;
    
    // Disable software reset, resume operation
    // *hw->UCBxCTLW0 &= ~UCSWRST; // As a slave, it should be enabled after FreeRTOS scheduling is ready.

    // This block is no longer needed because the following setting is ignored 
    // when UCSWRST = 1. Use i2c_set_interrupt() to set interrupts after i2c_enable().
    // if (isMaster) {
    //     // Enable NACK interrupt and timeout interrupt
    //     *hw->UCBxIE |= UCNACKIE | UCCLTOIE;
    // } else {
    //     // Enable RX interrupt and start condition nterrupt
    //     *hw->UCBxIE |= UCRXIE | UCSTTIE;
    // }
}


inline void i2c_enable(
    i2c_BaseAddress_t i2cBaseAddress
)
{
    const i2c_hw_regs_t *hw = NULL;
    switch (i2cBaseAddress) {
        case B0_I2C: hw = &I2C_HW_B0; break;
        case B1_I2C: hw = &I2C_HW_B1; break;
        case B2_I2C: hw = &I2C_HW_B2; break;
        default: return;
    }
    // Disable software reset, resume operation
    *hw->UCBxCTLW0 &= ~(UCSWRST);
}

inline void i2c_disable(
    i2c_BaseAddress_t i2cBaseAddress
)
{
    const i2c_hw_regs_t *hw = NULL;
    switch (i2cBaseAddress) {
        case B0_I2C: hw = &I2C_HW_B0; break;
        case B1_I2C: hw = &I2C_HW_B1; break;
        case B2_I2C: hw = &I2C_HW_B2; break;
        default: return;
    }
    // Disable software reset, resume operation
    *hw->UCBxCTLW0 |= UCSWRST;
}

inline void i2c_set_interrupt(
    i2c_BaseAddress_t i2cBaseAddress,
    uint16_t mask
)
{
    const i2c_hw_regs_t *hw = NULL;
    switch (i2cBaseAddress) {
        case B0_I2C: hw = &I2C_HW_B0; break;
        case B1_I2C: hw = &I2C_HW_B1; break;
        case B2_I2C: hw = &I2C_HW_B2; break;
        default: return;
    }
    *hw->UCBxIE |= mask;
}


void i2c_init(
    i2c_BaseAddress_t i2cBaseAddress,
    i2c_Baudrate_t i2cBaudrate,
    i2c_Mode_t i2cMode
)
{   
    const i2c_hw_regs_t* hw = NULL;
    
    uint16_t baudSetting;
    switch (i2cBaudrate) {
        case I2C_BAUDRATE_100KHZ:
            baudSetting = 160; // (SMCLK = 16 MHz) / 100kHz
            break;
        case I2C_BAUDRATE_400KHZ:
            baudSetting = 40; // (SMCLK = 16 MHz) / 400kHz
            break;
        default:
            baudSetting = 160; // Default to 100kHz
            break;
    }

    switch(i2cBaseAddress){
        case B0_I2C:
            // I2C pin definition
            P1SEL0 &= ~(BIT6 | BIT7);
            P1SEL1 |=  (BIT6 | BIT7);
            // Assign hardware instance
            hw = &I2C_HW_B0;
            break;
        case B1_I2C:
            // I2C pin definition
            P5SEL0 |= (BIT0 | BIT1);
            P5SEL1 &= ~(BIT0 | BIT1);
            // Assign hardware instance
            hw = &I2C_HW_B1;
            break;
        case B2_I2C:
            // I2C pin definition
            P7SEL0 |= BIT0 | BIT1;   
            P7SEL1 &= ~(BIT0 | BIT1);
            // Assign hardware instance
            hw = &I2C_HW_B2;
            break;
        default:
            return;
    }

    // Hardware configuration
    if (hw != NULL) {
        i2c_hw_init(hw, i2cMode == MASTER_MODE, baudSetting);
    }
}


// I2C master start a transaction
static inline void i2c_master_start(
    const i2c_hw_regs_t* hw,
    uint8_t dev_addr,
    uint8_t baud_setting
) {
    *hw->UCBxI2CSA = dev_addr;
    *hw->UCBxIFG &= ~(UCTXIFG + UCRXIFG);
    *hw->UCBxIE  &= ~UCRXIE;
    *hw->UCBxIE  |= UCTXIE;
    *hw->UCBxCTLW0 |= UCTR + UCTXSTT;
    // Wait for stop condition to be sent
    // This is a blocking wait, which may not be ideal for all applications
    while (!(*hw->UCBxIFG & UCSTPIFG));

    // Reset I2C bus
    i2c_hw_init(hw, 1, baud_setting); // 1 = Master mode
    // Disable software reset, resume operation
    *hw->UCBxCTLW0 &= ~(UCSWRST);
}


// I2C master write register function
I2C_Mode I2C_Master_WriteReg(
    i2c_BaseAddress_t bus,
    uint8_t dev_addr,   // slave address
    uint8_t reg_addr,   // register address
    uint8_t *reg_data,  // data to write
    uint8_t count       // number of bytes to write
)
{
    // Initialize state machine
    MasterMode = TX_REG_ADDRESS_MODE;
    TransmitRegAddr = reg_addr;

    // Copy register data to TransmitBuffer
    CopyArray(reg_data, TransmitBuf, count);

    TXByteCtr = count;
    RXByteCtr = 0;
    ReceiveIndex = 0;
    TransmitIndex = 0;

    const i2c_hw_regs_t *hw = NULL;
    switch (bus) {
        case B0_I2C: hw = &I2C_HW_B0; break;
        case B1_I2C: hw = &I2C_HW_B1; break;
        case B2_I2C: hw = &I2C_HW_B2; break;
        default: return IDLE_MODE;
    }

    i2c_master_start(hw, dev_addr, 160);  // 16 MHz / 100kHz

    return MasterMode;
}


// Deprecated function, use I2C_Master_WriteReg instead
I2C_Mode I2C_Master_WriteBlock
(
        uint8_t dev_addr,   //slave_addr
        uint8_t command,   //reg_addr
        uint8_t *reg_addr,   //reg_addr
        uint8_t *reg_data,  //txdata
        uint8_t count       //len
)
{
    /* Initialize state machine */
    MasterMode = TX_REG_ADDRESS_MODE;
    TransmitRegAddr = command;
//
    // uint8_t DF_reg_data[count+3] ={0x03,reg_addr[0],reg_addr[1],reg_data};
    uint8_t *DF_reg_data = (uint8_t *)malloc((count + 3) * sizeof(uint8_t));
    if (DF_reg_data == NULL) {
    }
    // uint8_t DF_reg_data[4];
    // DF_reg_data[0] = (uint8_t)(count+2);
    // DF_reg_data[0] = 0x03;
    DF_reg_data[0] = count+2;//count+sizeof(addr)
    DF_reg_data[1] = reg_addr[0];
    DF_reg_data[2] = reg_addr[1];
    // DF_reg_data[3] = reg_data[0];
    // DF_reg_data[4] = reg_data[1];

    int i=0;
    for ( i = 0; i < count; i++) {
    DF_reg_data[i + 3] = reg_data[i];
    }
    //Copy register data to TransmitBuffer
    CopyArray(DF_reg_data, TransmitBuf, count+3);
    free(DF_reg_data);
    TXByteCtr = count+3;
    RXByteCtr = 0;
    ReceiveIndex = 0;
    TransmitIndex = 0;

    // Initialize slave address and interrupts
    /*UCB0I2CSA = dev_addr;
    UCB0IFG &= ~(UCTXIFG + UCRXIFG);       // Clear any pending interrupts
    UCB0IE &= ~UCRXIE;                       // Disable RX interrupt
    UCB0IE |= UCTXIE;                        // Enable TX interrupt

    UCB0CTLW0 |= UCTR + UCTXSTT;             // I2C TX, start condition
    __bis_SR_register(LPM0_bits + GIE);              // Enter LPM0 w/ interrupts*/

    // Initialize slave address and interrupts
    //UCB1I2CSA = dev_addr;
    //UCB1IFG &= ~(UCTXIFG + UCRXIFG);       // Clear any pending interrupts
    //UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
    //UCB1IE |= UCTXIE;                        // Enable TX interrupt
//
    //UCB1CTLW0 |= UCTR + UCTXSTT;             // I2C TX, start condition
    //__bis_SR_register(LPM0_bits + GIE);              // Enter LPM0 w/ interrupts

    // Initialize slave address and interrupts
    UCB2I2CSA = dev_addr;
    UCB2IFG &= ~(UCTXIFG + UCRXIFG);       // Clear any pending interrupts
    UCB2IE &= ~UCRXIE;                       // Disable RX interrupt
    UCB2IE |= UCTXIE;                        // Enable TX interrupt

    UCB2CTLW0 |= UCTR + UCTXSTT;             // I2C TX, start condition
    __bis_SR_register(LPM0_bits + GIE);              // Enter LPM0 w/ interrupts

    return MasterMode;
}


// I2C master write register function
I2C_Mode I2C_Master_ReadReg(
        i2c_BaseAddress_t bus,
        uint8_t dev_addr,
        uint8_t reg_addr,
        uint8_t count
)
{
    /* Initialize state machine */
    MasterMode = TX_REG_ADDRESS_MODE;
    TransmitRegAddr = reg_addr;
    RXByteCtr = count;
    TXByteCtr = 0;
    ReceiveIndex = 0;
    TransmitIndex = 0;

    const i2c_hw_regs_t *hw = NULL;
    switch (bus) {
        case B0_I2C: hw = &I2C_HW_B0; break;
        case B1_I2C: hw = &I2C_HW_B1; break;
        case B2_I2C: hw = &I2C_HW_B2; break;
        default: return IDLE_MODE;
    }

    i2c_master_start(hw, dev_addr, 160);  // 16 MHz / 100kHz

    return MasterMode;
}


void CopyArray
(
        uint8_t *source,
        uint8_t *dest,
        uint8_t count
)
{
    uint8_t copyIndex = 0;
    for (copyIndex = 0; copyIndex < count; copyIndex++)
    {
        dest[copyIndex] = source[copyIndex];
    }
}

// ISR handlers template for I2C communication
#pragma FUNC_ALWAYS_INLINE(i2c_common_isr_handler)
static inline void i2c_master_common_isr_handler(
    volatile uint16_t* IV,
    volatile uint16_t* CTLW0,
    volatile uint16_t* IE,
    volatile uint16_t* RXBUF,
    volatile uint16_t* TXBUF
)
{
    switch (__even_in_range(*IV, USCI_I2C_UCBIT9IFG)) {
    case USCI_NONE:
        break;
    case USCI_I2C_UCNACKIFG:
        *CTLW0 |= UCTXSTP;
        break;
    case USCI_I2C_UCRXIFG0:
        rx_val = *RXBUF;
        if (RXByteCtr) {
            ReceiveBuf[ReceiveIndex++] = rx_val;
            RXByteCtr--;
        }
        if (RXByteCtr == 1) {
            *CTLW0 |= UCTXSTP;
        } else if (RXByteCtr == 0) {
            *IE &= ~UCRXIE;
            MasterMode = IDLE_MODE;
            // __bic_SR_register_on_exit(CPUOFF);
        }
        break;
    case USCI_I2C_UCTXIFG0:
        switch (MasterMode) {
            case TX_REG_ADDRESS_MODE:
                *TXBUF = TransmitRegAddr;
                MasterMode = (RXByteCtr > 0) ? SWITCH_TO_RX_MODE : TX_DATA_MODE;
                break;
            case SWITCH_TO_RX_MODE:
                *IE |= UCRXIE;
                *IE &= ~UCTXIE;
                *CTLW0 &= ~UCTR;
                MasterMode = RX_DATA_MODE;
                *CTLW0 |= UCTXSTT;
                if (RXByteCtr == 1) {
                    while (*CTLW0 & UCTXSTT);
                    *CTLW0 |= UCTXSTP;
                    // __bic_SR_register_on_exit(CPUOFF);
                }
                break;
            case TX_DATA_MODE:
                if (TXByteCtr) {
                    *TXBUF = TransmitBuf[TransmitIndex++];
                    TXByteCtr--;
                } else {
                    *CTLW0 |= UCTXSTP;
                    *IE &= ~UCTXIE;
                    MasterMode = IDLE_MODE;
                    // __bic_SR_register_on_exit(CPUOFF);
                }
                break;
            default:
                __no_operation();
                break;
        }
        break;
    case USCI_I2C_UCCLTOIFG:
        *CTLW0 |= UCTXSTP;
        break;
    default:
        break;
    }
}

//******************************************************************************
// I2C Interrupt ***************************************************************
//******************************************************************************
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = USCI_B0_VECTOR
__interrupt void USCI_B0_ISR(void)
#elif defined(__GNUC__)
void __attribute__ ((interrupt(USCI_B0_VECTOR))) USCI_B0_ISR (void)
#else
#error Compiler not supported!
#endif
{
    i2c_master_common_isr_handler(
        &UCB0IV, &UCB0CTLW0, &UCB0IE,
        &UCB0RXBUF, &UCB0TXBUF
    );
}

/* Defined in taskParse.c as a I2C slave. 
 * Therefore, the following ISR is commended out.
 */
// #if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
// #pragma vector = USCI_B1_VECTOR
// __interrupt void USCI_B1_ISR(void)
// #elif defined(__GNUC__)
// void __attribute__ ((interrupt(USCI_B1_VECTOR))) USCI_B1_ISR(void)
// #else
// #error Compiler not supported!
// #endif
// {
//     i2c_master_common_isr_handler(
//         &UCB1IV, &UCB1CTLW0, &UCB1IE,
//         &UCB1RXBUF, &UCB1TXBUF
//     );
// }

// #if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
// #pragma vector = USCI_B2_VECTOR
// __interrupt void USCI_B2_ISR(void)
// #elif defined(__GNUC__)
// void __attribute__ ((interrupt(USCI_B2_VECTOR))) USCI_B2_ISR(void)
// #else
// #error Compiler not supported!
// #endif
// {
//     i2c_master_common_isr_handler(
//         &UCB2IV, &UCB2CTLW0, &UCB2IE,
//         &UCB2RXBUF, &UCB2TXBUF
//     );
// }
