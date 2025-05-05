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


void bmu_i2c_init(
    i2c_BaseAddress_t i2cBaseAddress,
    i2c_Baudrate_t i2cBaudrate,
    i2c_Mode_t i2cMode
)
{
    switch(i2cBaseAddress){
        case CN28_B0_I2C:
            // I2C pins
            P1SEL0 &= ~(BIT6 | BIT7);
            P1SEL1 |= (BIT6 | BIT7);

            // Enable SW reset
            UCB0CTLW0 = UCSWRST; 

            // Set I2C master/slave mode
            #if CN28_B0_I2C_MASTER_MODE == 1
                UCB0CTLW0 |= UCMODE_3 | UCMST | UCSSEL__SMCLK | UCSYNC; 
            #else
                UCB0CTLW0 |= UCMODE_3 | UCSYNC;
            #endif
            
            // Set baudrate
            #if CN28_B0_I2C_BAUDRATE == 0
                UCB0BRW = 160;
            #else 
                UCB0BRW = 40;
            #endif

            //UCB0I2CSA = BQ25798_ADDRESS;                   // Slave Address
            
            // Clear SW reset, resume operation
            UCB0CTLW0 &= ~UCSWRST;
            // Enable NACK interrupt
            UCB0IE |= UCNACKIE;
            break;
        case CN32_B1_I2C:
            // I2C pins
            P5SEL0 |= BIT0 | BIT1;
            P5SEL1 &= ~(BIT0 | BIT1);

            // Set I2C master/slave mode
            #if CN32_B1_I2C_MASTER_MODE == 1
                UCB1CTLW0 |= UCMODE_3 | UCMST | UCSSEL__SMCLK | UCSYNC; // I2C master mode, SMCLK
            #else
                UCB1CTLW0 |= UCMODE_3 | UCSYNC;
            #endif
            
            // Set baudrate
            #if CN32_B1_I2C_BAUDRATE == 0
                UCB1BRW = 160;
            #else 
                UCB1BRW = 40;
            #endif

            //UCB1I2CSA = ADC128_1_ADDR; // Slave Address

            // Clear SW reset, resume operation
            UCB1CTLW0 &= ~UCSWRST;                    
            // Enable NACK interrupt
            UCB1IE |= UCNACKIE;
            break;
        case CN42_B2_I2C:
            // I2C pins
            P7SEL0 |= BIT0 | BIT1;   //"bitwise inclusive OR" // "C|=2 == C = C|2" | is binary XOR
            P7SEL1 &= ~(BIT0 | BIT1);//"bitwise AND" // "C&=2 == C = C&2" & is binary AND

            // Set I2C master/slave mode
            #if CN42_B2_I2C_MASTER_MODE == 1
                UCB2CTLW0 |= UCMODE_3 | UCMST | UCSSEL__SMCLK | UCSYNC; // I2C master mode, SMCLK
            #else
                UCB2CTLW0 |= UCMODE_3 | UCSYNC;
            #endif
            
            // Set baudrate
            #if CN42_B2_I2C_BAUDRATE == 0
                UCB2BRW = 160;
            #else 
                UCB2BRW = 40;
            #endif

            // UCB2I2CSA = ADC128_1_ADDR; // Slave Address

            // Clear SW reset, resume operation
            UCB2CTLW0 &= ~UCSWRST;
            // Enable NACK interrupt
            UCB2IE |= UCNACKIE;
            break;
        default:
            break;
    }
}

//*****************************************************************************
// See lpdu_i2c.h for details of how to use this function.
//*****************************************************************************
I2C_Mode I2C_Master_WriteReg
(
    i2c_BaseAddress_t bus,
    uint8_t dev_addr,   //slave_addr
    uint8_t reg_addr,   //reg_addr
    uint8_t *reg_data,  //txdata
    uint8_t count       //len
)
{
    /* Initialize state machine */
    MasterMode = TX_REG_ADDRESS_MODE;
    TransmitRegAddr = reg_addr;

    //Copy register data to TransmitBuffer
    CopyArray(reg_data, TransmitBuf, count);

    TXByteCtr = count;
    RXByteCtr = 0;
    ReceiveIndex = 0;
    TransmitIndex = 0;

    switch (bus) {
    case (CN28_B0_I2C):
        // Initialize slave address and interrupts
        UCB0I2CSA = dev_addr;
        UCB0IFG &= ~(UCTXIFG + UCRXIFG);       // Clear any pending interrupts
        UCB0IE &= ~UCRXIE;                       // Disable RX interrupt
        UCB0IE |= UCTXIE;                        // Enable TX interrupt

        UCB0CTLW0 |= UCTR + UCTXSTT;             // I2C TX, start condition
        // __bis_SR_register(LPM0_bits + GIE);              // Enter LPM0 w/ interrupts
        break;
    case (CN32_B1_I2C):
        // Initialize slave address and interrupts
        UCB1I2CSA = dev_addr;
        UCB1IFG &= ~(UCTXIFG + UCRXIFG);       // Clear any pending interrupts
        UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
        UCB1IE |= UCTXIE;                        // Enable TX interrupt

        UCB1CTLW0 |= UCTR + UCTXSTT;             // I2C TX, start condition
        //__bis_SR_register(LPM0_bits + GIE);              // Enter LPM0 w/ interrupts
        break;
    case (CN42_B2_I2C):
        // Initialize slave address and interrupts
        UCB2I2CSA = dev_addr;
        UCB2IFG &= ~(UCTXIFG + UCRXIFG);       // Clear any pending interrupts
        UCB2IE &= ~UCRXIE;                       // Disable RX interrupt
        UCB2IE |= UCTXIE;                        // Enable TX interrupt

        UCB2CTLW0 |= UCTR + UCTXSTT;             // I2C TX, start condition
        // __bis_SR_register(LPM0_bits + GIE);              // Enter LPM0 w/ interrupts
        break;
    }
    __bis_SR_register(LPM0_bits + GIE);

    return MasterMode;
}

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

//*****************************************************************************
// See lpdu_i2c.h for details of how to use this function.
//*****************************************************************************
I2C_Mode I2C_Master_ReadReg
(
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


    switch (bus) {
    case (CN28_B0_I2C):
        // Initialize slave address and interrupts
        UCB0I2CSA = dev_addr;
        UCB0IFG &= ~(UCTXIFG + UCRXIFG);       // Clear any pending interrupts
        UCB0IE &= ~UCRXIE;                       // Disable RX interrupt
        UCB0IE |= UCTXIE;                        // Enable TX interrupt

        UCB0CTLW0 |= UCTR + UCTXSTT;             // I2C TX, start condition
        while (!(UCB0IFG & UCSTPIFG));
        break;
    case (CN32_B1_I2C):
        // Initialize slave address and interrupts
        UCB1I2CSA = dev_addr;
        UCB1IFG &= ~(UCTXIFG + UCRXIFG);       // Clear any pending interrupts
        UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
        UCB1IE |= UCTXIE;                        // Enable TX interrupt

        UCB1CTLW0 |= UCTR + UCTXSTT;             // I2C TX, start condition
        while (!(UCB1IFG & UCSTPIFG));
        break;
    case (CN42_B2_I2C):
        // Initialize slave address and interrupts
        UCB2I2CSA = dev_addr;
        UCB2IFG &= ~(UCTXIFG + UCRXIFG);       // Clear any pending interrupts
        UCB2IE &= ~UCRXIE;                       // Disable RX interrupt
        UCB2IE |= UCTXIE;                        // Enable TX interrupt

        UCB2CTLW0 |= UCTR + UCTXSTT;             // I2C TX, start condition
        while (!(UCB2IFG & UCSTPIFG));
        break;
    }



    // __bis_SR_register(LPM0_bits + GIE);              // Enter LPM0 w/ interrupts

    return MasterMode;
}

//*****************************************************************************
// See lpdu_i2c.h for details of how to use this function.
//*****************************************************************************
I2C_Mode I2C_Master_ReadReg_with_timeout
(
        uint8_t dev_addr,
        uint8_t reg_addr,
        uint8_t count,
        uint32_t timeout
)
{
    /* Initialize state machine */
    MasterMode = TX_REG_ADDRESS_MODE;
    TransmitRegAddr = reg_addr;
    RXByteCtr = count;
    TXByteCtr = 0;
    ReceiveIndex = 0;
    TransmitIndex = 0;

    // Initialize slave address and interrupts
    /*UCB0I2CSA = dev_addr;
    UCB0IFG &= ~(UCTXIFG + UCRXIFG);       // Clear any pending interrupts
    UCB0IE &= ~UCRXIE;                       // Disable RX interrupt
    UCB0IE |= UCTXIE;                        // Enable TX interrupt

    UCB0CTLW0 |= UCTR + UCTXSTT;             // I2C TX, start condition

    //while(!(UCB0IFG&UCTXIFG) && --timeout);
    //wait_ms(100);


    //if (timeout == 0) {
    //    return TIMEOUT_MODE;
    //}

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

//*****************************************************************************
// See lpdu_i2c.h for details of how to use this function.
//*****************************************************************************
void I2C_Interrupt_Enable(unsigned char interruptFlags)
{
  // Enable the interrupt masked bit
  //UCBxIE |= interruptFlags;
}

//*****************************************************************************
// See lpdu_i2c.h for details of how to use this function.
//*****************************************************************************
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
    switch(__even_in_range(UCB0IV, USCI_I2C_UCBIT9IFG))
    {
    case USCI_NONE:                         // Vector 0: No interrupts
        break;
    case USCI_I2C_UCALIFG:                  // Vector 2: ALIFG
        break;
    case USCI_I2C_UCNACKIFG:                // Vector 4: NACKIFG
        #if DISPLAY_DEBUG_INFO == 1
            // printk("NACK0\n");
        #endif
        // __bic_SR_register_on_exit(LPM0_bits);
        UCB0CTL1 |= UCTXSTP; // Send I2C stop condition
        break;
    case USCI_I2C_UCSTTIFG:                 // Vector 6: STTIFG
        break;
    case USCI_I2C_UCSTPIFG:                 // Vector 8: STPIFG
        break;
    case USCI_I2C_UCRXIFG3:                 // Vector 10: RXIFG3
        break;
    case USCI_I2C_UCTXIFG3:                 // Vector 12: TXIFG3
        break;
    case USCI_I2C_UCRXIFG2:                 // Vector 14: RXIFG2
        break;
    case USCI_I2C_UCTXIFG2:                 // Vector 16: TXIFG2
        break;
    case USCI_I2C_UCRXIFG1:                 // Vector 18: RXIFG1
        break;
    case USCI_I2C_UCTXIFG1:                 // Vector 20: TXIFG1
        break;
    case USCI_I2C_UCRXIFG0:                 // Vector 22: RXIFG0
        rx_val = UCB0RXBUF;
        if (RXByteCtr)
        {
            ReceiveBuf[ReceiveIndex++] = rx_val;
            RXByteCtr--;
        }
        if (RXByteCtr == 1)
        {
            UCB0CTLW0 |= UCTXSTP;
        }
        else if (RXByteCtr == 0)
        {
            UCB0IE &= ~UCRXIE;
            MasterMode = IDLE_MODE;
            __bic_SR_register_on_exit(CPUOFF);      // Exit LPM0
        }
        break;
    case USCI_I2C_UCTXIFG0:                 // Vector 24: TXIFG0
        switch (MasterMode)
        {
            case TX_REG_ADDRESS_MODE:
                UCB0TXBUF = TransmitRegAddr;
                if (RXByteCtr) {
                    MasterMode = SWITCH_TO_RX_MODE;   // Need to start receiving now
                } else {
                    MasterMode = TX_DATA_MODE;        // Continue to transmision with the data in Transmit Buffer
                }
                break;

            case SWITCH_TO_RX_MODE:
                UCB0IE |= UCRXIE;              // Enable RX interrupt
                UCB0IE &= ~UCTXIE;             // Disable TX interrupt
                UCB0CTLW0 &= ~UCTR;            // Switch to receiver
                MasterMode = RX_DATA_MODE;    // State state is to receive data
                UCB0CTLW0 |= UCTXSTT;          // Send repeated start
                if (RXByteCtr == 1)
                {
                    //Must send stop since this is the N-1 byte
                    while((UCB0CTLW0 & UCTXSTT));
                    UCB0CTLW0 |= UCTXSTP;      // Send stop condition
                }
                break;

            case TX_DATA_MODE:
                if (TXByteCtr)
                {
                    UCB0TXBUF = TransmitBuf[TransmitIndex++];
                    //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, UCB0TXBUF);
                    TXByteCtr--;
                }
                else
                {
                    //Done with transmission
                    UCB0CTLW0 |= UCTXSTP;     // Send stop condition
                    MasterMode = IDLE_MODE;
                    UCB0IE &= ~UCTXIE;                       // disable TX interrupt
                    __bic_SR_register_on_exit(CPUOFF);      // Exit LPM0
                }
                break;

            default:
                __no_operation();
                break;
        }
        break;
    default:
        break;
    }
}

//******************************************************************************
// I2C Interrupt ***************************************************************
//******************************************************************************
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = USCI_B1_VECTOR
__interrupt void USCI_B1_ISR(void)
#elif defined(__GNUC__)
void __attribute__ ((interrupt(USCI_B1_VECTOR))) USCI_B1_ISR (void)
#else
#error Compiler not supported!
#endif
{
    switch(__even_in_range(UCB1IV, USCI_I2C_UCBIT9IFG))
    {
    case USCI_NONE:                         // Vector 0: No interrupts
        break;
    case USCI_I2C_UCALIFG:                  // Vector 2: ALIFG
        break;
    case USCI_I2C_UCNACKIFG:                // Vector 4: NACKIFG
        #if DISPLAY_DEBUG_INFO == 1
            // printk("NACK1\n");
        #endif
        // __bic_SR_register_on_exit(LPM0_bits);
        UCB1CTL1 |= UCTXSTP; // Send I2C stop condition
        break;
    case USCI_I2C_UCSTTIFG:                 // Vector 6: STTIFG
        break;
    case USCI_I2C_UCSTPIFG:                 // Vector 8: STPIFG
        break;
    case USCI_I2C_UCRXIFG3:                 // Vector 10: RXIFG3
        break;
    case USCI_I2C_UCTXIFG3:                 // Vector 12: TXIFG3
        break;
    case USCI_I2C_UCRXIFG2:                 // Vector 14: RXIFG2
        break;
    case USCI_I2C_UCTXIFG2:                 // Vector 16: TXIFG2
        break;
    case USCI_I2C_UCRXIFG1:                 // Vector 18: RXIFG1
        break;
    case USCI_I2C_UCTXIFG1:                 // Vector 20: TXIFG1
        break;
    case USCI_I2C_UCRXIFG0:                 // Vector 22: RXIFG0
        rx_val = UCB1RXBUF;
        if (RXByteCtr)
        {
            ReceiveBuf[ReceiveIndex++] = rx_val;
            RXByteCtr--;
        }
        if (RXByteCtr == 1)
        {
            UCB1CTLW0 |= UCTXSTP;
        }
        else if (RXByteCtr == 0)
        {
            UCB1IE &= ~UCRXIE;
            MasterMode = IDLE_MODE;
            __bic_SR_register_on_exit(CPUOFF);      // Exit LPM0
        }
        break;
    case USCI_I2C_UCTXIFG0:                 // Vector 24: TXIFG0
        switch (MasterMode)
        {
            case TX_REG_ADDRESS_MODE:
                UCB1TXBUF = TransmitRegAddr;
                if (RXByteCtr) {
                    MasterMode = SWITCH_TO_RX_MODE;   // Need to start receiving now
                } else {
                    MasterMode = TX_DATA_MODE;        // Continue to transmision with the data in Transmit Buffer
                }
                break;

            case SWITCH_TO_RX_MODE:
                UCB1IE |= UCRXIE;              // Enable RX interrupt
                UCB1IE &= ~UCTXIE;             // Disable TX interrupt
                UCB1CTLW0 &= ~UCTR;            // Switch to receiver
                MasterMode = RX_DATA_MODE;    // State state is to receive data
                UCB1CTLW0 |= UCTXSTT;          // Send repeated start
                if (RXByteCtr == 1)
                {
                    //Must send stop since this is the N-1 byte
                    while((UCB1CTLW0 & UCTXSTT));
                    UCB1CTLW0 |= UCTXSTP;      // Send stop condition
                }
                break;

            case TX_DATA_MODE:
                if (TXByteCtr)
                {
                    UCB1TXBUF = TransmitBuf[TransmitIndex++];
                    //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, UCB0TXBUF);
                    TXByteCtr--;
                }
                else
                {
                    //Done with transmission
                    UCB1CTLW0 |= UCTXSTP;     // Send stop condition
                    MasterMode = IDLE_MODE;
                    UCB1IE &= ~UCTXIE;                       // disable TX interrupt
                    __bic_SR_register_on_exit(CPUOFF);      // Exit LPM0
                }
                break;

            default:
                __no_operation();
                break;
        }
        break;
    default:
        break;
    }
}

//******************************************************************************
// I2C Interrupt ***************************************************************
//******************************************************************************
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = USCI_B2_VECTOR
__interrupt void USCI_B2_ISR(void)
#elif defined(__GNUC__)
void __attribute__ ((interrupt(USCI_B2_VECTOR))) USCI_B2_ISR (void)
#else
#error Compiler not supported!
#endif
{
    switch(__even_in_range(UCB2IV, USCI_I2C_UCBIT9IFG))
    {
    case USCI_NONE:                         // Vector 0: No interrupts
        break;
    case USCI_I2C_UCALIFG:                  // Vector 2: ALIFG
        break;
    case USCI_I2C_UCNACKIFG:                // Vector 4: NACKIFG
        UCB2CTL1 |= UCTXSTP; // Send I2C stop condition
        // Reset I2C module by toggling SWRST (Software reset)
        #if DISPLAY_DEBUG_INFO == 1
            // printk("NACK2\n");
        #endif

        // Escape from the Low-Power Mode 0
        // __bic_SR_register_on_exit(LPM0_bits);

//        // Disable TX interrupt flag
//        UCB2IFG &= ~(UCTXIFG0);
//        UCB2IE &= ~(UCTXIE);
//        // Clear the buffer and counters
//        UCB2TXBUF = 0x00;
//        // reinitialize the i2c
//        // Software reset enabled
//        UCB1CTLW0 = UCSWRST;
//        // I2C mode, sync mode
//        UCB2CTLW0 |= UCMODE_3 | UCMST | UCSSEL__SMCLK | UCSYNC; // I2C master mode, SMCLK
//        // Clock speed
//        UCB2BRW = 160;                            // fSCL = SMCLK/160 = ~100kHz
//
//        // clear reset register
//        UCB1CTLW0 &= ~UCSWRST;
//        // Enable RX interrupt
//        UCB1IE |= UCNACKIE;

//        UCB2CTLW0 |= UCSWRST;                      // Enable software reset
//        UCB2CTLW0 &= ~UCSWRST;                     // Disable software reset
        break;
    case USCI_I2C_UCSTTIFG:                 // Vector 6: STTIFG
        break;
    case USCI_I2C_UCSTPIFG:                 // Vector 8: STPIFG
        break;
    case USCI_I2C_UCRXIFG3:                 // Vector 10: RXIFG3
        break;
    case USCI_I2C_UCTXIFG3:                 // Vector 12: TXIFG3
        break;
    case USCI_I2C_UCRXIFG2:                 // Vector 14: RXIFG2
        break;
    case USCI_I2C_UCTXIFG2:                 // Vector 16: TXIFG2
        break;
    case USCI_I2C_UCRXIFG1:                 // Vector 18: RXIFG1
        break;
    case USCI_I2C_UCTXIFG1:                 // Vector 20: TXIFG1
        break;
    case USCI_I2C_UCRXIFG0:                 // Vector 22: RXIFG0
        rx_val = UCB2RXBUF;
        if (RXByteCtr)
        {
            ReceiveBuf[ReceiveIndex++] = rx_val;
            RXByteCtr--;
        }
        if (RXByteCtr == 1)
        {
            UCB2CTLW0 |= UCTXSTP;
        }
        else if (RXByteCtr == 0)
        {
            UCB2IE &= ~UCRXIE;
            MasterMode = IDLE_MODE;
            __bic_SR_register_on_exit(CPUOFF);      // Exit LPM0
        }
        break;
    case USCI_I2C_UCTXIFG0:                 // Vector 24: TXIFG0
        switch (MasterMode)
        {
            case TX_REG_ADDRESS_MODE:
                UCB2TXBUF = TransmitRegAddr;
                if (RXByteCtr) {
                    MasterMode = SWITCH_TO_RX_MODE;   // Need to start receiving now
                } else {
                    MasterMode = TX_DATA_MODE;        // Continue to transmision with the data in Transmit Buffer
                }
                break;

            case SWITCH_TO_RX_MODE:
                UCB2IE |= UCRXIE;              // Enable RX interrupt
                UCB2IE &= ~UCTXIE;             // Disable TX interrupt
                UCB2CTLW0 &= ~UCTR;            // Switch to receiver
                MasterMode = RX_DATA_MODE;    // State state is to receive data
                UCB2CTLW0 |= UCTXSTT;          // Send repeated start
                if (RXByteCtr == 1)
                {
                    //Must send stop since this is the N-1 byte
                    while((UCB2CTLW0 & UCTXSTT));
                    UCB2CTLW0 |= UCTXSTP;      // Send stop condition
                }
                break;

            case TX_DATA_MODE:
                if (TXByteCtr)
                {
                    UCB2TXBUF = TransmitBuf[TransmitIndex++];
                    //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, UCB0TXBUF);
                    TXByteCtr--;
                }
                else
                {
                    //Done with transmission
                    UCB2CTLW0 |= UCTXSTP;     // Send stop condition
                    MasterMode = IDLE_MODE;
                    UCB2IE &= ~UCTXIE;                       // disable TX interrupt
                    __bic_SR_register_on_exit(CPUOFF);      // Exit LPM0
                }
                break;

            default:
                __no_operation();
                break;
        }
        break;
    case USCI_I2C_UCCLTOIFG:                // SCL low level timeout
//        UCB2IFG &= ~UCB2RXIFG;  // clear RX interrupt flag
//        UCB2IFG &= ~UCB2TXIFG;  // clear TX interrupt flag
//        printk("TO\n");
        // Stop I2C communication
        UCB2CTL1 |= UCTXSTP;  // Send stop control bits
        while (UCB2CTL1 & UCTXSTP);  // Wait

        // Reset I2C
        UCB2CTL1 |= UCSWRST;  // Entering reset mode
        UCB2CTL1 &= ~UCSWRST; // Exiting reset mode re-enables the I2C module
        //Done Transmitting MSG
        UCB2IE &= ~(UCTXIE);
        UCB2IE |= UCRXIE;                          // Enable RX interrupt
    default:
        break;
    }
}

