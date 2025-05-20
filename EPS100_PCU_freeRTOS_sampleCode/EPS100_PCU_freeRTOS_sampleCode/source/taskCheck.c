/*
 * taskCheck.c
 *
 *  Created on: Oct 18, 2023
 *      Author: bensh
 */

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <taskCheck.h>
#include "source/printk.h"

// ****************************************************************************
// List of Functions
// ****************************************************************************
QueueHandle_t obcUartQueue;

#pragma PERSISTENT( byte )
uint8_t byte = 0;

//#pragma PERSISTENT( obcUartByteCtrl )
uint8_t obcUartByteCtrl = LENGTH_BYTE;
//#pragma PERSISTENT( obcUartLenCtrl )
uint8_t obcUartLenCtrl = 0;
//#pragma PERSISTENT( obcUartPcktChecksum )
uint8_t obcUartPcktChecksum = 0;
//#pragma PERSISTENT( obcUartDataIndex )
uint8_t obcUartDataIndex = 0;

//#pragma PERSISTENT( packetBuffer )
cmdPacket_t packetBuffer = {0x00};

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
uint8_t exeCmd(uint8_t opCode)
{
    switch (opCode)
    {
        case RST:  // OpCode = 0xA1 //  Reset boards cmd = {0x01, 0xA1, 0xA0}
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xA1 received.\n");
            #endif
            resetCmd();
            break;
        case CLEAR_HK:  // OpCode = 0xB0  // Clear HK cmd = {0x01, 0xB0, 0xB1)
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xB0 received.\n");
            #endif
            clearHkData();
            break;
        case RESTORE_CONFIG:  // OpCode = 0xB1  // Clear HK cmd = {0x01, 0xB1, 0xB0)
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xB1 received.\n");
            #endif
            restoreConfig();
            break;
        case SET_INPUT_CHANNELS:  // OpCode = 0xC3  // Clear HK cmd = {0x01, 0xB1, 0xB0)
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xC3 received.\n");
            #endif
            setInputChannel();
            break;
        case SET_SOH_PERIOD:  // OpCode = 0xC3  // Clear HK cmd = {0x01, 0xB1, 0xB0)
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xD0 received.\n");
            #endif
            setSohPeriod();
            break;
        case SET_CHG_CONFIG:  // OpCode = 0xD3  // Clear HK cmd = {0x01, 0xB1, 0xB0)
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xD3 received.\n");
            #endif
            setChgConfig();
            break;
        case GET_ANALOG_ADC:  // OpCode = 0xE0  //  Request ASOH cmd = {0x01, 0xE0, 0xE1}
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xE0 received.\n");
            #endif
            sendAnalogHkData();
            break;
        case GET_EPS_CONFIG:  // OpCode = 0xE2  //  Request ASOH cmd = {0x01, 0xE0, 0xE1}
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xE2 received.\n");
            #endif
            sendConfigData();
            break;
        case 0xF0:
            #if DISPLAY_DEBUG_INFO == 1
                printk("SOH packet 0xF0 received.\n");
            #endif
            soh_response_pcu();
            break;
        case 0xF1:
            #if DISPLAY_DEBUG_INFO == 1
                printk("SOH packet 0xF1 received.\n");
            #endif
            WatchdogControl();
        default:
            break;
    }
    return 0;
}

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
uint8_t checksumOperation(uint8_t checksumData, uint8_t byte, uint8_t checksumMode)
{
    switch (checksumMode) {
        case XOR_MODE:
            checksumData ^= byte;
            break;
        default:
            break;
    }
    return checksumData;
}

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
void cmdUartChecker(cmdPacket_t* cmdPacket, uint8_t received_byte)
{
    switch(obcUartByteCtrl)
    {
        case HEADER_1:
            if (received_byte == 0x5A) obcUartByteCtrl = HEADER_2;
            break;
        case HEADER_2:
            obcUartByteCtrl = (received_byte == 0xA5) ? LENGTH_BYTE : HEADER_1;
            break;
        case LENGTH_BYTE:
            if (received_byte == 0x00) {
                break;
            }
//            if (received_byte >= 0x10) {
//                #if DISPLAY_DEBUG_INFO == 1
//                    printk("Invalid packet length > 16\n");
//                #endif
//                break;
//            }
            //printk("len\n");
            cmdPacket->packetLen = received_byte;
            obcUartLenCtrl = received_byte;
            obcUartByteCtrl = DATA_BYTE;
            obcUartPcktChecksum = checksumOperation(obcUartPcktChecksum, received_byte, XOR_MODE);
            break;
        case DATA_BYTE:
            //printk("data\n");
            cmdPacket->data[obcUartDataIndex++] = received_byte;
            obcUartPcktChecksum = checksumOperation(obcUartPcktChecksum, received_byte, XOR_MODE);
            obcUartLenCtrl--;
            if (obcUartLenCtrl == 0) {
                obcUartByteCtrl = CHECKSUM_BYTE;
            }
            break;
        case CHECKSUM_BYTE:
            //printk("check\n");
            cmdPacket->checksum = received_byte;
            if (obcUartPcktChecksum == cmdPacket->checksum) {
                //uartTransmitData(CN48_A3_uart, (uint8_t*)cmdPacket, sizeof(cmdPacket_t));
                exeCmd(cmdPacket->data[0]);
            }
            obcUartByteCtrl = HEADER_1;
            obcUartDataIndex = 0;
            obcUartLenCtrl = 0;
            cmdPacket->checksum = 0x00;
            obcUartPcktChecksum = 0x00;
            break;
        default:
            obcUartByteCtrl = HEADER_1;
            obcUartDataIndex = 0;
            obcUartLenCtrl = 0;
            cmdPacket->checksum = 0x00;
            obcUartPcktChecksum = 0x00;
            break;
    }
}


// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
void initPacketBuffer(cmdPacket_t* packetBuffer)
{
    memset(&packetBuffer, 0x00, sizeof(cmdPacket_t));
}

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
void taskCmdCheck(void *pvParameters)
{
    obcUartQueue = xQueueCreate(64, sizeof(uint8_t));
    //configASSERT(obcUartQueue != NULL);

    //initPacketBuffer(&packetBuffer);
    memset(&packetBuffer, 0x00, sizeof(cmdPacket_t));

    byte = 0;
    obcUartByteCtrl = HEADER_1;
    obcUartLenCtrl = 0;
    obcUartPcktChecksum = 0;
    obcUartDataIndex = 0;

    uint8_t received_byte = 0;

    #if DISPLAY_DEBUG_INFO == 1
        char hex[5];
    #endif

    while(1){
        if(xQueueReceive( obcUartQueue, &received_byte, ( TickType_t ) portMAX_DELAY ) == pdTRUE) {
            #if DISPLAY_DEBUG_INFO == 1
                uint8_to_hex_string(received_byte,hex); printk(hex); printk(" ");
            #endif
            cmdUartChecker(&packetBuffer, received_byte);
        }
    }

    vTaskDelete(0);
}

//******************************************************************************
// UART A3 Interrupt ***********************************************************
//******************************************************************************
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector=USCI_A3_VECTOR
__interrupt
#elif defined(__GNUC__)
__attribute__((interrupt(USCI_A3_VECTOR)))
#endif
void USCI_A3_ISR(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    switch(__even_in_range(UCA3IV,USCI_UART_UCTXCPTIFG)) {
        case USCI_NONE:
            break;
        case USCI_UART_UCRXIFG:
            while(!(UCA3IFG & UCTXIFG));
            //UCA3TXBUF = UCA3RXBUF;
            byte = UCA3RXBUF;
            xQueueSendFromISR( obcUartQueue, &byte, &xHigherPriorityTaskWoken );
            break;
        case USCI_UART_UCTXIFG:
            break;
        case USCI_UART_UCSTTIFG:
            break;
        case USCI_UART_UCTXCPTIFG:
            break;
    }
    portYIELD_FROM_ISR( xHigherPriorityTaskWoken );
}
