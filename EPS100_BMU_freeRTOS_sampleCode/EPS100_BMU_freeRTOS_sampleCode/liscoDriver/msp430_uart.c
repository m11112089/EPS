/**
 * *****************************************************************************
 * 
 * @file msp430_uart.c
 * @brief Driver for UART module (with driverlib) 
 * @details This module is used to initialize the UART module and send/receive
 *  data.
 * @author Wayne Lee
 * @date 2025-05-13
 * @version 0.1
 * 
 * *****************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * *****************************************************************************
 */

/* header include */
#include "liscoDriver/msp430_uart.h"

/* Global variables (legacy, need to be optimized) */
uint16_t i;
uint8_t uartA0RxBuffer[];
uint8_t uartA0RxCtrl = 0;
uint8_t uartA0RxIndex = 0;


/* Instance for UART channel (eUSCI_Ax) initialization */

/* To fill the values, please check slau367p.pdf */
/* A quick list:                                 */
/* SMCLK (Hz) overSampleing clockPrescalar firstModReg secondModReg baudRate
 * 16000000   1             104            2           0xD6         9600
 * 16000000   1             52             1           0x49         19200
 * 16000000   1             26             0           0xB6         38400
 * 16000000   1             17             5           0xDD         57600
 * 16000000   1             8              10          0xF7         115200   */

/* IMPORTANT: The configuration for baudRate 9600 (from slau367p.pdf) is 
 * different from that given in the website (https://software-dl.ti.com/msp430/
 * msp430_public_sw/mcu/msp430/MSP430BaudRateConverter/index.html). Both of them
 * seem run properly.
 */

/* Settings of 8N1, baud rate = 9600, SMCLK = 16 MHz for EUSCI_A0 */
static const EUSCI_A_UART_initParam param_eusci_A0 = {
    .selectClockSource = EUSCI_A_UART_CLOCKSOURCE_SMCLK,
    .clockPrescalar = 104,
    .firstModReg = 2,
    .secondModReg = 0xD6,
    .parity = EUSCI_A_UART_NO_PARITY,
    .msborLsbFirst = EUSCI_A_UART_LSB_FIRST,
    .numberofStopBits = EUSCI_A_UART_ONE_STOP_BIT,
    .uartMode = EUSCI_A_UART_MODE,
    .overSampling = EUSCI_A_UART_OVERSAMPLING_BAUDRATE_GENERATION
};

/* Settings of 8N1, baud rate = 9600, SMCLK = 16 MHz for EUSCI_A1 */
static const EUSCI_A_UART_initParam param_eusci_A1 = {
    .selectClockSource = EUSCI_A_UART_CLOCKSOURCE_SMCLK,
    .clockPrescalar = 104,
    .firstModReg = 2,
    .secondModReg = 0xD6,
    .parity = EUSCI_A_UART_NO_PARITY,
    .msborLsbFirst = EUSCI_A_UART_LSB_FIRST,
    .numberofStopBits = EUSCI_A_UART_ONE_STOP_BIT,
    .uartMode = EUSCI_A_UART_MODE,
    .overSampling = EUSCI_A_UART_OVERSAMPLING_BAUDRATE_GENERATION
};

/* Settings of 8N1, baud rate = 9600, SMCLK = 16 MHz for EUSCI_A2 */
static const EUSCI_A_UART_initParam param_eusci_A2 = {
    .selectClockSource = EUSCI_A_UART_CLOCKSOURCE_SMCLK,
    .clockPrescalar = 104,
    .firstModReg = 2,
    .secondModReg = 0xD6,
    .parity = EUSCI_A_UART_NO_PARITY,
    .msborLsbFirst = EUSCI_A_UART_LSB_FIRST,
    .numberofStopBits = EUSCI_A_UART_ONE_STOP_BIT,
    .uartMode = EUSCI_A_UART_MODE,
    .overSampling = EUSCI_A_UART_OVERSAMPLING_BAUDRATE_GENERATION
};

/* Settings of 8N1, baud rate = 9600, SMCLK = 16 MHz for EUSCI_A3 */
static const EUSCI_A_UART_initParam param_eusci_A3 = {
    .selectClockSource = EUSCI_A_UART_CLOCKSOURCE_SMCLK,
    .clockPrescalar = 104,
    .firstModReg = 2,
    .secondModReg = 0xD6,
    .parity = EUSCI_A_UART_NO_PARITY,
    .msborLsbFirst = EUSCI_A_UART_LSB_FIRST,
    .numberofStopBits = EUSCI_A_UART_ONE_STOP_BIT,
    .uartMode = EUSCI_A_UART_MODE,
    .overSampling = EUSCI_A_UART_OVERSAMPLING_BAUDRATE_GENERATION
};


/* Structure to hold the UART hardware registers and GPIO configuration */
typedef struct {
    uint16_t baseAddress;
    uint8_t gpioPort;
    uint16_t gpioPins;
    uint8_t gpioFunction;
} uart_hw_regs_t;

/* UART hardware registers instances (eUSCI_A0) */
static const uart_hw_regs_t UART_HW_A0 = {
    .baseAddress = EUSCI_A0_BASE,
    .gpioPort = GPIO_PORT_P2,
    .gpioPins = GPIO_PIN0 | GPIO_PIN1,
    .gpioFunction = GPIO_SECONDARY_MODULE_FUNCTION
};

/* UART hardware registers instances (eUSCI_A1) */
static const uart_hw_regs_t UART_HW_A1 = {
    .baseAddress = EUSCI_A1_BASE,
    .gpioPort = GPIO_PORT_P2,
    .gpioPins = GPIO_PIN5 | GPIO_PIN6,
    .gpioFunction = GPIO_SECONDARY_MODULE_FUNCTION
};

/* UART hardware registers instances (eUSCI_A2) */
static const uart_hw_regs_t UART_HW_A2 = {
    .baseAddress = EUSCI_A2_BASE,
    .gpioPort = GPIO_PORT_P5,
    .gpioPins = GPIO_PIN4 | GPIO_PIN5,
    .gpioFunction = GPIO_SECONDARY_MODULE_FUNCTION
};

/* UART hardware registers instances (eUSCI_A3) */
static const uart_hw_regs_t UART_HW_A3 = {
    .baseAddress = EUSCI_A3_BASE,
    .gpioPort = GPIO_PORT_P6,
    .gpioPins = GPIO_PIN0 | GPIO_PIN1,
    .gpioFunction = GPIO_PRIMARY_MODULE_FUNCTION
};


/* UART initialization function */
void uart_init(uart_BaseAddress_t uartBase)
{
    uart_hw_regs_t            *hw = NULL;
    EUSCI_A_UART_initParam *param = NULL;

    switch (uartBase) {
        case A0_UART:
            hw = &UART_HW_A0;
            param = &param_eusci_A0;
            break;
        case A1_UART:
            hw = &UART_HW_A1;
            param = &param_eusci_A1;
            break;
        case A2_UART:
            hw = &UART_HW_A2;
            param = &param_eusci_A2;
            break;
        case A3_UART:
            hw = &UART_HW_A3;
            param = &param_eusci_A3;
            break;
        default:
            return;
    }

    if ( STATUS_FAIL == EUSCI_A_UART_init(hw->baseAddress, param) ) {
        return;
    }

    GPIO_setAsPeripheralModuleFunctionInputPin(
        hw->gpioPort,
        hw->gpioPins,
        hw->gpioFunction
    );

    EUSCI_A_UART_enable(hw->baseAddress);

    // Enable RX interrupt
    HWREG16(hw->baseAddress + OFS_UCAxIE) |= UCRXIE;

    // Remove and put it in vApplicationDaemonTaskStartupHook()
    // __enable_interrupt();
}


/* Legacy code, need to be optimized */ 
#if (DISPLAY_DEBUG_INFO == 1) 
/* UART send string function (by MCU, not recommend) */
int uart_send_str(const char *str, size_t max_length)
{
    int status = FAILED;

    if (str != NULL) {
        status = SUCCESSFUL;
        if (max_length == 0) {
            while (*str != '\0') {
                switch(CONSOLE_PORT)
                {
                    case CN43_A0_UART:
                        while(!(UCA0IFG & UCTXIFG));
                        UCA0TXBUF = *str;
                        if (*str == '\n') {
                            while(!(UCA0IFG & UCTXIFG));
                            UCA0TXBUF = '\r';
                        }
                        break;
                    case CN46_A1_UART:
                        while(!(UCA1IFG & UCTXIFG));
                        UCA1TXBUF = *str;
                        if (*str == '\n') {
                            while(!(UCA1IFG & UCTXIFG));
                            UCA1TXBUF = '\r';
                        }
                        break;
                    case CN61_A2_UART:
                        while(!(UCA2IFG & UCTXIFG));
                        UCA2TXBUF = *str;
                        if (*str == '\n') {
                            while(!(UCA2IFG & UCTXIFG));
                            UCA2TXBUF = '\r';
                        }
                        break;
                    case CN45_A3_UART:
                        while(!(UCA3IFG & UCTXIFG));
                        UCA3TXBUF = *str;
                        if (*str == '\n') {
                            while(!(UCA3IFG & UCTXIFG));
                            UCA3TXBUF = '\r';
                        }
                        break;
                }

                str++;
            }
        } else {
            int index = 0;
            for (index = 0; index < max_length; index++){
                switch(CONSOLE_PORT) {
                    case CN43_A0_UART:
                        while(!(UCA0IFG & UCTXIFG));
                        UCA0TXBUF = *str;
                        if (*str == '\n') {
                            while(!(UCA0IFG & UCTXIFG));
                            UCA0TXBUF = '\r';
                        }
                        break;
                    case CN46_A1_UART:
                        while(!(UCA1IFG & UCTXIFG));
                        UCA1TXBUF = *str;
                        if (*str == '\n') {
                            while(!(UCA1IFG & UCTXIFG));
                            UCA1TXBUF = '\r';
                        }
                        break;
                    case CN61_A2_UART:
                        while(!(UCA2IFG & UCTXIFG));
                        UCA2TXBUF = *str;
                        if (*str == '\n') {
                            while(!(UCA2IFG & UCTXIFG));
                            UCA2TXBUF = '\r';
                        }
                        break;
                    case CN45_A3_UART:
                        while(!(UCA3IFG & UCTXIFG));
                        UCA3TXBUF = *str;
                        if (*str == '\n') {
                            while(!(UCA3IFG & UCTXIFG));
                            UCA3TXBUF = '\r';
                        }
                        break;
                }

                str++;
            }
        }
    }
    return status;
}
#else
int uart_send_str(const char *str, size_t max_length)
{
    return FAILED;
}
#endif


/* Legacy code, need to be optimized */
void uartTransmitData
(
    uint16_t baseAddress,
    uint8_t *buf,
    uint8_t size
)
{
    //unsigned int i, len;
    //len = strlen(buf);
    uint8_t i;
    for (i=0; i<size; i++) {
        switch(baseAddress)
        {
        case CN43_A0_UART:
            EUSCI_A_UART_transmitData(EUSCI_A0_BASE, buf[i]);
            break;
        case CN46_A1_UART:
            EUSCI_A_UART_transmitData(EUSCI_A1_BASE, buf[i]);
            break;
        case CN61_A2_UART:
            EUSCI_A_UART_transmitData(EUSCI_A2_BASE, buf[i]);
            break;
        case CN45_A3_UART:
            EUSCI_A_UART_transmitData(EUSCI_A3_BASE, buf[i]);
            break;
        default:
            break;
        }
    }
}
