/*
 * taskCheck.c
 *
 *  Created on: Oct 18, 2023
 *      Author: bensh
 */

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include "source/taskCheck.h"
#include "source/global.h"
#include "source/printk.h"

// ****************************************************************************
// List of Variables
// ****************************************************************************

//  # FreeRTOS Queue Handler #  //
QueueHandle_t obcUartQueue;
SemaphoreHandle_t sem_e0 = NULL;
SemaphoreHandle_t sem_e1 = NULL;

//  # Variables stored in FRAM #  //
//#pragma PERSISTENT( byte )
uint8_t byte = 0;
//#pragma PERSISTENT( obcUartByteCtrl )
uint8_t obcUartByteCtrl = HEADER_1;
//#pragma PERSISTENT( obcUartLenCtrl )
uint8_t obcUartLenCtrl = 0;
//#pragma PERSISTENT( obcUartPcktChecksum )
uint8_t obcUartPcktChecksum = 0x00;
//#pragma PERSISTENT( obcUartDataIndex )
uint8_t obcUartDataIndex = 0;
//#pragma PERSISTENT( packetBuffer )
cmdPacket_t packetBuffer = {0x00};

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
uint8_t exeCmd(uint8_t opCode) {
    switch (opCode) {
        case RST:
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xA1 received.\n");
            #endif
            resetCmd();
            break;
        case CLEAR_HK:
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xB0 received.\n");
            #endif
            clearHkCmd();
            break;
        case RESTORE_DEFAULT_CONFIG:
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xB1 received.\n");
            #endif
            restoreConfigCmd();
            break;
        case SET_BAT_HEATER:
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xC1 received.\n");
            #endif
            setHeaterCmd();
            break;
        case SET_SOH_PERIOD:
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xD0 received.\n");
            #endif
            setSohPeriod();
            break;
        case SET_BAT_HEATER_CONFIG:
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xD1 received.\n");
            #endif
            setHeaterConfig();
            break;
        case SET_OPERATIONAL_MODE:
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xD2 received.\n");
            #endif
            setOperationalMode();
            break;
        case SET_CHG_CONFIG:
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xD3 received.\n");
            #endif
            setChargingConfig();
            break;
        case GET_ANALOG_ADC:
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xE0 received.\n");
            #endif
            getAdcData();
            #if DISPLAY_DEBUG_INFO == 1
                debug_print_analog_housekeeping();
            #endif
            break;
        case GET_DIGITAL_HK:
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xE1 received.\n");
            #endif
            getDigitalHkdata();
            #if DISPLAY_DEBUG_INFO == 1
                debug_print_digital_housekeeping();
            #endif
            break;
        case GET_EPS_CONFIG:
            #if DISPLAY_DEBUG_INFO == 1
                printk("Command 0xE2 received.\n");
            #endif
            getConfigData();
            break;
        case 0xF0:
            #if DISPLAY_DEBUG_INFO == 1
                printk("SOH packet 0xF0 received.\n");
            #endif
            soh_response_bmu();
            break;
        default:
            break;
    }
    return 0;
}



// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
bool cmdUartChecker(cmdPacket_t* cmdPacket, uint8_t received_byte)
{
//    if ((obcUartByteCtrl == 0) || (obcUartByteCtrl >= 0x04)) {
//        obcUartByteCtrl = HEADER_1;
//    }
    switch(obcUartByteCtrl)
    {
        case HEADER_1:
            if (received_byte == 0x5A) obcUartByteCtrl = HEADER_2;
            break;
        case HEADER_2:
            obcUartByteCtrl = (received_byte == 0xA5) ? LENGTH_BYTE : HEADER_1;
            break;
        case LENGTH_BYTE:
//            if (received_byte == 0x00) {
//                break;
//            } /*
//            if (received_byte >= 0x3F) {
//                break;
//            }*/
            cmdPacket->packetLen = received_byte;
            obcUartLenCtrl = received_byte;
            obcUartByteCtrl = DATA_BYTE;
            obcUartPcktChecksum = checksumOperation(obcUartPcktChecksum, received_byte, XOR_MODE);
            received_byte = 0x00;
            break;
        case DATA_BYTE:
            cmdPacket->data[obcUartDataIndex++] = received_byte;
            obcUartPcktChecksum = checksumOperation(obcUartPcktChecksum, received_byte, XOR_MODE);
            obcUartLenCtrl--;
            if (obcUartLenCtrl == 0) {
                obcUartByteCtrl = CHECKSUM_BYTE;
            }
            received_byte = 0x00;
            break;
        case CHECKSUM_BYTE:
            cmdPacket->checksum = received_byte;
            if (obcUartPcktChecksum == cmdPacket->checksum) {
                exeCmd(cmdPacket->data[0]);
            }
            obcUartByteCtrl = HEADER_1;
            obcUartDataIndex = 0;
            obcUartLenCtrl = 0;
            cmdPacket->checksum = 0x00;
            obcUartPcktChecksum = 0x00;
            received_byte = 0x00;
            break;
        default:
            obcUartByteCtrl = HEADER_1;
            obcUartDataIndex = 0;
            obcUartLenCtrl = 0;
            cmdPacket->checksum = 0x00;
            obcUartPcktChecksum = 0x00;
            received_byte = 0x00;
            break;
    }
    return SUCCESSFUL;
}

void initPacketBuffer(cmdPacket_t* packetBuffer) {
    memset(&packetBuffer, 0x00, sizeof(cmdPacket_t));
}

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
void taskCmdCheck(void *pvParameters)
{
    // obcUartQueue = xQueueCreate(128, sizeof(uint8_t));
    //configASSERT(obcUartQueue != NULL);

    //initPacketBuffer(&packetBuffer);
    memset(&packetBuffer, 0x00, sizeof(cmdPacket_t));

    sem_e0 = xSemaphoreCreateCounting(21, 0);
    sem_e1 = xSemaphoreCreateCounting(6, 0);

    obcUartByteCtrl = HEADER_1;
    obcUartLenCtrl = 0;
    obcUartPcktChecksum = 0x00;
    obcUartDataIndex = 0;

    uint8_t received_byte = 0;

    #if DISPLAY_DEBUG_INFO == 1
        char hex[5];
    #endif

    while(1){
        if(xQueueReceive( obcUartQueue, &received_byte, ( TickType_t ) portMAX_DELAY ) == pdTRUE) {
            #if DISPLAY_DEBUG_INFO == 1
                printk("0x%02x ", received_byte);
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
