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
// List of Functions
// ****************************************************************************
QueueHandle_t obcUartQueue;

#pragma PERSISTENT( byte )
uint8_t byte = 0;

#pragma PERSISTENT( obcUartByteCtrl )
uint8_t obcUartByteCtrl = LENGTH_BYTE;
#pragma PERSISTENT( obcUartLenCtrl )
uint8_t obcUartLenCtrl = 0;
#pragma PERSISTENT( obcUartPcktChecksum )
uint8_t obcUartPcktChecksum = 0;
#pragma PERSISTENT( obcUartDataIndex )
uint8_t obcUartDataIndex = 0;

#pragma PERSISTENT( packetBuffer )
cmdPacket_t packetBuffer = {0x00};

// ****************************************************************************
// See taskCheck.h for details of how to use this function.
// ****************************************************************************
int exeCmd(uint8_t opCode) {
    bool result = FAILED;

    switch (opCode) {
        case SET_INPUT_CHANNELS:
            //  To disable all input channels cmd = {0x02, 0x73, 0x07, 0x76}
            //  To enable all input channels cmd = {0x02, 0x73, 0x00, 0x71}
            setInputChannelConfig();
            result = SUCCESSFUL;
            break;
        case SET_POWER_PATH:
            //  Switch to panels and disable all outputs cmd = {0x02, 0x75, 0x07, 0x70}
            //  Switch to batteries and enable all outputs cmd = {0x02, 0x75, 0x00, 0x77}
            //  Switch to panel and enable all outputs cmd = {0x02, 0x75, 0x01, 0x76}
            //  Switch to batteries and disable all outputs cmd = {0x02, 0x75, 0x06, 0x71}
            setPowerPathConfig();
            result = SUCCESSFUL;
            break;
        case RST:
            //  Reset boards cmd = {0x01, 0xA1, 0xA0}
            resetCmd();
            result = SUCCESSFUL;
            break;
        case RST_DEVICES:
            //  Reset devices cmd = {0x02, 0xA2, 0x40, 0xE0}
            reInitDevicesCmd();
            result = SUCCESSFUL;
            break;
        case RST_COUNTERS:
            //  Reset stat cmd = {0x01, 0xB0, 0xB1}
            resetStatistics();
            result = SUCCESSFUL;
            break;
        case SET_ALL_MPPT_CHANNELS:
            //  DIS MPPT channels cmd = {0x02, 0xC1, 0x00, 0xC3}
            //  EN MPPT channels cmd = {0x02, 0xC1, 0x04, 0xC7}
            setMpptConfig();
            result = SUCCESSFUL;
            break;
        case GET_ANALOG_ADC:
            //  Request ASOH cmd = {0x01, 0xE0, 0xE1}
            sendAnalogHkData();
            result = SUCCESSFUL;
            break;
        case GET_DIGITAL_HOUSEKEEPING:
            //  Request DSOH cmd = {0x01, 0xE1, 0xE0}
            sendDigitalHkdata();
            result = SUCCESSFUL;
            break;
        default:
            result = FAILED;
            break;
    }
    return result;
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
void cmdUartChecker(cmdPacket_t* cmdPacket, uint8_t byte)
{
    switch(obcUartByteCtrl)
    {
        case LENGTH_BYTE:
            if (byte == 0x00) {
                break;
            }
            if (byte >= 0x04) {
                break;
            }
            //printk("len\n");
            cmdPacket->packetLen = byte;
            obcUartLenCtrl = byte;
            obcUartByteCtrl = DATA_BYTE;
            obcUartPcktChecksum = checksumOperation(obcUartPcktChecksum, byte, XOR_MODE);
            break;
        case DATA_BYTE:
            //printk("data\n");
            cmdPacket->data[obcUartDataIndex++] = byte;
            obcUartPcktChecksum = checksumOperation(obcUartPcktChecksum, byte, XOR_MODE);
            obcUartLenCtrl--;
            if (obcUartLenCtrl == 0) {
                obcUartByteCtrl = CHECKSUM_BYTE;
            }
            break;
        case CHECKSUM_BYTE:
            //printk("check\n");
            cmdPacket->checksum = byte;
            if (obcUartPcktChecksum == cmdPacket->checksum) {
                //uartTransmitData(CN48_A3_uart, (uint8_t*)cmdPacket, sizeof(cmdPacket_t));
                exeCmd(cmdPacket->data[0]);
            }
            obcUartByteCtrl = LENGTH_BYTE;
            obcUartDataIndex = 0;
            obcUartLenCtrl = 0;
            cmdPacket->checksum = 0x00;
            obcUartPcktChecksum = 0x00;
            break;
        default:
            obcUartByteCtrl = LENGTH_BYTE;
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
int cmdUartGetByte(uint8_t *byte)
{
    if(xQueueReceive( obcUartQueue, &byte, ( TickType_t ) portMAX_DELAY ) == pdTRUE) {
        return SUCCESS;
    } else {
        return FAIL;
    }
}

void initPacketBuffer(cmdPacket_t* packetBuffer) {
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
    obcUartByteCtrl = LENGTH_BYTE;
    obcUartLenCtrl = 0;
    obcUartPcktChecksum = 0;
    obcUartDataIndex = 0;

    while(1)
    {
        if( cmdUartGetByte(&byte) == SUCCESS)
        {
            cmdUartChecker(&packetBuffer, byte);
        }
        vTaskDelay(5);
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
