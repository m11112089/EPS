/**
 * ************************************************************************
 * 
 * @file taskPcu.c
 * @brief This file contains the implementation of the interrupt service 
 *  routine (ISR) for the PDU-PCU UART communication.
 * @details For the use of functions, please also see taskPcu.h.
 * @author bensh / Wayne Lee
 * @date 2024-08-16 (Created: 2023-12-04)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


// List of Includes
#include "source/taskPcu.h"


// List of Variables
#pragma PERSISTENT( pcuByte )
uint8_t pcuByte = 0;

#pragma PERSISTENT( pcuUartByteCtrl )
uint8_t pcuUartByteCtrl = LENGTH_BYTE;
#pragma PERSISTENT( pcuUartLenCtrl )
uint8_t pcuUartLenCtrl = 0;
#pragma PERSISTENT( pcuUartPcktChecksum )
uint8_t pcuUartPcktChecksum = 0x00;
#pragma PERSISTENT( pcuUartDataIndex )
uint8_t pcuUartDataIndex = 0;

#pragma PERSISTENT( pcuPacketBuffer )
pcuPacket_t pcuPacketBuffer = {0x00};

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
/*void initPcuUartComm(void) {
    pcuByte = 0;
    pcuUartByteCtrl = LENGTH_BYTE;
    pcuUartLenCtrl = 0;
    pcuUartPcktChecksum = 0x00;
    pcuUartDataIndex = 0;
    initPcuPacket(&pcuPacketBuffer);
}*/


void initPcuPacket(pcuPacket_t* pcuPacket) {
    memset(&pcuPacket, 0x00, sizeof(pcuPacket_t));
}

/*
// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
int pcuUartGetByte(uint8_t *pcuByte)
{
    if(xQueueReceive( pcuUartQueue, &pcuByte, ( TickType_t ) portMAX_DELAY ) == pdTRUE)
        return SUCCESS;
    else
        return FAIL;
}

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
void pcuUartChecker(cmdPacket_t* cmdPacket, uint8_t pcuByte)
{
    switch(pcuUartByteCtrl)
    {
        case LENGTH_BYTE:
            //printk("len\n");
            cmdPacket->packetLen = pcuByte;
            pcuUartLenCtrl = pcuByte;
            pcuUartByteCtrl = DATA_BYTE;
            pcuUartPcktChecksum = checksumOperation(pcuUartPcktChecksum, pcuByte, XOR_MODE);
            break;
        case DATA_BYTE:
            //printk("data\n");
            cmdPacket->data[pcuUartDataIndex++] = pcuByte;
            pcuUartPcktChecksum = checksumOperation(pcuUartPcktChecksum, pcuByte, XOR_MODE);
            pcuUartLenCtrl--;
            if (pcuUartLenCtrl == 0) {
                pcuUartByteCtrl = CHECKSUM_BYTE;
            }
            break;
        case CHECKSUM_BYTE:
            //printk("check\n");
            cmdPacket->checksum = pcuByte;
            wait_ms(100);
            uartTransmitData(CN41_A2_uart, (uint8_t*)cmdPacket->checksum, sizeof(cmdPacket->checksum));
            if (pcuUartPcktChecksum == cmdPacket->checksum) {
                //uartTransmitData(CN59_A3_uart, (uint8_t*)pcuPacket, sizeof(pcuPacket_t));
                pcuSoh();
            }
            pcuUartByteCtrl = LENGTH_BYTE;
            pcuUartDataIndex = 0;
            pcuUartLenCtrl = 0;
            cmdPacket->checksum = 0x00;
            pcuUartPcktChecksum = 0x00;
            break;
        default:
            break;
    }
}

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
void taskPcuCheck(void *pvParameters)
{
    pcuUartQueue = xQueueCreate(128, sizeof(uint8_t));
    configASSERT(pcuUartQueue != NULL);

    memset(&pcuPacketBuffer, 0x00, sizeof(cmdPacket_t));

    while(1)
    {
        if( pcuUartGetByte(&pcuByte) == SUCCESS)
        {
            pcuUartChecker(&pcuPacketBuffer, pcuByte);
        }
        vTaskDelay(5);
    }

    vTaskDelete(0);
}

//******************************************************************************
// UART A2 Interrupt - This port is used to interface with PCU *****************
//******************************************************************************
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector=USCI_A2_VECTOR
__interrupt
#elif defined(__GNUC__)
__attribute__((interrupt(USCI_A2_VECTOR)))
#endif
void USCI_A2_ISR(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    switch(__even_in_range(UCA2IV,USCI_UART_UCTXCPTIFG)) {
        case USCI_NONE:
            break;
        case USCI_UART_UCRXIFG:
            while(!(UCA2IFG & UCTXIFG));
            UCA2TXBUF = UCA2RXBUF;
            pcuByte = UCA2RXBUF;
            xQueueSendFromISR( pcuUartQueue, &pcuByte, &xHigherPriorityTaskWoken );
            UCA2TXBUF = UCA2RXBUF;
            break;
        case USCI_UART_UCTXIFG:
            break;
        case USCI_UART_UCSTTIFG:
            break;
        case USCI_UART_UCTXCPTIFG:
            break;
    }
    portYIELD_FROM_ISR( xHigherPriorityTaskWoken );
}*/

// Interrupt Service Routine (PCU UART)
/**
 * ************************************************************************
 * @brief Interrupt Service Routine for handling UART communication via 
 *  USCI_A2.
 * @details 
 * @author bensh
 * @date 2023-12-04
 * 
 * ************************************************************************
 * 
 * @todo Complete the implementation and documentation of the ISR.
 * 
 * ************************************************************************
 */
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector=USCI_A2_VECTOR
__interrupt 
#elif defined(__GNUC__)
__attribute__((interrupt(USCI_A2_VECTOR))) 
#else
#error Compiler does not support!
#endif
void USCI_A2_ISR(void)
{   
    /* Using __even_in_range is an optimization typically employed to help 
     * the compiler optimize the generation of conditional branches. This 
     * macro informs the compiler that the interrupt vector value will 
     * always fall within a specified range and will be an even number. */
    switch(__even_in_range(UCA2IV,USCI_UART_UCTXCPTIFG)) {
        case USCI_NONE:
            break;
        case USCI_UART_UCRXIFG: // USCI Receive Interrupt Flag
            while(!(UCA2IFG & UCTXIFG));
            pcuByte = UCA2RXBUF;
            //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, pcuByte);
            switch(pcuUartByteCtrl)
            {
                case LENGTH_BYTE:
                    //printk("len\n");
                    pcuPacketBuffer.packetLen = pcuByte;
                    pcuUartLenCtrl = pcuByte;
                    pcuUartByteCtrl = DATA_BYTE;
                    pcuUartPcktChecksum = checksumOperation(pcuUartPcktChecksum, pcuByte, XOR_MODE);
                    //UCA2TXBUF = pcuUartLenCtrl;
                    //UCA2TXBUF = pcuUartPcktChecksum;
                    break;
                case DATA_BYTE:
                    //printk("data\n");
                    pcuPacketBuffer.data[pcuUartDataIndex++] = pcuByte;
                    pcuUartPcktChecksum = checksumOperation(pcuUartPcktChecksum, pcuByte, XOR_MODE);
                    pcuUartLenCtrl--;
                    if (pcuUartLenCtrl == 0) {
                        pcuUartByteCtrl = CHECKSUM_BYTE;
                    }

                    break;
                case CHECKSUM_BYTE:
                    //printk("check\n");
                    pcuPacketBuffer.checksum = pcuByte;
                    if (pcuUartPcktChecksum == pcuPacketBuffer.checksum) {
                        //uartTransmitData(CN59_A3_uart, (uint8_t*)&pcuPacketBuffer, sizeof(pcuPacket_t));
                        switch(pcuPacketBuffer.data[0])
                        {
                            case GET_ANALOG_ADC:
                                memcpy(&analogHkDataPckt.spx_voltage_Msb, &pcuPacketBuffer.data[1], 24);
                                memcpy(&analogHkDataPckt.pcuPcbTemp_Msb, &pcuPacketBuffer.data[25], 2);
                            case GET_DIGITAL_HK:
                                break;
                            case GET_EPS_CONFIG:
                                memcpy(&pduConfig.input_Channels_Msb, &pcuPacketBuffer.data[1], 4);
                                #if (DISPLAY_DEBUG_INFO == 1)
                                    printk("\n EPS Config for PCU: ");
                                    char hex[5];
                                    int i;
                                    for (i=1; i < 5; i++) {
                                        uint8_to_hex_string(pcuPacketBuffer.data[i], hex);printk(hex);printk(" ");
                                    }
                                #endif
                                break;
                            default:
                                break;
                        }
                    }
                    //initPcuPacket(&pcuPacketBuffer);
                    pcuUartByteCtrl = LENGTH_BYTE;
                    pcuUartDataIndex = 0;
                    pcuUartLenCtrl = 0;
                    pcuPacketBuffer.checksum = 0x00;
                    pcuUartPcktChecksum = 0x00;
                    break;
                default:
                    pcuUartByteCtrl = LENGTH_BYTE;
                    pcuUartDataIndex = 0;
                    pcuUartLenCtrl = 0;
                    pcuPacketBuffer.checksum = 0x00;
                    pcuUartPcktChecksum = 0x00;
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
