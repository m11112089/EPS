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

// ****************************************************************************
// List of Variables
// ****************************************************************************

//  # FreeRTOS Queue Handler #  //
QueueHandle_t obcUartQueue;

//  # Variables stored in FRAM #  //
#pragma PERSISTENT( byte )
uint8_t byte = 0;
#pragma PERSISTENT( obcUartByteCtrl )
uint8_t obcUartByteCtrl = LENGTH_BYTE;
#pragma PERSISTENT( obcUartLenCtrl )
uint8_t obcUartLenCtrl = 0;
#pragma PERSISTENT( obcUartPcktChecksum )
uint8_t obcUartPcktChecksum = 0x00;
#pragma PERSISTENT( obcUartDataIndex )
uint8_t obcUartDataIndex = 0;
#pragma PERSISTENT( packetBuffer )
cmdPacket_t packetBuffer = {0x00};

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
uint8_t exeCmd(uint8_t opCode) {
    switch (opCode) {
        case RST:
            resetCmd();
            break;
        case CLEAR_HK:
            clearHkCmd();
            break;
        case RESTORE_DEFAULT_CONFIG:
            restoreConfigCmd();
            break;
        case SET_BAT_HEATER:
            setHeaterCmd();
            break;
        case SET_SOH_PERIOD:
            setSohPeriod();
            break;
        case SET_BAT_HEATER_CONFIG:
            setHeaterConfig();
            break;
        case SET_OPERATIONAL_MODE:
            setOperationalMode();
            break;
        case SET_CHG_CONFIG:
            setChargingConfig();
            break;
        case GET_ANALOG_ADC:
            getAdcData();
            break;
        case GET_DIGITAL_HK:
            getDigitalHkdata();
            break;
        case GET_EPS_CONFIG:
            getConfigData();
            break;
        default:
            break;
    }
    return 0;
}

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
int cmdUartGetByte(uint8_t *byte)
{
    if(xQueueReceive( obcUartQueue, &byte, ( TickType_t ) portMAX_DELAY ) == pdTRUE) {
        return SUCCESSFUL;
    } else {
        return FAILED;
    }
}

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
bool cmdUartChecker(cmdPacket_t* cmdPacket, uint8_t byte)
{
    if ((obcUartByteCtrl == 0) || (obcUartByteCtrl >= 0x04)) {
        obcUartByteCtrl = LENGTH_BYTE;
    }
    switch(obcUartByteCtrl)
    {
        case LENGTH_BYTE:
            if (byte == 0x00) {
                break;
            } /*
            if (byte >= 0x3F) {
                break;
            }*/
            cmdPacket->packetLen = byte;
            obcUartLenCtrl = byte;
            obcUartByteCtrl = DATA_BYTE;
            obcUartPcktChecksum = checksumOperation(obcUartPcktChecksum, byte, XOR_MODE);
            byte = 0x00;
            break;
        case DATA_BYTE:
            cmdPacket->data[obcUartDataIndex++] = byte;
            obcUartPcktChecksum = checksumOperation(obcUartPcktChecksum, byte, XOR_MODE);
            obcUartLenCtrl--;
            if (obcUartLenCtrl == 0) {
                obcUartByteCtrl = CHECKSUM_BYTE;
            }
            byte = 0x00;
            break;
        case CHECKSUM_BYTE:
            cmdPacket->checksum = byte;
            if (obcUartPcktChecksum == cmdPacket->checksum) {
                exeCmd(cmdPacket->data[0]);
            }
            obcUartByteCtrl = LENGTH_BYTE;
            obcUartDataIndex = 0;
            obcUartLenCtrl = 0;
            cmdPacket->checksum = 0x00;
            obcUartPcktChecksum = 0x00;
            byte = 0x00;
            break;
        default:
            obcUartByteCtrl = LENGTH_BYTE;
            obcUartDataIndex = 0;
            obcUartLenCtrl = 0;
            cmdPacket->checksum = 0x00;
            obcUartPcktChecksum = 0x00;
            byte = 0x00;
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
    obcUartQueue = xQueueCreate(128, sizeof(uint8_t));
    //configASSERT(obcUartQueue != NULL);

    //initPacketBuffer(&packetBuffer);
    memset(&packetBuffer, 0x00, sizeof(cmdPacket_t));

    byte = 0;
    obcUartByteCtrl = LENGTH_BYTE;
    obcUartLenCtrl = 0;
    obcUartPcktChecksum = 0x00;
    obcUartDataIndex = 0;

    while(1)
    {
        if( cmdUartGetByte(&byte) == SUCCESSFUL)
        {
            cmdUartChecker(&packetBuffer, byte);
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
