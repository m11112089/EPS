//******************************************************************************
//   MSP430FR599x Demo - eUSCI_B2, I2C Master multiple byte TX/RX
//
//   Description: I2C master communicates to I2C slave sending and receiving
//   3 different messages of different length. I2C master will enter LPM0 mode
//   while waiting for the messages to be sent/receiving using I2C interrupt.
//   ACLK = NA, MCLK = SMCLK = DCO 16MHz.
//
//                                     /|\ /|\
//                   MSP430FR5994      4.7k |
//                 -----------------    |  4.7k
//            /|\ |             P7.1|---+---|-- I2C Clock (UCB2SCL)
//             |  |                 |       |
//             ---|RST          P7.0|-------+-- I2C Data (UCB2SDA)
//                |                 |
//                |                 |
//                |                 |
//                |                 |
//                |                 |
//                |                 |
//
//   Nima Eskandari and Ryan Meredith
//   Texas Instruments Inc.
//   January 2018
//   Built with CCS V7.3
//******************************************************************************

#include <msp430.h> 
#include <stdint.h>
#include <stdbool.h>
#include <interfaceUart.h>
#include <driverlib.h>

//******************************************************************************
// Pin Config ******************************************************************
//******************************************************************************

#define LED_OUT     P1OUT
#define LED_DIR     P1DIR
#define LED0_PIN    BIT0
#define LED1_PIN    BIT1

//******************************************************************************
// Example Commands ************************************************************
//******************************************************************************

uint8_t byte;
uint8_t index;
uint8_t MasterType0[2] = {0xFF, 0xFF};
uint8_t MasterType1[3] = {0x00, 0x00, 0x05};//0xC1
uint8_t MasterType2[1] = {0x05};
uint8_t MasterType3[5] = {0x00, 0xFF, 0xFF, 0xFF, 0xFF}; //0xD1

uint8_t MasterType4[16] = {0x05, 0x03, 0x03, 0x01, 0x01, 0x00, 0x00 , 0x00, 0xFF, 0xFF, 0x0F, 0x0F, 0x08 , 0x08, 0x01, 0x00}; //0xD2
uint8_t SlaveTypeE0 [0x9D] = {0x00};
uint8_t SlaveTypeE1 [0x4C] = {0x00};
uint8_t SlaveTypeE2 [0x24] = {0x00};
uint8_t SlaveTypeE3 [0x05] = {0x00};

#define SLAVE_ADDR  0x48
//#define CMD_E0

#ifdef CMD_C4
#define TYPE_0_LENGTH   0x02 //1
#define CMD_TYPE_0_MASTER      0xC4 //0
uint8_t MasterType0 [TYPE_0_LENGTH] = {0xFF, 0xFF};
#endif



#ifdef CMD_A1
#define TYPE_0_LENGTH   0x00 //1
#define CMD_TYPE_0_MASTER      0xA1 //0
uint8_t MasterType0 [TYPE_0_LENGTH] = {0x00};
#endif

//Write 
#ifdef CMD_B0
#define TYPE_0_LENGTH   0x00 //1
#define CMD_TYPE_0_MASTER      0xB0 //0
uint8_t MasterType0 [TYPE_0_LENGTH] = {0x00};
#endif

//Write 
#ifdef CMD_B1
#define TYPE_0_LENGTH   0x00 //1
#define CMD_TYPE_0_MASTER      0xB1 //0
uint8_t MasterType1 [TYPE_0_LENGTH] = {0x00};
#endif


#ifdef CMD_C1
#define TYPE_0_LENGTH   0x03 //1
#define CMD_TYPE_0_MASTER      0xC1 //0
uint8_t MasterType1 [TYPE_0_LENGTH] = {0x00 0x80 0x00};
#endif

#ifdef CMD_C3
#define TYPE_0_LENGTH   0x03 //1
#define CMD_TYPE_0_MASTER      0xC3 //0
uint8_t MasterType1 [TYPE_0_LENGTH] = {0x00 0x80 0x00};
#endif

#ifdef CMD_C5
#define TYPE_0_LENGTH   0x03 //1
#define CMD_TYPE_0_MASTER      0xC5 //0
uint8_t MasterType1 [TYPE_0_LENGTH] = {0x00 0x80 0x00};
#endif

#ifdef CMD_D0
#define TYPE_0_LENGTH   0x01 //1
#define CMD_TYPE_0_MASTER      0xD0 //0
uint8_t MasterType2 [TYPE_0_LENGTH] = {0x10};
#endif

    
#ifdef CMD_D1
#define TYPE_0_LENGTH   0x05 //1
#define CMD_TYPE_0_MASTER      0xD1 //0
uint8_t MasterType3 [TYPE_0_LENGTH] = {0x00, 0xFF, 0xFF, 0xFF, 0xFF};
#endif


#ifdef CMD_D2
#define TYPE_0_LENGTH   0x10 //1
#define CMD_TYPE_0_MASTER      0xD2 //0
uint8_t MasterType4 [TYPE_0_LENGTH] = {0x05, 0x03, 0x03, 0x01, 0x01, 0x00, 0x00 , 0x00, 0xFF, 0xFF, 0x0F, 0x0F, 0x08 , 0x08, 0x01, 0x00};
#endif


#ifdef CMD_D3
#define TYPE_0_LENGTH   0x03 //1
#define CMD_TYPE_0_MASTER      0xD3 //0
uint8_t MasterType1 [TYPE_0_LENGTH] = {0x00 0x80 0x00};
#endif








#ifdef CMD_E0
#define TYPE_0_LENGTH   0x9D //1
#define CMD_TYPE_0_SLAVE      0xE0 //0
uint8_t SlaveType0 [TYPE_0_LENGTH] = {0x00};
#endif

#ifdef CMD_E1
#define TYPE_0_LENGTH   0x4C //1
#define CMD_TYPE_0_SLAVE      0xE1 //0
uint8_t SlaveType0 [TYPE_0_LENGTH] = {0x00};
#endif

#ifdef CMD_E2
#define TYPE_0_LENGTH   0x24 //1
#define CMD_TYPE_0_SLAVE      0xE2 //0
uint8_t SlaveType0 [TYPE_0_LENGTH] = {0x00};
#endif

#ifdef CMD_E3
#define TYPE_0_LENGTH   0x05 //1
#define CMD_TYPE_0_SLAVE      0xE3 //0
uint8_t SlaveType0 [TYPE_0_LENGTH] = {0x00};
#endif

//#define CMD_TYPE_0_MASTER      3
//uint8_t MasterType0 [TYPE_0_LENGTH] = { 11};

#define MAX_BUFFER_SIZE     256

//******************************************************************************
// General I2C State Machine ***************************************************
//******************************************************************************

typedef enum I2C_ModeEnum{
    IDLE_MODE,
    NACK_MODE,
    TX_REG_ADDRESS_MODE,
    RX_REG_ADDRESS_MODE,
    TX_DATA_MODE,
    RX_DATA_MODE,
    SWITCH_TO_RX_MODE,
    SWITHC_TO_TX_MODE,
    TIMEOUT_MODE
} I2C_Mode;


/* Used to track the state of the software state machine*/
I2C_Mode MasterMode = IDLE_MODE;

/* The Register Address/Command to use*/
uint8_t TransmitRegAddr = 0;

/* ReceiveBuffer: Buffer used to receive data in the ISR
 * RXByteCtr: Number of bytes left to receive
 * ReceiveIndex: The index of the next byte to be received in ReceiveBuffer
 * TransmitBuffer: Buffer used to transmit data in the ISR
 * TXByteCtr: Number of bytes left to transfer
 * TransmitIndex: The index of the next byte to be transmitted in TransmitBuffer
 * */
uint8_t ReceiveBuffer[MAX_BUFFER_SIZE] = {0};
uint8_t RXByteCtr = 0;
uint8_t ReceiveIndex = 0;
uint8_t TransmitBuffer[MAX_BUFFER_SIZE] = {0};
uint8_t TXByteCtr = 0;
uint8_t TransmitIndex = 0;



/* I2C Write and Read Functions */

/* For slave device with dev_addr, writes the data specified in *reg_data
 *
 * dev_addr: The slave device address.
 *           Example: SLAVE_ADDR
 * reg_addr: The register or command to send to the slave.
 *           Example: CMD_TYPE_0_MASTER
 * *reg_data: The buffer to write
 *           Example: MasterType0
 * count: The length of *reg_data
 *           Example: TYPE_0_LENGTH
 *  */
I2C_Mode I2C_Master_WriteReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t *reg_data, uint8_t count);

/* For slave device with dev_addr, read the data specified in slaves reg_addr.
 * The received data is available in ReceiveBuffer
 *
 * dev_addr: The slave device address.
 *           Example: SLAVE_ADDR
 * reg_addr: The register or command to send to the slave.
 *           Example: CMD_TYPE_0_SLAVE
 * count: The length of data to read
 *           Example: TYPE_0_LENGTH
 *  */
I2C_Mode I2C_Master_ReadReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t count);
void CopyArray(uint8_t *source, uint8_t *dest, uint8_t count);


I2C_Mode I2C_Master_ReadReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t count)
{
    /* Initialize state machine */
    MasterMode = TX_REG_ADDRESS_MODE;
    TransmitRegAddr = reg_addr;
    RXByteCtr = count;
    TXByteCtr = 0;
    ReceiveIndex = 0;
    TransmitIndex = 0;

    /* Initialize slave address and interrupts */
    UCB2I2CSA = dev_addr;
    UCB2IFG &= ~(UCTXIFG + UCRXIFG);       // Clear any pending interrupts
    UCB2IE &= ~UCRXIE;                       // Disable RX interrupt
    UCB2IE |= UCTXIE;                        // Enable TX interrupt

    UCB2CTLW0 |= UCTR + UCTXSTT;             // I2C TX, start condition
    __bis_SR_register(LPM0_bits + GIE);              // Enter LPM0 w/ interrupts

    return MasterMode;

}


I2C_Mode I2C_Master_WriteReg(uint8_t dev_addr, uint8_t reg_addr, uint8_t *reg_data, uint8_t count)
{
    /* Initialize state machine */
    MasterMode = TX_REG_ADDRESS_MODE;
    TransmitRegAddr = reg_addr;

    //Copy register data to TransmitBuffer
    CopyArray(reg_data, TransmitBuffer, count);

    TXByteCtr = count;
    RXByteCtr = 0;
    ReceiveIndex = 0;
    TransmitIndex = 0;

    /* Initialize slave address and interrupts */
    UCB2I2CSA = dev_addr;
    UCB2IFG &= ~(UCTXIFG + UCRXIFG);       // Clear any pending interrupts
    UCB2IE &= ~UCRXIE;                       // Disable RX interrupt
    UCB2IE |= UCTXIE;                        // Enable TX interrupt

    UCB2CTLW0 |= UCTR + UCTXSTT;             // I2C TX, start condition
    __bis_SR_register(LPM0_bits + GIE);              // Enter LPM0 w/ interrupts

    return MasterMode;
}

void CopyArray(uint8_t *source, uint8_t *dest, uint8_t count)
{
    uint8_t copyIndex = 0;
    for (copyIndex = 0; copyIndex < count; copyIndex++)
    {
        dest[copyIndex] = source[copyIndex];
    }
}


//******************************************************************************
// Device Initialization *******************************************************
//******************************************************************************
void initGPIO()
{
    // Configure GPIO
    LED_OUT &= ~(LED0_PIN | LED1_PIN); // P1 setup for LED & reset output
    LED_DIR |= (LED0_PIN | LED1_PIN);

    // I2C pins
    P7SEL0 |= BIT0 | BIT1;
    P7SEL1 &= ~(BIT0 | BIT1);

    // Disable the GPIO power-on default high-impedance mode to activate
    // previously configured port settings
    PM5CTL0 &= ~LOCKLPM5;
}

void initClockTo16MHz()
{
    // Configure one FRAM waitstate as required by the device datasheet for MCLK
    // operation beyond 8MHz _before_ configuring the clock system.
    FRCTL0 = FRCTLPW | NWAITS_1;

    // Clock System Setup
    CSCTL0_H = CSKEY_H;                     // Unlock CS registers
    CSCTL1 = DCOFSEL_0;                     // Set DCO to 1MHz

    // Set SMCLK = MCLK = DCO, ACLK = LFXTCLK (VLOCLK if unavailable)
    CSCTL2 = SELA__LFXTCLK | SELS__DCOCLK | SELM__DCOCLK;

    // Per Device Errata set divider to 4 before changing frequency to
    // prevent out of spec operation from overshoot transient
    CSCTL3 = DIVA__4 | DIVS__4 | DIVM__4;   // Set all corresponding clk sources to divide by 4 for errata
    CSCTL1 = DCOFSEL_4 | DCORSEL;           // Set DCO to 16MHz

    // Delay by ~10us to let DCO settle. 60 cycles = 20 cycles buffer + (10us / (1/4MHz))
    __delay_cycles(60);
    CSCTL3 = DIVA__1 | DIVS__1 | DIVM__1;   // Set all dividers to 1 for 16MHz operation
    CSCTL0_H = 0;                           // Lock CS registers
}

void initI2C()
{
    UCB2CTLW0 = UCSWRST;                      // Enable SW reset
    UCB2CTLW0 |= UCMODE_3 | UCMST | UCSSEL__SMCLK | UCSYNC; // I2C master mode, SMCLK
    UCB2BRW = 160;                            // fSCL = SMCLK/160 = ~100kHz
    UCB2I2CSA = SLAVE_ADDR;                   // Slave Address
    UCB2CTLW0 &= ~UCSWRST;                    // Clear SW reset, resume operation
    UCB2IE |= UCNACKIE;
}


//******************************************************************************
// Main ************************************************************************
// Send and receive three messages containing the example commands *************
//******************************************************************************
int main(void) {
    WDTCTL = WDTPW | WDTHOLD;   // Stop watchdog timer
    initClockTo16MHz();
    initGPIO();
    initI2C();
    uartInit(A0_uart,
             BAUDRATE_9600,
             NO_PARITY,
             ONE_STOP_BIT);

    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, 0xDE);
    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, 0xAD);
    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, 0xBE);
    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, 0xEF);

    uint8_t index;
    while(1)
    {
        __delay_cycles(120000000);

        #ifdef CMD_A1
            I2C_Master_WriteReg(SLAVE_ADDR, CMD_A1, MasterType0, 0);
        #endif

        #ifdef CMD_B0  
            I2C_Master_WriteReg(SLAVE_ADDR, CMD_TYPE_0_MASTER, MasterType0, TYPE_0_LENGTH); 
        #endif


        #ifdef CMD_B1
            I2C_Master_WriteReg(SLAVE_ADDR, CMD_TYPE_0_MASTER, MasterType0, TYPE_0_LENGTH);
        #endif

        #ifdef CMD_C1
            I2C_Master_WriteReg(SLAVE_ADDR, CMD_TYPE_0_MASTER, MasterType1, TYPE_0_LENGTH );
        #endif
    

        #ifdef CMD_C4
            I2C_Master_WriteReg(SLAVE_ADDR, CMD_TYPE_0_MASTER, MasterType0, TYPE_0_LENGTH);
        #endif

        #ifdef CMD_C5
            I2C_Master_WriteReg(SLAVE_ADDR, CMD_TYPE_0_MASTER, MasterType0, TYPE_0_LENGTH);
        #endif
        #ifdef CMD_D0
            I2C_Master_WriteReg(SLAVE_ADDR, CMD_TYPE_0_MASTER, MasterType2, TYPE_0_LENGTH);
        #endif
        #ifdef CMD_D1
            I2C_Master_WriteReg(SLAVE_ADDR, CMD_TYPE_0_MASTER, MasterType3, TYPE_0_LENGTH);
        #endif
        #ifdef CMD_D2
            I2C_Master_WriteReg(SLAVE_ADDR, CMD_TYPE_0_MASTER, MasterType4, TYPE_0_LENGTH);
        #endif
        #ifdef CMD_D3
            I2C_Master_WriteReg(SLAVE_ADDR, CMD_TYPE_0_MASTER, MasterType0, TYPE_0_LENGTH);
        #endif








        #ifdef CMD_E0
            I2C_Master_ReadReg(SLAVE_ADDR, CMD_TYPE_0_SLAVE, TYPE_0_LENGTH);
            CopyArray(ReceiveBuffer, SlaveType0, TYPE_0_LENGTH);
            for (index = 0; index < TYPE_0_LENGTH; index++) {
                EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SlaveType0[index]);
            }
        #endif

        #ifdef CMD_E1
            I2C_Master_ReadReg(SLAVE_ADDR, CMD_TYPE_0_SLAVE, TYPE_0_LENGTH);
            CopyArray(ReceiveBuffer, SlaveType0, TYPE_0_LENGTH);
            for (index = 0; index < TYPE_0_LENGTH; index++) {
                EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SlaveType0[index]);
            }
        #endif

        #ifdef CMD_E2
            I2C_Master_ReadReg(SLAVE_ADDR, CMD_TYPE_0_SLAVE, TYPE_0_LENGTH);
            CopyArray(ReceiveBuffer, SlaveType0, TYPE_0_LENGTH);
            for (index = 0; index < TYPE_0_LENGTH; index++) {
                EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SlaveType0[index]);
            }
        #endif

        #ifdef CMD_E3
            I2C_Master_ReadReg(SLAVE_ADDR, CMD_TYPE_0_SLAVE, TYPE_0_LENGTH);
            CopyArray(ReceiveBuffer, SlaveType0, TYPE_0_LENGTH);
            for (index = 0; index < TYPE_0_LENGTH; index++) {
                EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SlaveType0[index]);
            }
        #endif
    }

    __bis_SR_register(LPM0_bits + GIE);
    return 0;
}

//******************************************************************************
// UART A0 Interrupt ***********************************************************
//******************************************************************************
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector=USCI_A0_VECTOR
__interrupt
#elif defined(__GNUC__)
__attribute__((interrupt(USCI_A0_VECTOR)))
#endif
void USCI_A0_ISR(void)
{
    switch(__even_in_range(UCA0IV,USCI_UART_UCTXCPTIFG)) {
        case USCI_NONE:
            break;
        case USCI_UART_UCRXIFG:
            while(!(UCA0IFG & UCTXIFG));
            byte = UCA0RXBUF;
            switch(byte) {

            //Write
            case (0xA1):
                I2C_Master_WriteReg(SLAVE_ADDR, 0xA1, MasterType0, 0);
                break;
            case (0xB0):
                I2C_Master_WriteReg(SLAVE_ADDR, 0xB0, MasterType0, 0);
                break;

            case (0xB1):
                I2C_Master_WriteReg(SLAVE_ADDR, 0xB1, MasterType0, 0);
                break;

            case (0xC1):
                I2C_Master_WriteReg(SLAVE_ADDR, 0xC1, MasterType1, 4);
                break;

            case (0xC3):
                //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, byte);
                I2C_Master_WriteReg(SLAVE_ADDR, 0xC3, MasterType0, 4);
                break;
                
            case (0xC4):
                //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, byte);
                I2C_Master_WriteReg(SLAVE_ADDR, 0xC4, MasterType0, 2);
                break;

            case (0xC5):
                //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, byte);
                I2C_Master_WriteReg(SLAVE_ADDR, 0xC5, MasterType0, 4);
                break;

            case (0xD0):
                //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, byte);
                I2C_Master_WriteReg(SLAVE_ADDR, 0xD0, MasterType2, 1);
                break;
            case (0xD1):
                //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, byte);
                I2C_Master_WriteReg(SLAVE_ADDR, 0xD1, MasterType3, 6);
                break;
            case (0xD2):
                //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, byte);
                I2C_Master_WriteReg(SLAVE_ADDR, 0xD2, MasterType4, 17);
                break;
            case (0xD3):
                //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, byte);
                I2C_Master_WriteReg(SLAVE_ADDR, 0xD3, MasterType0, 11);
                break;
    


            //Read
            case (0xE0):
                //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, byte);
                I2C_Master_ReadReg(SLAVE_ADDR, 0xE0, 0x9D);
                CopyArray(ReceiveBuffer, SlaveTypeE0, 0x9D);
                for (index = 0; index < 0x9D; index++) {
                    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SlaveTypeE0[index]);
                }
                break;
            case (0xE1):
                //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, byte);
                I2C_Master_ReadReg(SLAVE_ADDR, 0xE1, 0x4C);
                CopyArray(ReceiveBuffer, SlaveTypeE1, 0x4C);
                for (index = 0; index < 0x4C; index++) {
                    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SlaveTypeE1[index]);
                }
                break;
            case (0xE2):
                //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, byte);
                I2C_Master_ReadReg(SLAVE_ADDR, 0xE2, 0x24);
                CopyArray(ReceiveBuffer, SlaveTypeE2, 0x24);
                for (index = 0; index < 0x24; index++) {
                    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SlaveTypeE2[index]);
                }
                break;
            case (0xE3):
                //EUSCI_A_UART_transmitData(EUSCI_A0_BASE, byte);
                I2C_Master_ReadReg(SLAVE_ADDR, 0xE3, 0x05);
                CopyArray(ReceiveBuffer, SlaveTypeE3, 0x05);
                for (index = 0; index < 0x05; index++) {
                    EUSCI_A_UART_transmitData(EUSCI_A0_BASE, SlaveTypeE3[index]);
                }
                break;
            default:
                break;
            }
            break;
        case USCI_UART_UCTXIFG:
            break;
        case USCI_UART_UCSTTIFG:
            break;
        case USCI_UART_UCTXCPTIFG:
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
  //Must read from UCB2RXBUF
  uint8_t rx_val = 0;
  switch(__even_in_range(UCB2IV, USCI_I2C_UCBIT9IFG))
  {
    case USCI_NONE:          break;         // Vector 0: No interrupts
    case USCI_I2C_UCALIFG:   break;         // Vector 2: ALIFG
    case USCI_I2C_UCNACKIFG:                // Vector 4: NACKIFG
      break;
    case USCI_I2C_UCSTTIFG:  break;         // Vector 6: STTIFG
    case USCI_I2C_UCSTPIFG:  break;         // Vector 8: STPIFG
    case USCI_I2C_UCRXIFG3:  break;         // Vector 10: RXIFG3
    case USCI_I2C_UCTXIFG3:  break;         // Vector 12: TXIFG3
    case USCI_I2C_UCRXIFG2:  break;         // Vector 14: RXIFG2
    case USCI_I2C_UCTXIFG2:  break;         // Vector 16: TXIFG2
    case USCI_I2C_UCRXIFG1:  break;         // Vector 18: RXIFG1
    case USCI_I2C_UCTXIFG1:  break;         // Vector 20: TXIFG1
    case USCI_I2C_UCRXIFG0:                 // Vector 22: RXIFG0
        rx_val = UCB2RXBUF;
        if (RXByteCtr)
        {
          ReceiveBuffer[ReceiveIndex++] = rx_val;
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
              if (RXByteCtr)
                  MasterMode = SWITCH_TO_RX_MODE;   // Need to start receiving now
              else
                  MasterMode = TX_DATA_MODE;        // Continue to transmision with the data in Transmit Buffer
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
                  UCB2TXBUF = TransmitBuffer[TransmitIndex++];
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
    default: break;
  }
}