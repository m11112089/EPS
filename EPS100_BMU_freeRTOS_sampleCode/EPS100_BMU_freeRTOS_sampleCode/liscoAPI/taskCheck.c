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
bool exeCmd(uint8_t opCode) {
    bool result = FAILED;

    switch (opCode) {
        case SET_HEATER_AUTO:               // Send CMD to BMU
            setHeaterConfig();
            result = SUCCESSFUL;
            break;
        case SET_BAT_VOLTAGE_THRESHOLD:     // Send CMD to BMU
            setBatVoltageThreshold();
            result = SUCCESSFUL;
            break;
        case RST:                           // Send CMD to PCU&BMU
            resetCmd();
            result = SUCCESSFUL;
            break;
        case RST_DEVICES:                   // Send CMD to PCU&BMU
            reInitDevicesCmd();
            result = SUCCESSFUL;
            break;
        case RST_COUNTERS:                  // Send CMD to PCU&BMU
            resetStatistics();
            result = SUCCESSFUL;
            break;
        case SET_ALL_MPPT_CHANNELS:         // Send CMD to PCU
            setMpptConfig();
            result = SUCCESSFUL;
            /*if (bit = data[0] & (1 << 0) == 1) {
                // EN/DIS 3V3 SW1 (CN30, 48)
            }
            if (bit = data[0] & (1 << 1) == 1) {
                // EN/DIS 3V3 SW2 (CN30, 50)
            }
            if (bit = data[0] & (1 << 2) == 1) {
                // EN/DIS 3V3 SW3 (CN30, 52)
            }
            if (bit = data[0] & (1 << 3) == 1) {
                // EN/DIS 3V3 SW4 (CN37)
            }
            if (bit = data[0] & (1 << 4) == 1) {
                // EN/DIS 5V SW1 (CN30, 47)
            }
            if (bit = data[0] & (1 << 5) == 1) {
                // EN/DIS 5V SW2 (CN30, 49)
            }
            if (bit = data[0] & (1 << 6) == 1) {
                // EN/DIS 5V SW3 (CN30, 51)
            }
            if (bit = data[0] & (1 << 7) == 1) {
                // EN/DIS 5V SW4 (CN38)
            }
            if (bit = data[1] & (1 << 0) == 1) {
                // EN/DIS 12V SW1 (CN33)
            }
            if (bit = data[1] & (1 << 1) == 1) {
                // EN/DIS 12V SW2 (CN35)
            }*/
            break;
        case GET_ANALOG_ADC:                // Send CMD to PCU&BMU
            getAdcData();
            result = SUCCESSFUL;
            break;
        case GET_DIGITAL_HOUSEKEEPING:      // Send CMD to PCU&BMU
            sendDigitalHkdata();
            result = SUCCESSFUL;
            break;
        default:
            break;
    }
    return result;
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
            //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, byte);
            //printk("len\n");
            cmdPacket->packetLen = byte;
            obcUartLenCtrl = byte;
            obcUartByteCtrl = DATA_BYTE;
            obcUartPcktChecksum = checksumOperation(obcUartPcktChecksum, byte, XOR_MODE);
            byte = 0x00;
            break;
        case DATA_BYTE:
            //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, byte);
            //printk("data\n");
            cmdPacket->data[obcUartDataIndex++] = byte;
            obcUartPcktChecksum = checksumOperation(obcUartPcktChecksum, byte, XOR_MODE);
            obcUartLenCtrl--;
            if (obcUartLenCtrl == 0) {
                obcUartByteCtrl = CHECKSUM_BYTE;
            }
            byte = 0x00;
            break;
        case CHECKSUM_BYTE:
            //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, byte);
            //printk("check\n");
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
            byte = UCA3RXBUF;
            //UCA3TXBUF = UCA3RXBUF;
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
