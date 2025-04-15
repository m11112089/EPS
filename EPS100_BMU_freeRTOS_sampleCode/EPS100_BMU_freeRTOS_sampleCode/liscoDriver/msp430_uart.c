/*
 * bmu_uart.c
 *
 *  Created on: Jul 20, 2023
 *      Author: bensh
 */

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <msp430_uart.h>

//*****************************************************************************
// List of Variables
//*****************************************************************************
uint16_t i;
uint8_t uartA0RxBuffer[];
uint8_t uartA0RxCtrl = 0;
uint8_t uartA0RxIndex = 0;

//*****************************************************************************
// See msp430_uart.h for details of how to use this function.
//*****************************************************************************
int uartInit
(
    uint8_t uartBaseAddress,
    uint8_t uartBaudrate,
    uint8_t uartParity,
    uint8_t uartNumberStopBits
)
{
    EUSCI_A_UART_initParam param = {0};
    uint8_t gpio_port;
    uint8_t gpio_pin;
    uint8_t gpio_function;
    uint16_t baseAddress;

    switch(uartBaseAddress)
    {
        case CN43_A0_UART:
            baseAddress = EUSCI_A0_BASE;
            gpio_port = GPIO_PORT_P2;
            gpio_pin = GPIO_PIN0 + GPIO_PIN1;
            gpio_function = GPIO_SECONDARY_MODULE_FUNCTION;
            break;
        case CN46_A1_UART:
            baseAddress = EUSCI_A1_BASE;
            gpio_port = GPIO_PORT_P2;
            gpio_pin = GPIO_PIN5 + GPIO_PIN6;
            gpio_function = GPIO_SECONDARY_MODULE_FUNCTION;
            break;
        case CN61_A2_UART:
            baseAddress = EUSCI_A2_BASE;
            gpio_port = GPIO_PORT_P5;
            gpio_pin = GPIO_PIN4 + GPIO_PIN5;
            gpio_function = GPIO_PRIMARY_MODULE_FUNCTION;
            break;
        case CN45_A3_UART:
            baseAddress = EUSCI_A3_BASE;
            gpio_port = GPIO_PORT_P6;
            gpio_pin = GPIO_PIN0 + GPIO_PIN1;
            gpio_function = GPIO_PRIMARY_MODULE_FUNCTION;
            break;
        default:
            break;
    }

    switch(uartBaudrate)
    {
        case BAUDRATE_9600:
            param.clockPrescalar = 104;
            param.firstModReg = 2;
            param.secondModReg = 182;
            param.overSampling = EUSCI_A_UART_OVERSAMPLING_BAUDRATE_GENERATION;
            break;
        case BAUDRATE_19200:
            param.clockPrescalar = 52;
            param.firstModReg = 1;
            param.secondModReg = 73;
            param.overSampling = EUSCI_A_UART_OVERSAMPLING_BAUDRATE_GENERATION;
            break;
        case BAUDRATE_38400:
            param.clockPrescalar = 26;
            param.firstModReg = 0;
            param.secondModReg = 214;
            param.overSampling = EUSCI_A_UART_OVERSAMPLING_BAUDRATE_GENERATION;
            break;
        case BAUDRATE_57600:
            param.clockPrescalar = 17;
            param.firstModReg = 5;
            param.secondModReg = 221;
            param.overSampling = EUSCI_A_UART_OVERSAMPLING_BAUDRATE_GENERATION;
            break;
        case BAUDRATE_115200:
            param.clockPrescalar = 8;
            param.firstModReg = 10;
            param.secondModReg = 247;
            param.overSampling = EUSCI_A_UART_OVERSAMPLING_BAUDRATE_GENERATION;
            break;
        default:
            break;
    }

    switch(uartParity)
    {
        case NO_PARITY:
            param.parity = EUSCI_A_UART_NO_PARITY;
            break;
        case ODD_PARITY:
            param.parity = EUSCI_A_UART_ODD_PARITY;
            break;
        case EVEN_PARITY:
            param.parity = EUSCI_A_UART_EVEN_PARITY ;
            break;
        default:
            break;
    }

    switch(uartNumberStopBits)
    {
        case ONE_STOP_BIT:
            param.numberofStopBits = EUSCI_A_UART_ONE_STOP_BIT;
            break;
        case TWO_STOP_BITS:
            param.numberofStopBits = EUSCI_A_UART_TWO_STOP_BITS;
            break;
        default:
            break;
    }

    param.selectClockSource = EUSCI_A_UART_CLOCKSOURCE_SMCLK;
    param.msborLsbFirst = EUSCI_A_UART_LSB_FIRST;
    param.uartMode = EUSCI_A_UART_MODE;

    if (STATUS_FAIL == EUSCI_A_UART_init(baseAddress, &param)) {
        return FAILED;
    }

    GPIO_setAsPeripheralModuleFunctionInputPin(
        gpio_port,
        gpio_pin,
        gpio_function
    );

    EUSCI_A_UART_enable(baseAddress);
    UCA3IE |= UCRXIE;
    //UCA2IE |= UCRXIE;
    //UCA1IE |= UCRXIE;
    __enable_interrupt();

    return SUCCESSFUL;
}

//*****************************************************************************
// See msp430_uart.h for details of how to use this function.
//*****************************************************************************
#if (DISPLAY_DEBUG_INFO == 1)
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
int uart_send_str(const char *str)
{
    return FAILED;
}
#endif
//*****************************************************************************
// See lpdu_uart.h for details of how to use this function.
//*****************************************************************************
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
