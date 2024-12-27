/**
 * ************************************************************************
 * 
 * @file msp430_i2c.c
 * @brief This file contains the implement of operating the msp430fr5994
 *  i2c bus.
 * @details For the use of functions, please see msp430_i2c.h.
 * @author bensh / Wayne Lee
 * @date 2024-08-13
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


// List of Includes
#include "msp430_i2c.h"


// List of Variables
I2C_Mode MasterMode = IDLE_MODE;
uint8_t TransmitRegAddr = {0};

//#pragma PERSISTENT( ReceiveBuf )
uint8_t ReceiveBuf[MAX_BUFFER_SIZE] = {0};

uint8_t RXByteCtr = 0;
uint8_t ReceiveIndex = 0;

//#pragma PERSISTENT( TransmitBuf )
uint8_t TransmitBuf[MAX_BUFFER_SIZE] = {0};

uint8_t TXByteCtr = 0;
uint8_t TransmitIndex = 0;
uint8_t rx_val = 0;

// I2C Slave Address
#define SLAVE_ADDR 0x48

// The Register Address/Command to use//
uint8_t ReceiveRegAddr = 0;

//#pragma PERSISTENT( i2cCmdBuffer )
//cmdPacket_t i2cCmdBuffer = {0x00};

//uint8_t B1TransmitIndex = 0;


//#pragma PERSISTENT( i2cByte )
//uint8_t i2cByte = {0x00};
//#pragma PERSISTENT( obcI2cByteCtrl )
//uint8_t obcI2cByteCtrl = MST_LEN_BYTE;
//#pragma PERSISTENT( obcI2cLenCtrl )
//uint8_t obcI2cLenCtrl = 0;
//#pragma PERSISTENT( obcI2cPcktChecksum )
//uint8_t obcI2cPcktChecksum = 0x00;
//#pragma PERSISTENT( obcI2cDataIndex )
//uint8_t obcI2cDataIndex = 0;

//uint8_t TM_LENGTH = 0;
//uint8_t TM_DATA[MAX_BUFFER_SIZE] = {0};

void i2cInit(
    i2c_BaseAddress_t i2cBaseAddress,   // original:uint16_t
    i2c_Baudrate_t i2cBaudrate,         // original: uint8_t
    i2c_Mode_t i2cMode                  // original: uint8_t
)
{
    switch(i2cBaseAddress){
        case B0_I2C:
            //  # B0 I2C pins configuration #  //
            P1SEL0 &= ~(BIT6 | BIT7);
            P1SEL1 |= (BIT6 | BIT7);

            switch(i2cMode){
                case MASTER_MODE:
                    // Enable SW reset
                    UCB0CTLW0 = UCSWRST;
                    // I2C master mode, SMCLK                  
                    UCB0CTLW0 |= UCMODE_3 | UCMST | UCSSEL__SMCLK | UCSYNC; 
                    if (i2cBaudrate == I2C_BAUDRATE_100KHZ) {UCB0BRW = 160;}
                    if (i2cBaudrate == I2C_BAUDRATE_400KHZ) {UCB0BRW = 40;}
                    // Clear SW reset, resume operation
                    UCB0CTLW0 &= ~UCSWRST;                    
                    UCB0IE |= UCNACKIE;
                    //__enable_interrupt();
                    break;
                case SLAVE_MODE:
                    // Software reset enabled
                    UCB0CTLW0 = UCSWRST;
                    // I2C mode, sync mode           
                    UCB0CTLW0 |= UCMODE_3 | UCSYNC;
                    // Own Address and enable          
                    UCB0I2COA0 = SLAVE_ADDR | UCOAEN;
                    // clear reset register       
                    UCB0CTLW0 &= ~UCSWRST;                    
                    UCB0IE |= UCRXIE + UCSTPIE;
                    //__enable_interrupt();
                    break;
                default:
                    break;
            }
            break;

        case B1_I2C:
            //  # B1 I2C pins configuration #  //
            P5SEL0 |= BIT0 | BIT1;
            P5SEL1 &= ~(BIT0 | BIT1);

            switch(i2cMode){
                case MASTER_MODE:
                    // Enable SW reset
                    UCB1CTLW0 = UCSWRST;
                    // I2C master mode, SMCLK                     
                    UCB1CTLW0 |= UCMODE_3 | UCMST | UCSSEL__SMCLK | UCSYNC; 
                    if (i2cBaudrate == I2C_BAUDRATE_100KHZ) {UCB1BRW = 160;}
                    if (i2cBaudrate == I2C_BAUDRATE_400KHZ) {UCB1BRW = 40;}
                    // set SCL low level timeout (UCCLTO_0 = disable timeout detection)
                    // UCB1CTLW1 |= UCCLTO_3; // timeout = 1024 (UCCLTO_1), 32768 SCL(UCCLTO_2), 65536 (UCCLTO_3)
                    // Enable timeout interrupt
                    // UCB1IE |= UCCLTOIE;
                    // Clear SW reset, resume operation
                    UCB1CTLW0 &= ~UCSWRST;                    
                    UCB1IE |= UCNACKIE;
                    //__enable_interrupt();
                    break;
                case SLAVE_MODE:
                    // Software reset enabled
                    UCB1CTLW0 = UCSWRST; 
                    // I2C mode, sync mode                     
                    UCB1CTLW0 |= UCMODE_3 | UCSYNC;
                    // Set SCL low level timeout (UCCLTO_0 = disable timeout detection)
                    UCB1CTLW1 |= UCCLTO_0; // timeout = 1024 (UCCLTO_1), 32768 SCL(UCCLTO_2), 65536 (UCCLTO_3)
                    // Set as slave mode
                    UCB1CTLW0 &= ~UCMST; 
                    // Enable timeout interrupt
                    // UCB1IE |= UCCLTOIE;
                    // Own Address and enable           
                    UCB1I2COA0 = SLAVE_ADDR | UCOAEN;
                    // clear reset register        
                    UCB1CTLW0 &= ~UCSWRST;                    
                    UCB1IE |= UCRXIE + UCSTTIE; //+ UCSTPIE + UCCLTOIE; (!! Do not enable UCSTPIE in RX mode !!)
                    //__enable_interrupt();
                    break;
                default:
                    break;
            }
            break;

        case B2_I2C:
            //  # B2 I2C pins configuration #  //
            P7SEL0 |= BIT0 | BIT1;   //"bitwise inclusive OR" // "C|=2 == C = C|2" | is binary XOR
            P7SEL1 &= ~(BIT0 | BIT1);//"bitwise AND" // "C&=2 == C = C&2" & is binary AND

            switch(i2cMode){
                case MASTER_MODE:
                    // Enable SW reset
                    UCB2CTLW0 = UCSWRST;
                    // I2C master mode, SMCLK                      
                    UCB2CTLW0 |= UCMODE_3 | UCMST | UCSSEL__SMCLK | UCSYNC; 
                    if (i2cBaudrate == I2C_BAUDRATE_100KHZ) {UCB2BRW = 160;}
                    if (i2cBaudrate == I2C_BAUDRATE_400KHZ) {UCB2BRW = 40;}
                    // Clear SW reset, resume operation
                    UCB2CTLW0 &= ~UCSWRST;                    
                    UCB2IE |= UCNACKIE;
                    //__enable_interrupt();
                    break;
                case SLAVE_MODE:
                    // Software reset enabled
                    UCB2CTLW0 = UCSWRST;
                    // I2C mode, sync mode                
                    UCB2CTLW0 |= UCMODE_3 | UCSYNC;
                    // Own Address and enable           
                    UCB2I2COA0 = SLAVE_ADDR | UCOAEN;
                    // clear reset register       
                    UCB2CTLW0 &= ~UCSWRST;                    
                    UCB2IE |= UCRXIE + UCSTPIE;
                    //__enable_interrupt();
                    break;
                default:
                    break;
            }
            break;

        default:
            break;
    }
    __enable_interrupt();
}


I2C_Mode I2C_Master_WriteReg(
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


void CopyArray(
    uint8_t *source,
    uint8_t *dest,
    uint8_t count
)
{
    uint8_t copyIndex = 0;
    for (copyIndex = 0; copyIndex < count; copyIndex++)
    {
        dest[copyIndex] = source[copyIndex];
        //vTaskDelay(5);
    }
}


// I2C Interrupt ***************************************************************
/*#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = EUSCI_B1_VECTOR
__interrupt void USCI_B1_ISR(void)
#elif defined(__GNUC__)
void __attribute__ ((interrupt(EUSCI_B1_VECTOR))) USCI_B1_ISR (void)
#else
#error Compiler not supported!
#endif
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    switch(__even_in_range(UCB1IV, USCI_I2C_UCBIT9IFG))
    {
        case USCI_NONE:          break;     // Vector 0: No interrupts
        case USCI_I2C_UCALIFG:   break;     // Vector 2: ALIFG
        case USCI_I2C_UCNACKIFG: break;     // Vector 4: NACKIFG
        case USCI_I2C_UCSTTIFG:  break;     // Vector 6: STTIFG :: Clear start condition int flag
        case USCI_I2C_UCSTPIFG:             // Vector 8: STPIFG :: Clear stop condition int flag
            UCB1IFG &= ~(UCTXIFG0);
            break;
        case USCI_I2C_UCRXIFG3:  break;     // Vector 10: RXIFG3
        case USCI_I2C_UCTXIFG3:  break;     // Vector 12: TXIFG3
        case USCI_I2C_UCRXIFG2:  break;     // Vector 14: RXIFG2
        case USCI_I2C_UCTXIFG2:  break;     // Vector 16: TXIFG2
        case USCI_I2C_UCRXIFG1:  break;     // Vector 18: RXIFG1
        case USCI_I2C_UCTXIFG1:  break;     // Vector 20: TXIFG1
        case USCI_I2C_UCRXIFG0:             // Vector 22: RXIFG0 :: Receiver0 int flag
            i2cByte = UCB1RXBUF;
            switch (obcI2cByteCtrl)
            {
                case (MST_LEN_BYTE):
                    if (i2cByte == 0x00) {
                        break;
                    }
                    //printk("len\n");
                    i2cCmdBuffer.packetLen = i2cByte;
                    obcI2cLenCtrl = i2cByte;
                    obcI2cByteCtrl = MST_DATA_BYTE;
                    obcI2cPcktChecksum = checksumOperation(obcI2cPcktChecksum, i2cByte, XOR_MODE);
                    break;
                case (MST_DATA_BYTE):
                    //printk("data\n");
                    i2cCmdBuffer.data[obcI2cDataIndex++] = i2cByte;
                    obcI2cPcktChecksum = checksumOperation(obcI2cPcktChecksum, i2cByte, XOR_MODE);
                    obcI2cLenCtrl--;
                    if (obcI2cLenCtrl == 0) {
                        obcI2cByteCtrl = MST_CHECK_BYTE;
                    }
                    break;
                case (MST_CHECK_BYTE):
                    //printk("check\n");
                    i2cCmdBuffer.checksum = i2cByte;
                    obcI2cPcktChecksum = checksumOperation(obcI2cPcktChecksum, i2cByte, XOR_MODE);
                    if (obcI2cPcktChecksum == i2cCmdBuffer.checksum) {
                        switch (i2cCmdBuffer.data[0]) {
                            case (GET_ANALOG_ADC):
                                TM_LENGTH = sizeof(analogHkData_t);
                                analogHkDataPckt.pcktLen = ANALOG_HK_PCKT_LEN;
                                analogHkDataPckt.cmdCode = GET_ANALOG_ADC;
                                //CopyArray((uint8_t*)&analogHkDataPckt, TM_DATA, sizeof(analogHkData_t));
                                //byte = 0xE0;
                                //xQueueSendFromISR( i2cQueue, &byte, &xHigherPriorityTaskWoken );
                                break;
                            case (GET_DIGITAL_HK):
                                TM_LENGTH = sizeof(digitalHkData_t);
                                //CopyArray((uint8_t*)&digitalHkDataPckt, TM_DATA, sizeof(digitalHkData_t));
                                break;
                            case (GET_EPS_CONFIG):
                                TM_LENGTH = sizeof(configData_t);
                                //CopyArray((uint8_t*)&pduConfig, TM_DATA, sizeof(configData_t));
                                break;
                            case (GET_EPS_VERSION):
                                TM_LENGTH = 5;
                                //byte = 0xE3;
                                //xQueueSendFromISR( i2cQueue, &byte, &xHigherPriorityTaskWoken );
                                break;
                            default:
                                break;
                        }
                        obcI2cByteCtrl = SLV_TM_DATA;
                        TXByteCtr = TM_LENGTH;
                        //Fill out the TransmitBuffer
                        UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
                        UCB1IE |= UCTXIE;

                        switch (i2cCmdBuffer.data[0]) {
                            case (GET_ANALOG_ADC):
                                //byte = 0xE0;
                                //xQueueSendFromISR( i2cQueue, &byte, &xHigherPriorityTaskWoken );
                                CopyArray((uint8_t*)&analogHkDataPckt, TransmitBuffer, sizeof(analogHkData_t));
                                break;
                            default:
                                break;
                        }

                        //CopyArray(TM_DATA, TransmitBuffer, TM_LENGTH);
                        //UCB2IE &= ~UCRXIE;                       // Disable RX interrupt
                        //UCB2IE |= UCTXIE;                        // Enable TX interrupt
                    }
                    break;
                default:
                    obcI2cByteCtrl = MST_LEN_BYTE; //
                    obcI2cDataIndex = 0;
                    obcI2cLenCtrl = 0; //
                    i2cCmdBuffer.checksum = 0x00; //
                    obcI2cPcktChecksum = 0x00; //
                    break;
            }
            break;
        case USCI_I2C_UCTXIFG0:             // Vector 24: TXIFG0 :: Transmitter0 int flag
            switch (obcI2cByteCtrl)
            {
                case (SLV_TM_DATA):
                    UCB1TXBUF = TransmitBuffer[B1TransmitIndex++];
                    TXByteCtr--;
                    if (TXByteCtr == 0) {
                        //Done Transmitting MSG
                        obcI2cByteCtrl = MST_LEN_BYTE;
                        obcI2cDataIndex = 0;
                        obcI2cLenCtrl = 0;
                        i2cCmdBuffer.checksum = 0x00; //
                        obcI2cPcktChecksum = 0x00;
                        UCB1IE &= ~(UCTXIE);
                        UCB1IE |= UCRXIE;                          // Enable RX interrupt
                        B1TransmitIndex = 0;
                    }
                    break;
                default:
                    __no_operation();
                     break;
            }
            break;                      // Interrupt Vector: I2C Mode: UCTXIFG
        case USCI_I2C_UCBCNTIFG: break;     // Vector 26: BCNTIFG
        case USCI_I2C_UCCLTOIFG: break;     // Vector 28: clock low timeout
        case USCI_I2C_UCBIT9IFG: break;     // Vector 30: 9th bit
        default: break;
    }
    portYIELD_FROM_ISR( xHigherPriorityTaskWoken );
}*/


// Interrupt Service Routine (I2C)
/**
 * ************************************************************************ 
 * @brief Interrupt Service Routine for handling I2C communication via 
 *  USCI_B0.
 * @details
 *  This ISR handles various I2C events in master mode for the USCI_B0 module
 *  on the MSP430FR5994 microcontroller. \n
 *  It processes interrupts such as data reception, data transmission, and 
 *  stop condition detection. \n
 *  The ISR is integrated with FreeRTOS, using a queue to send received data 
 *  and managing task priority.
 * 
 * - The interrupt vector is specified using compiler-specific directives to ensure compatibility with different compilers.
 * - The interrupt events are identified by reading the UCB1IV register, and appropriate actions are taken for each event.
 * - When a byte is received (RXIFG0), it is read from the UCB1RXBUF register, sent over UART, and queued to the FreeRTOS queue.
 * - When in data transmission mode (TXIFG0), the ISR handles the transmission of the next byte in the buffer.
 * - After completing the transmission, the ISR switches modes and disables the transmit interrupt while enabling the receive interrupt.
 * - The ISR ends by checking if a context switch is needed using the FreeRTOS portYIELD_FROM_ISR() function.
 * 
 * - USCI_NONE (0): No interrupts
 * - USCI_I2C_UCALIFG (2): Arbitration lost
 * - USCI_I2C_UCNACKIFG (4): NACK received
 * - USCI_I2C_UCSTTIFG (6): Start condition detected
 * - USCI_I2C_UCSTPIFG (8): Stop condition detected
 * - USCI_I2C_UCRXIFG3 (10): Byte received (I2C slave mode 3)
 * - USCI_I2C_UCTXIFG3 (12): Byte transmitted (I2C slave mode 3)
 * - USCI_I2C_UCRXIFG2 (14): Byte received (I2C slave mode 2)
 * - USCI_I2C_UCTXIFG2 (16): Byte transmitted (I2C slave mode 2)
 * - USCI_I2C_UCRXIFG1 (18): Byte received (I2C slave mode 1)
 * - USCI_I2C_UCTXIFG1 (20): Byte transmitted (I2C slave mode 1)
 * - USCI_I2C_UCRXIFG0 (22): Byte received (I2C slave mode 0)
 * - USCI_I2C_UCTXIFG0 (24): Byte transmitted (I2C slave mode 0)
 * - USCI_I2C_UCBCNTIFG (26): Byte count limit reached
 * - USCI_I2C_UCCLTOIFG (28): Clock low timeout 
 * - USCI_I2C_UCBIT9IFG (30): Bit 9 received/transmitted (10-bit mode)
 * 
 * 
 * @author bensh
 * @date 2023-07-21
 * 
 * ************************************************************************
 *
 *  @param[in] none
 * 
 * @return none
 * 
 * @note The ISR is designed to handle the specific requirements of I2C 
 *  communication in slave mode and assumes integration with FreeRTOS for 
 *  task management.
 * 
 * @warning Ensure that the relevant interrupts are enabled/disabled 
 *  appropriately to avoid unexpected behavior.
 * 
 * ************************************************************************
 */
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
    // case USCI_I2C_UCCLTOIFG:                // SCL low level timeout
    //     // Stop I2C communication
    //     UCB0CTL1 |= UCTXSTP;  // Send stop control bits
    //     while (UCB0CTL1 & UCTXSTP);  // Wait

    //     // Reset I2C
    //     UCB0CTL1 |= UCSWRST;  // Entering reset mode
    //     UCB0CTL1 &= ~UCSWRST; // Exiting reset mode re-enables the I2C module
    //     break;
    default:
        break;
    }
}
