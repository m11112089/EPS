 /*
 * pcu_i2c.c
 *
 *  Created on: Jul 21, 2023
 *      Author: bensh
 */

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <global.h>
#include <interfaceI2c.h>
#include <interfaceUart.h>

//*****************************************************************************
// List of Variables
//*****************************************************************************
I2C_Mode MasterMode = IDLE_MODE;
uint8_t TransmitRegAddr = {0};

#pragma PERSISTENT( ReceiveBuf )
uint8_t ReceiveBuf[MAX_BUFFER_SIZE] = {0};

uint8_t RXByteCtr = 0;
uint8_t ReceiveIndex = 0;

#pragma PERSISTENT( TransmitBuf )
uint8_t TransmitBuf[MAX_BUFFER_SIZE] = {0};

uint8_t TXByteCtr = 0;
uint8_t TransmitIndex = 0;
uint8_t rx_val = 0;
#define SLAVE_ADDR 0x48

//*****************************************************************************
// See lpdu_i2c.h for details of how to use this function.
//*****************************************************************************
void i2cInit
(
    uint16_t i2cBaseAddress,
    uint8_t i2cBaudrate,
    uint8_t i2cMode
)
{
    switch(i2cBaseAddress)
    {
        case ADC_B0_I2C:
            // I2C pins
            P1SEL0 &= ~(BIT6 | BIT7);
            P1SEL1 |= (BIT6 | BIT7);

            UCB0CTLW0 = UCSWRST;                      // Enable SW reset

            if (i2cMode == MASTER_MODE)
            {
                UCB0CTLW0 |= UCMODE_3 | UCMST | UCSSEL__SMCLK | UCSYNC; // I2C master mode, SMCLK
            }
            else if (i2cMode == SLAVE_MODE)
            {
                UCB0CTLW0 |= UCMODE_3 | UCSSEL__SMCLK | UCSYNC;
                UCB0I2COA0 = SLAVE_ADDR | UCOAEN;        // Own Address and enable
            }

            if (i2cBaudrate == I2C_BAUDRATE_100KHZ)
            {
                UCB0BRW = 160;                            // fSCL = SMCLK/160 = ~100kHz
            }
            else if (i2cBaudrate == I2C_BAUDRATE_400KHZ)
            {
                UCB0BRW = 40;
            }

            //UCB0I2CSA = #;                   // Slave Address
            UCB0CTLW0 &= ~UCSWRST;                    // Clear SW reset, resume operation
            UCB0IE |= UCNACKIE;
            __enable_interrupt();
            break;
        /*case CN40_B1_I2C:
            // I2C pins
            P5SEL0 |= BIT0 | BIT1;
            P5SEL1 &= ~(BIT0 | BIT1);

            UCB1CTLW0 = UCSWRST;                      // Enable SW reset

            if (i2cMode == MASTER_MODE)
            {
                UCB1CTLW0 |= UCMODE_3 | UCMST | UCSSEL__SMCLK | UCSYNC; // I2C master mode, SMCLK
            }
            else if (i2cMode == SLAVE_MODE)
            {
                UCB1CTLW0 |= UCMODE_3 | UCSSEL__SMCLK | UCSYNC; // I2C master mode, SMCLK
                UCB1I2COA0 = SLAVE_ADDR | UCOAEN;        // Own Address and enable
            }

            if (i2cBaudrate == I2C_BAUDRATE_100KHZ)
            {
                UCB1BRW = 160;                            // fSCL = SMCLK/160 = ~100kHz
            }
            else if (i2cBaudrate == I2C_BAUDRATE_400KHZ)
            {
                UCB1BRW = 40;                            // fSCL = SMCLK/160 = ~100kHz
            }

            //UCB1I2CSA = #;                   // Slave Address
            UCB1CTLW0 &= ~UCSWRST;                    // Clear SW reset, resume operation
            UCB1IE |= UCNACKIE;
            break;
        case CN57_B2_I2C:
            // I2C pins
            P7SEL0 |= BIT0 | BIT1;   //"bitwise inclusive OR" // "C|=2 == C = C|2" | is binary XOR
            P7SEL1 &= ~(BIT0 | BIT1);//"bitwise AND" // "C&=2 == C = C&2" & is binary AND

            UCB2CTLW0 = UCSWRST;                      // Enable SW reset

            if (i2cMode == MASTER_MODE)
            {
                UCB2CTLW0 |= UCMODE_3 | UCMST | UCSSEL__SMCLK | UCSYNC; // I2C master mode, SMCLK
            }
            else if (i2cMode == SLAVE_MODE)
            {
                UCB2CTLW0 |= UCMODE_3 | UCSSEL__SMCLK | UCSYNC; // I2C master mode, SMCLK
                UCB2I2COA0 = SLAVE_ADDR | UCOAEN;        // Own Address and enable
            }

            if (i2cBaudrate == I2C_BAUDRATE_100KHZ)
            {
                UCB2BRW = 160;                            // fSCL = SMCLK/160 = ~100kHz
            }
            else if (i2cBaudrate == I2C_BAUDRATE_400KHZ)
            {
                UCB2BRW = 40;                            // fSCL = SMCLK/160 = ~100kHz
            }

            // UCB2I2CSA = #;                   // Slave Address
            UCB2CTLW0 &= ~UCSWRST;                    // Clear SW reset, resume operation
            UCB2IE |= UCNACKIE;
            break;*/
        default:
            break;
    }
}

//*****************************************************************************
// See lpdu_i2c.h for details of how to use this function.
//*****************************************************************************
I2C_Mode I2C_Master_WriteReg
(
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

    /* Initialize slave address and interrupts */
    UCB0I2CSA = dev_addr;
    UCB0IFG &= ~(UCTXIFG + UCRXIFG);       // Clear any pending interrupts
    UCB0IE &= ~UCRXIE;                       // Disable RX interrupt
    UCB0IE |= UCTXIE;                        // Enable TX interrupt

    UCB0CTLW0 |= UCTR + UCTXSTT;             // I2C TX, start condition
    __bis_SR_register(LPM0_bits + GIE);              // Enter LPM0 w/ interrupts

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

    /* Initialize slave address and interrupts */
    UCB0I2CSA = dev_addr;
    UCB0IFG &= ~(UCTXIFG + UCRXIFG);       // Clear any pending interrupts
    UCB0IE &= ~UCRXIE;                       // Disable RX interrupt
    UCB0IE |= UCTXIE;                        // Enable TX interrupt

    UCB0CTLW0 |= UCTR + UCTXSTT;             // I2C TX, start condition

    //while(!(UCB0IFG&UCTXIFG) && --timeout);
    //wait_ms(100);


    /*if (timeout == 0) {
        return TIMEOUT_MODE;
    }*/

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
        UCB0CTL1 |= UCTXSTP; // Send I2C stop condition
        UCB0IFG = 0;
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
