/*
 * taskParse.c
 *
 *  Created on: Apr 2, 2024
 *      Author: bensh
 */

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <taskParse.h>

// ****************************************************************************
// List of Functions
// ****************************************************************************
QueueHandle_t i2cQueue;

#pragma PERSISTENT( i2c_Byte )
uint8_t i2c_Byte = 0;

uint8_t tmLength = 0;
uint8_t tmData[MAX_BUFFER_SIZE] = {0};

uint8_t obcI2cByte = 0;
uint8_t obcI2cByteCtrl = MST_LEN_BYTE;
uint8_t obcI2cLenCtrl = 0;
uint8_t obcI2cPcktChecksum = 0x00;
uint8_t obcI2cDataIndex = 0;
cmdPacket_t i2cCmdBuffer = {0x00};
uint8_t TM_LENGTH = 0;
uint8_t TM_DATA[MAX_BUFFER_SIZE] = {0};

uint8_t obcI2cTXByteCtr = 0;
uint8_t obcI2cTransmitIndex = 0;

// ****************************************************************************
// See taskParse.h for details of how to use this function.
// ****************************************************************************
uint8_t computeTmChecksum
(
     uint8_t* pcktData,
     uint8_t pcktLen
)
{
    uint8_t index = 0;
    uint8_t checksumResult = 0x00;

    for (index = 0; index < pcktLen - 1; index++) {
        checksumResult ^= pcktData[index];
    }

    return checksumResult;
}

// ****************************************************************************
// See taskParse.h for details of how to use this function.
// ****************************************************************************
void taskParse(void *pvParameters)
{
    i2cQueue = xQueueCreate(10, sizeof(uint8_t));
    configASSERT(i2cQueue != NULL);

    while(1)
    {
        if(xQueueReceive( i2cQueue, &i2c_Byte, ( TickType_t ) portMAX_DELAY ) == pdTRUE) {

            switch (i2c_Byte) {
                 case (SET_ALL_OUT_CHANNELS):
                     memcpy(&packetBuffer.data[1], &i2cCmdBuffer.data[1], 2);
                     //packetBuffer.data[1] = i2cCmdBuffer.data[1];
                     //packetBuffer.data[2] = i2cCmdBuffer.data[2];
                     setAllOutputCmd();
                     break;
                 case (GET_ANALOG_ADC):

                     getAdcData();

                     analogHkDataPckt.pcktLen = ANALOG_HK_PCKT_LEN;
                     analogHkDataPckt.cmdCode = GET_ANALOG_ADC;
                     analogHkDataPckt.checksum = computeTmChecksum((uint8_t*)&analogHkDataPckt, sizeof(analogHkData_t));

                     if ( xSohSem != NULL) {
                         if ( xSemaphoreTake( xSohSem, ( TickType_t )2500 == pdTRUE)) {
                             CopyArray((uint8_t*)&analogHkDataPckt, (uint8_t*)&TransmitBuffer, sizeof(analogHkData_t));
                             xSemaphoreGive( xSohSem);
                         }
                     }
                     break;
                 case (GET_DIGITAL_HK):

                     getDigitalHkdata();

                     digitalHkDataPckt.pcktLen = DIGITAL_HK_PCKT_LEN;
                     digitalHkDataPckt.cmdCode = GET_DIGITAL_HK;
                     digitalHkDataPckt.checksum = computeTmChecksum((uint8_t*)&digitalHkDataPckt, sizeof(digitalHkData_t));

                     if ( xSohSem != NULL) {
                         if ( xSemaphoreTake( xSohSem, ( TickType_t )2500 == pdTRUE)) {
                             CopyArray((uint8_t*)&digitalHkDataPckt, (uint8_t*)&TransmitBuffer, sizeof(analogHkData_t));
                             xSemaphoreGive( xSohSem);
                         }
                     }
                     break;
                 case (GET_EPS_CONFIG):

                     getConfigData();

                     pduConfig.pcktLen = CONFIG_DATA_PCKT_LEN;
                     pduConfig.cmdCode = GET_EPS_CONFIG;
                     pduConfig.checksum = computeTmChecksum((uint8_t*)&pduConfig, sizeof(configData_t));

                     if ( xSohSem != NULL) {
                        if ( xSemaphoreTake( xSohSem, ( TickType_t )2500 == pdTRUE)) {
                            CopyArray((uint8_t*)&pduConfig, (uint8_t*)&TransmitBuffer, sizeof(configData_t));
                            xSemaphoreGive( xSohSem);
                        }
                     }
                     break;
                 case (GET_EPS_VERSION):
                     epsVersion.pcktLen = EPS_VERSION_PCKT_LEN;
                     epsVersion.cmdCode = GET_EPS_VERSION;
                     epsVersion.checksum = computeTmChecksum((uint8_t*)&epsVersion, sizeof(epsVersion_t));

                     if ( xSohSem != NULL) {
                        if ( xSemaphoreTake( xSohSem, ( TickType_t )2500 == pdTRUE)) {
                            CopyArray((uint8_t*)&epsVersion, (uint8_t*)&TransmitBuffer, sizeof(epsVersion_t));
                            xSemaphoreGive( xSohSem);
                        }
                     }
                     break;
                 default:
                     break;
             }

        } else {
            vTaskDelay(50);
        }
    }

    vTaskDelete(0);
}

//******************************************************************************
// I2C Interrupt ***************************************************************
//******************************************************************************
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = EUSCI_B1_VECTOR
__interrupt void USCI_B1_ISR(void)
#elif defined(__GNUC__)
void __attribute__ ((interrupt(EUSCI_B1_VECTOR))) USCI_B1_ISR (void)
#else
#error Compiler not supported!
#endif
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    switch(__even_in_range(UCB1IV, USCI_I2C_UCBIT9IFG))
    {
        case USCI_NONE:          break;     // Vector 0: No interrupts
        case USCI_I2C_UCALIFG:   break;     // Vector 2: ALIFG
        case USCI_I2C_UCNACKIFG: break;     // Vector 4: NACKIFG
        case USCI_I2C_UCSTTIFG:  break;     // Vector 6: STTIFG :: Clear start condition int flag
        case USCI_I2C_UCSTPIFG:             // Vector 8: STPIFG :: Clear stop condition int flag
            UCB1IFG &= ~(UCTXIFG0);
            break;
        case USCI_I2C_UCRXIFG3:  break;     // Vector 10: RXIFG3
        case USCI_I2C_UCTXIFG3:  break;     // Vector 12: TXIFG3
        case USCI_I2C_UCRXIFG2:  break;     // Vector 14: RXIFG2
        case USCI_I2C_UCTXIFG2:  break;     // Vector 16: TXIFG2
        case USCI_I2C_UCRXIFG1:  break;     // Vector 18: RXIFG1
        case USCI_I2C_UCTXIFG1:  break;     // Vector 20: TXIFG1
        case USCI_I2C_UCRXIFG0:             // Vector 22: RXIFG0 :: Receiver0 int flag
            obcI2cByte = UCB1RXBUF;
            switch (obcI2cByteCtrl)
            {
                case (MST_LEN_BYTE):
                    if (obcI2cByte == 0x00) {
                        break;
                    }
                    //printk("len\n");
                    i2cCmdBuffer.packetLen = obcI2cByte;
                    obcI2cLenCtrl = obcI2cByte;
                    obcI2cByteCtrl = MST_DATA_BYTE;
                    obcI2cPcktChecksum = checksumOperation(obcI2cPcktChecksum, obcI2cByte, XOR_MODE);
                    break;
                case (MST_DATA_BYTE):
                    //printk("data\n");
                    i2cCmdBuffer.data[obcI2cDataIndex++] = obcI2cByte;
                    obcI2cPcktChecksum = checksumOperation(obcI2cPcktChecksum, obcI2cByte, XOR_MODE);
                    obcI2cLenCtrl--;
                    if (obcI2cLenCtrl == 0) {
                        obcI2cByteCtrl = MST_CHECK_BYTE;
                    }
                    break;
                case (MST_CHECK_BYTE):
                    //printk("check\n");
                    i2cCmdBuffer.checksum = obcI2cByte;
                    obcI2cPcktChecksum = checksumOperation(obcI2cPcktChecksum, obcI2cByte, XOR_MODE);
                    if (obcI2cPcktChecksum == i2cCmdBuffer.checksum) {
                        switch (i2cCmdBuffer.data[0]) {
                            case (SET_ALL_OUT_CHANNELS):
                                break;
                            case (GET_ANALOG_ADC):
                                TM_LENGTH = sizeof(analogHkData_t);
                                analogHkDataPckt.pcktLen = ANALOG_HK_PCKT_LEN;
                                analogHkDataPckt.cmdCode = GET_ANALOG_ADC;
                                //byte = GET_ANALOG_ADC;
                                break;
                            case (GET_DIGITAL_HK):
                                TM_LENGTH = sizeof(digitalHkData_t);
                                digitalHkDataPckt.pcktLen = DIGITAL_HK_PCKT_LEN;
                                digitalHkDataPckt.cmdCode = GET_DIGITAL_HK;
                                //byte = GET_DIGITAL_HK;
                                break;
                            case (GET_EPS_CONFIG):
                                TM_LENGTH = sizeof(configData_t);
                                pduConfig.pcktLen = CONFIG_DATA_PCKT_LEN;
                                pduConfig.cmdCode = GET_EPS_CONFIG;
                                //byte = GET_EPS_CONFIG;
                                break;
                            case (GET_EPS_VERSION):
                                TM_LENGTH = sizeof(epsVersion_t);
                                epsVersion.pcktLen = EPS_VERSION_PCKT_LEN;
                                epsVersion.cmdCode = GET_EPS_VERSION;
                                //byte = GET_EPS_VERSION;
                                break;
                            default:
                                break;
                        }
                        obcI2cByteCtrl = SLV_TM_DATA;
                        obcI2cTXByteCtr = TM_LENGTH;
                        //Fill out the TransmitBuffer
                        UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
                        UCB1IE |= UCTXIE;

                        byte = i2cCmdBuffer.data[0];
                        xQueueSendFromISR( i2cQueue, &byte, &xHigherPriorityTaskWoken );
                    }
                    break;
                default:
                    obcI2cByteCtrl = MST_LEN_BYTE; //
                    obcI2cDataIndex = 0;
                    obcI2cLenCtrl = 0; //
                    i2cCmdBuffer.checksum = 0x00; //
                    obcI2cPcktChecksum = 0x00; //
                    break;
            }
            break;
        case USCI_I2C_UCTXIFG0:             // Vector 24: TXIFG0 :: Transmitter0 int flag
            switch (obcI2cByteCtrl)
            {
                case (SLV_TM_DATA):
                    UCB1TXBUF = TransmitBuffer[obcI2cTransmitIndex++];
                    obcI2cTXByteCtr--;
                    UCB2IE &= ~UCRXIE;                       // Disable RX interrupt
                    UCB2IE |= UCTXIE;                        // Enable TX interrupt
                    if (obcI2cTXByteCtr == 0) {
                        //Done Transmitting MSG
                        obcI2cByteCtrl = MST_LEN_BYTE;
                        obcI2cDataIndex = 0;
                        obcI2cLenCtrl = 0;
                        i2cCmdBuffer.checksum = 0x00; //
                        obcI2cPcktChecksum = 0x00;
                        UCB1IE &= ~(UCTXIE);
                        UCB1IE |= UCRXIE;                          // Enable RX interrupt
                        obcI2cTransmitIndex = 0;
                    }
                    break;
                default:
                    __no_operation();
                     break;
            }
            break;                      // Interrupt Vector: I2C Mode: UCTXIFG
        case USCI_I2C_UCBCNTIFG: break;     // Vector 26: BCNTIFG
        case USCI_I2C_UCCLTOIFG: break;     // Vector 28: clock low timeout
        case USCI_I2C_UCBIT9IFG: break;     // Vector 30: 9th bit
        default: break;
    }
    portYIELD_FROM_ISR( xHigherPriorityTaskWoken );
}
