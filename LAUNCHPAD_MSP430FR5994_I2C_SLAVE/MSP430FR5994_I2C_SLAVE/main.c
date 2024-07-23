#include <msp430.h> 
#include <stdint.h>
#include <interfaceUart.h>
#include <driverlib.h>

//******************************************************************************
// Pin Config
//******************************************************************************
#define LED_OUT     P1OUT
#define LED_DIR     P1DIR
#define LED0_PIN    BIT0
#define LED1_PIN    BIT1

//******************************************************************************
// Example Commands
//******************************************************************************
#define SLAVE_ADDR  0x48
#define TM_OPCODE               0
#define TC_OPCODE               3

#define asohLength               157
uint8_t asohData [asohLength] = { [0 ... asohLength-1] = 0xEE};
#define dsohLength               76
uint8_t dsohData [dsohLength] = { [0 ... dsohLength-1] = 0xCC};
#define confLength               36
uint8_t confData [confLength] = { [0 ... confLength-1] = 0xAA};
#define versLength               5
uint8_t versData [versLength] = {0x03, 0xE3, 0x01, 0x01, 0xE0};

#define TC_LENGTH               3
uint8_t TC_CMD [TC_LENGTH] = {[0 ... TC_LENGTH-1] = 0x00};
#define MAX_BUFFER_SIZE         256
uint8_t TM_LENGTH = 0;
uint8_t TM_DATA[MAX_BUFFER_SIZE] = {0};

//******************************************************************************
// General I2C State Machine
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

typedef enum I2C_SlaveByteCtrl{
    MST_LEN_BYTE,
    MST_DATA_BYTE,
    MST_CHECK_BYTE,
    SLV_TM_DATA,
} I2C_Control;

typedef enum TC_OpCode{
    ASOH = 0xE0,
    DSOH = 0xE1,
    CONF = 0xE2,
    VERS = 0xE3,
} tm_Code;

//I2C_Mode SlaveMode = RX_REG_ADDRESS_MODE;
//uint8_t ReceiveRegAddr = 0;
uint8_t ReceiveBuffer[MAX_BUFFER_SIZE] = {0};
//uint8_t RXByteCtr = 0;
//uint8_t ReceiveIndex = 0;
uint8_t TransmitBuffer[MAX_BUFFER_SIZE] = {0};
uint8_t TXByteCtr = 0;
uint8_t TransmitIndex = 0;

void CopyArray(uint8_t *source, uint8_t *dest, uint8_t count);
void CopyArray(uint8_t *source, uint8_t *dest, uint8_t count)
{
    uint8_t copyIndex = 0;
    for (copyIndex = 0; copyIndex < count; copyIndex++)
    {
        dest[copyIndex] = source[copyIndex];
    }
}

//******************************************************************************
// Device Initialization
//******************************************************************************
void initGPIO()
{
    //LEDs
    LED_DIR |= LED0_PIN | LED1_PIN;
    LED_OUT &= ~(LED0_PIN | LED1_PIN);         // P1 setup for LED & reset output

    // I2C pins
    P7SEL0 |= BIT0 | BIT1;
    P7SEL1 &= ~(BIT0 | BIT1);

    // Disable the GPIO power-on default high-impedance mode to activate
    // previously configured port settings
    PM5CTL0 &= ~LOCKLPM5;
}

void initI2C()
{
    UCB2CTLW0 = UCSWRST;                      // Software reset enabled
    UCB2CTLW0 |= UCMODE_3 | UCSYNC;           // I2C mode, sync mode
    UCB2I2COA0 = SLAVE_ADDR | UCOAEN;        // Own Address and enable
    UCB2CTLW0 &= ~UCSWRST;                    // clear reset register
    UCB2IE |= UCRXIE + UCSTPIE;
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

//******************************************************************************
// Main
//******************************************************************************
int main(void)
{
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
    while(1) {
        __delay_cycles(32000000);
        for (index = 0; index < TM_LENGTH; index++) {
            EUSCI_A_UART_transmitData(EUSCI_A0_BASE, TM_DATA[index]);
        }
    }

    __bis_SR_register(LPM0_bits + GIE);
    return 0;
}

typedef enum {
    XOR_MODE,
    SUM_MODE,
    CRC_MODE,
} checksumModeList_t;

uint8_t checksumOperation(uint8_t checksumData, uint8_t byte, uint8_t checksumMode);
uint8_t checksumOperation(uint8_t checksumData, uint8_t byte, uint8_t checksumMode) {
    switch (checksumMode) {
        case XOR_MODE:
            checksumData ^= byte;
            break;
        default:
            break;
    }
    return checksumData;
}

typedef struct {
    uint8_t packetLen;
    uint8_t data[MAX_BUFFER_SIZE];
    uint8_t checksum;
} cmdPacket_t;

//#pragma PERSISTENT( byte )
uint8_t byte = 0;
//#pragma PERSISTENT( obcI2cByteCtrl )
uint8_t obcI2cByteCtrl = MST_LEN_BYTE;
//#pragma PERSISTENT( obcI2cLenCtrl )
uint8_t obcI2cLenCtrl = 0;
//#pragma PERSISTENT( obcI2cPcktChecksum )
uint8_t obcI2cPcktChecksum = 0x00;
//#pragma PERSISTENT( obcI2cDataIndex )
uint8_t obcI2cDataIndex = 0;
//#pragma PERSISTENT( i2cCmdBuffer )
cmdPacket_t i2cCmdBuffer = {0x00};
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
        case USCI_NONE:          break;         // Vector 0: No interrupts
        case USCI_I2C_UCALIFG:   break;         // Vector 2: ALIFG
        case USCI_I2C_UCNACKIFG: break;         // Vector 4: NACKIFG
        case USCI_I2C_UCSTTIFG:  break;         // Vector 6: STTIFG
        case USCI_I2C_UCSTPIFG:
            UCB2IFG &= ~(UCTXIFG0);
            break;         // Vector 8: STPIFG
        case USCI_I2C_UCRXIFG3:  break;         // Vector 10: RXIFG3
        case USCI_I2C_UCTXIFG3:  break;         // Vector 12: TXIFG3
        case USCI_I2C_UCRXIFG2:  break;         // Vector 14: RXIFG2
        case USCI_I2C_UCTXIFG2:  break;         // Vector 16: TXIFG2
        case USCI_I2C_UCRXIFG1:  break;         // Vector 18: RXIFG1
        case USCI_I2C_UCTXIFG1:  break;         // Vector 20: TXIFG1
        case USCI_I2C_UCRXIFG0:                 // Vector 22: RXIFG0
            byte = UCB2RXBUF;
            switch (obcI2cByteCtrl)
            {
                case (MST_LEN_BYTE):
                    if (byte == 0x00) {
                        break;
                    }
                    //printk("len\n");
                    i2cCmdBuffer.packetLen = byte;
                    obcI2cLenCtrl = byte;
                    obcI2cByteCtrl = MST_DATA_BYTE;
                    obcI2cPcktChecksum = checksumOperation(obcI2cPcktChecksum, byte, XOR_MODE);
                    //UCB2IE &= ~UCTXIE;                       // Disable TX interrupt
                    //UCB2IE |= UCRXIE;                        // Enable RX interrupt
                    break;
                case (MST_DATA_BYTE):
                    //printk("data\n");
                    i2cCmdBuffer.data[obcI2cDataIndex++] = byte;
                    obcI2cPcktChecksum = checksumOperation(obcI2cPcktChecksum, byte, XOR_MODE);
                    obcI2cLenCtrl--;
                    if (obcI2cLenCtrl == 0) {
                        obcI2cByteCtrl = MST_CHECK_BYTE;
                    }
                    //UCB2IE &= ~UCTXIE;                       // Disable TX interrupt
                    //UCB2IE |= UCRXIE;                        // Enable RX interrupt
                    break;
                case (MST_CHECK_BYTE):
                    //printk("check\n");
                    i2cCmdBuffer.checksum = byte;
                    obcI2cPcktChecksum = checksumOperation(obcI2cPcktChecksum, byte, XOR_MODE);
                    if (obcI2cPcktChecksum == i2cCmdBuffer.checksum) {
                        switch (i2cCmdBuffer.data[0]) {
                            case (ASOH):
                                TM_LENGTH = asohLength;
                                CopyArray(asohData, TM_DATA, sizeof(asohData));
                                break;
                            case (DSOH):
                                TM_LENGTH = dsohLength;
                                CopyArray(dsohData, TM_DATA, sizeof(dsohData));
                                break;
                            case (CONF):
                                TM_LENGTH = confLength;
                                CopyArray(confData, TM_DATA, sizeof(confData));
                                break;
                            case (VERS):
                                TM_LENGTH = versLength;
                                CopyArray(versData, TM_DATA, sizeof(versData));
                                break;
                            default:
                                break;
                        }
                        obcI2cByteCtrl = SLV_TM_DATA;
                        TXByteCtr = TM_LENGTH;
                        //Fill out the TransmitBuffer
                        UCB2IE &= ~UCRXIE;                       // Disable RX interrupt
                        UCB2IE |= UCTXIE;                        // Enable TX interrupt
                        CopyArray(TM_DATA, TransmitBuffer, TM_LENGTH);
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
        case USCI_I2C_UCTXIFG0:                 // Vector 24: TXIFG0
            switch (obcI2cByteCtrl)
            {
                case (SLV_TM_DATA):
                    UCB2TXBUF = TransmitBuffer[TransmitIndex++];
                    TXByteCtr--;
                    if (TXByteCtr == 0) {
                        //Done Transmitting MSG
                        obcI2cByteCtrl = MST_LEN_BYTE;
                        obcI2cDataIndex = 0;
                        obcI2cLenCtrl = 0;
                        i2cCmdBuffer.checksum = 0x00; //
                        obcI2cPcktChecksum = 0x00;
                        UCB2IE &= ~(UCTXIE);
                        UCB2IE |= UCRXIE;                          // Enable RX interrupt
                        TransmitIndex = 0;
                    }
                    break;
                default:
                    __no_operation();
                     break;
            }
            break;                      // Interrupt Vector: I2C Mode: UCTXIFG
        default:
            break;
  }
}
