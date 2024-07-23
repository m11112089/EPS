#include <stdio.h>
#include <msp430.h> 


/**
 * main.c
 */
#include <msp430.h>
#include <tiDriver/driverlib.h>
#include <interfaceUart.h>

#include <fram_memory_map.h>
#include <msp430_fram.h>

#define CONSOLE_PORT

// ****************************************************************************
// Clock Init Function
// ****************************************************************************
void clock16MHzInit();
void clock16MHzInit()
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

// ****************************************************************************
// main function
// ****************************************************************************
const uint8_t empty_data = 0x00;

int main(void)
{
    WDTCTL = WDTPW | WDTHOLD;               // Stop WDT
    P1OUT &= ~BIT0;                         // Clear P1.0 output latch
    P1DIR |= BIT0;                          // For LED

    clock16MHzInit();                       // clock set as 16MHz
    PM5CTL0 &= ~LOCKLPM5;                   // set LPM5
    uartInit(A0_uart,
             BAUDRATE_9600,
             NO_PARITY,
             ONE_STOP_BIT);                 // Debug port

    MPUCTL0 = MPUPW;  // Add this line to unlock MPU registers

    enableFramProtectionInterrupt();
    FRAM_write[0]++;

    //MPUCTL0 = MPUPW | MPUENA | MPUSEGIE; //Enable MPU protection // MPU registers locked until BOR

    __enable_interrupt();  // Enable global interrupt

    while(1)
    {
        __delay_cycles(8000000);
        FRAMCtl_A_disableWriteProtection();
        FRAM_write[0]++;
        //FRAM_write[0] = 0x05;
        uartTransmitData(A0_uart, (uint8_t*)&FRAM_write, sizeof(FRAM_write));
        FRAMCtl_A_enableWriteProtection();
        //FRAM_write[0]++;
        FRAM_write[0] = 0x05;
    }
}


//******************************************************************************
// UART A0 Interrupt ***********************************************************
//******************************************************************************
uint8_t byte;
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
            uartTransmitData(A0_uart, (uint8_t*)&byte, sizeof(byte));

            switch(byte)
            {
                case 0xCC:
                    FRAM_write[0] = 0x00;
                    //framWrite8(&empty_data, &FRAM_write, sizeof(empty_data));
                    break;
                default:
                    uartTransmitData(A0_uart, (uint8_t*)&byte, sizeof(byte));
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
// FRAM Protection Interrupt ***************************************************
//******************************************************************************
uint8_t fail = 0xFF;
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector=SYSNMI_VECTOR
__interrupt void SYSNMI_ISR(void)
#elif defined(__GNUC__)
void __attribute__ ((interrupt(SYSNMI_VECTOR))) SYSNMI_ISR (void)
#else
#error Compiler not supported!
#endif
{
    switch(__even_in_range(SYSSNIV, SYSSNIV__LEACMD))
    {
        case SYSSNIV__NONE       : break;   // No interrupt pending
        case SYSSNIV__UBDIFG     : break;   // Uncorrectable FRAM bit error detection
        case SYSSNIV__ACCTEIFG   : break;   // FRAM Access Time Error
        case SYSSNIV__MPUSEGPIFG : break;   // MPUSEGPIFG encapsulated IP memory segment violation
        case SYSSNIV__MPUSEGIIFG : break;   // MPUSEGIIFG information memory segment violation
        case SYSSNIV__MPUSEG1IFG : break;   // MPUSEG1IFG segment 1 memory violation
        case SYSSNIV__MPUSEG2IFG : break;   // MPUSEG2IFG segment 2 memory violation
        case SYSSNIV__MPUSEG3IFG : break;   // MPUSEG3IFG segment 3 memory violation
        case SYSSNIV__VMAIFG     : break;   // VMAIFG Vacant memory access
        case SYSSNIV__JMBINIFG   : break;   // JMBINIFG JTAG mailbox input
        case SYSSNIV__JMBOUTIFG  : break;   // JMBOUTIFG JTAG mailbox output
        case SYSSNIV__CBDIFG     : break;   // Correctable FRAM bit error detection
        case SYSSNIV__WPROT      :          // FRAM write protection detection
            //P1OUT ^= BIT0;                  // Set BREAKPOINT here and watch ptr
            uartTransmitData(A0_uart, (uint8_t*)&fail, sizeof(fail));
            break;
        case SYSSNIV__LEATO    : break;   // LEA time-out fault
        case SYSSNIV__LEACMD   : break;   // LEA command fault
        default: break;
    }
}

