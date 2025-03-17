/**
 * ************************************************************************
 * 
 * @file msp430_uart.c
 * @brief This file contains the implement of operating the msp430fr5994
 *  UART bus.
 * @details For the use of functions, please see msp430_uart.h.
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
#include "msp430_uart.h"

// Set the RX buffer size (UART DMA)
#define BMU_ANAL_HK_BUFFER_SIZE 65
#define BMU_SOH_STATUS_BUFFER_SIZE 8

uint8_t RX_DMA_Buffer[BMU_ANAL_HK_BUFFER_SIZE] = {0};
uint8_t RX_DMA_Buffer1[BMU_SOH_STATUS_BUFFER_SIZE] = {0};
uint8_t test_pattern = {0xA1};

// List of Variables
uint16_t i = 0;
uint8_t uartA0RxBuffer[] = {};
uint8_t uartA0RxCtrl = 0;
uint8_t uartA0RxIndex = 0;
//static bool dataAvailable = false;
//uint8_t RXData = 0;
//uint8_t TXData = 0;


uart_result_t uartInit(
    uart_Base_Address_t uartBaseAddress, // original: uint8_t
    uart_Baudrate_Value_t uartBaudrate, // original: uint8_t
    uart_parity_mode_t uartParity, // original: uint8_t
    uart_stop_bits_t uartNumberStopBits // original: uint8_t
)
{
    EUSCI_A_UART_initParam param = {0};
    uint8_t gpio_port;
    uint8_t gpio_pin;
    uint8_t gpio_function;
    uint16_t baseAddress;

    switch(uartBaseAddress)
    {
        case A0_uart:
            baseAddress = EUSCI_A0_BASE;
            gpio_port = GPIO_PORT_P2;
            gpio_pin = GPIO_PIN0 + GPIO_PIN1;
            gpio_function = GPIO_SECONDARY_MODULE_FUNCTION;
            break;
        case A1_uart:
            baseAddress = EUSCI_A1_BASE;
            gpio_port = GPIO_PORT_P2;
            gpio_pin = GPIO_PIN5 + GPIO_PIN6;
            gpio_function = GPIO_SECONDARY_MODULE_FUNCTION;
            break;
        case A2_uart:
            baseAddress = EUSCI_A2_BASE;
            gpio_port = GPIO_PORT_P5;
            gpio_pin = GPIO_PIN4 + GPIO_PIN5;
            gpio_function = GPIO_PRIMARY_MODULE_FUNCTION;
            break;
        case A3_uart:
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
        return FAIL;
    }

    GPIO_setAsPeripheralModuleFunctionInputPin(
        gpio_port,
        gpio_pin,
        gpio_function
    );

    //GPIO_setOutputLowOnPin( GPIO_PORT_P6, GPIO_PIN0 );
    //GPIO_setAsOutputPin( GPIO_PORT_P6, GPIO_PIN0 );
    //GPIO_setAsPeripheralModuleFunctionInputPin( GPIO_PORT_P6, GPIO_PIN1, GPIO_PRIMARY_MODULE_FUNCTION );
    //GPIO_setAsPeripheralModuleFunctionOutputPin( GPIO_PORT_P6, GPIO_PIN0, GPIO_PRIMARY_MODULE_FUNCTION );

    //EUSCI_A_UART_enableInterrupt(baseAddress, EUSCI_A_UART_RECEIVE_INTERRUPT);
    //__enable_interrupt();

    EUSCI_A_UART_enable(baseAddress);
    UCA3IE |= UCRXIE;
    UCA2IE |= UCRXIE;
    UCA1IE |= UCRXIE;
    __enable_interrupt();

    return SUCCESS;
}


void init_DMA(dma_t dma_channel) {
    switch (dma_channel) {
        case DMA0:
            // Close DMA0 channel
            DMA0CTL &= ~DMAEN;

            // Setup DMA channel 0 for UART RX
            // Repeated single transfer | Source address fixed | Destination Address Incremented ...
            //  | Enable DMA | Source byte transfer | Destination byte transfer
            DMA0CTL |= DMADT_4 | DMASRCINCR_0 | DMADSTINCR_3 | DMAIE | DMADSTBYTE | DMASRCBYTE;

            // Setup the source address of the USCI_A1 buffer
            __data16_write_addr((unsigned short) &DMA0SA, (unsigned long) &UCA1RXBUF);

            // Setup the destination address of the RX buffer
            __data16_write_addr((unsigned short) &DMA0DA, (unsigned long) RX_DMA_Buffer);

            // Set transfer size for case 0
            DMA0SZ = BMU_ANAL_HK_BUFFER_SIZE;

            // Set the trigger source to USCI_A1 RX
            DMACTL0 = DMA0TSEL__UCA1RXIFG;
            break;

        case DMA1:
            // Close DMA1 channel
            DMA1CTL &= ~DMAEN;

            // Setup DMA channel 1 for UART RX with different buffer size or settings
            // Repeated single transfer | Source address fixed | Destination Address Incremented ...
            //  | Enable DMA | Source byte transfer | Destination byte transfer
            DMA1CTL |= DMADT_4 | DMASRCINCR_0 | DMADSTINCR_3 | DMAIE | DMADSTBYTE | DMASRCBYTE;

            // Setup the source address of the USCI_A1 buffer
            __data16_write_addr((unsigned short) &DMA1SA, (unsigned long) &UCA1RXBUF);

            // Setup the destination address of the RX buffer
            __data16_write_addr((unsigned short) &DMA1DA, (unsigned long) RX_DMA_Buffer1);

            // Set transfer size for case 1
            DMA1SZ = BMU_SOH_STATUS_BUFFER_SIZE;

            // Set the trigger source to USCI_A1 RX
            DMACTL0 |= DMA1TSEL__UCA1RXIFG;
            break;

        default:
            // Handle invalid DMA case
            break;
    }
}


void start_DMA(dma_t dma_channel) {
    switch (dma_channel) {
        case DMA0:
            // Enable DMA transfer
            DMA0CTL |= DMAEN;
            break;
        case DMA1:
            // Enable DMA transfer
            DMA1CTL |= DMAEN;
            break;
    }
}

void stop_DMA(dma_t dma_channel) {
    switch (dma_channel) {
        case DMA0:
            // Enable DMA transfer
            DMA0CTL &= ~DMAEN;
            break;
        case DMA1:
            // Enable DMA transfer
            DMA1CTL &= ~DMAEN;
            break;
    }
}

void set_DMA_transfer_size(uint16_t size){
    // Disable DMA channel
    DMA0CTL &= ~DMAEN;

    // Set transfer size
    DMA0SZ = size;

    // Enable DMA channel
    DMA0CTL |= DMAEN;
}

#if (DISPLAY_DEBUG_INFO == 1)
uart_result_t uart_send_str(const char *str, size_t max_length)
{
    int status = FAIL;

    if (str != NULL) {
        status = SUCCESS;
        if (max_length == 0) {
            while (*str != '\0') {
                switch(CONSOLE_PORT)
                {
                    case A0_uart:
                        while(!(UCA0IFG & UCTXIFG));
                        UCA0TXBUF = *str;
                        if (*str == '\n') {
                            while(!(UCA0IFG & UCTXIFG));
                            UCA0TXBUF = '\r';
                        }
                        break;
                    case A1_uart:
                        while(!(UCA1IFG & UCTXIFG));
                        UCA1TXBUF = *str;
                        if (*str == '\n') {
                            while(!(UCA1IFG & UCTXIFG));
                            UCA1TXBUF = '\r';
                        }
                        break;
                    case A2_uart:
                        while(!(UCA2IFG & UCTXIFG));
                        UCA2TXBUF = *str;
                        if (*str == '\n') {
                            while(!(UCA2IFG & UCTXIFG));
                            UCA2TXBUF = '\r';
                        }
                        break;
                    case A3_uart:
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
                switch(CONSOLE_PORT)
                {
                    case A0_uart:
                        while(!(UCA0IFG & UCTXIFG));
                        UCA0TXBUF = *str;
                        if (*str == '\n') {
                            while(!(UCA0IFG & UCTXIFG));
                            UCA0TXBUF = '\r';
                        }
                        break;
                    case A1_uart:
                        while(!(UCA1IFG & UCTXIFG));
                        UCA1TXBUF = *str;
                        if (*str == '\n') {
                            while(!(UCA1IFG & UCTXIFG));
                            UCA1TXBUF = '\r';
                        }
                        break;
                    case A2_uart:
                        while(!(UCA2IFG & UCTXIFG));
                        UCA2TXBUF = *str;
                        if (*str == '\n') {
                            while(!(UCA2IFG & UCTXIFG));
                            UCA2TXBUF = '\r';
                        }
                        break;
                    case A3_uart:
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
uart_result_t uart_send_str(const char *str, size_t max_length)
{
    return FAIL;
}
#endif
void uartTransmitData(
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
        case A0_uart:
            // Function defined in manufacterer's library
            EUSCI_A_UART_transmitData(EUSCI_A0_BASE, buf[i]);
            break;
        case A1_uart:
            // Function defined in manufacterer's library
            EUSCI_A_UART_transmitData(EUSCI_A1_BASE, buf[i]);
            break;
        case A2_uart:
            // Function defined in manufacterer's library
            EUSCI_A_UART_transmitData(EUSCI_A2_BASE, buf[i]);
            break;
        case A3_uart:
            // Function defined in manufacterer's library
            EUSCI_A_UART_transmitData(EUSCI_A3_BASE, buf[i]);
            break;
        default:
            break;
        }
    }
}
