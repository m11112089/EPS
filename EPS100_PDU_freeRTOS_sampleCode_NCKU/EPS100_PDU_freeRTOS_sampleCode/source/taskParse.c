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

//******************************************************************************
// General I2C State Machine ***************************************************
//******************************************************************************
QueueHandle_t i2cQueue;

#pragma PERSISTENT( i2c_Byte )
uint8_t i2c_Byte = 0;

uint8_t epsInfo[5] = {EPS_VERSION_PCKT_LEN, GET_EPS_VERSION, 0x01, 0x01, 0xE0};

I2C_Mode SlaveMode_B1 = RX_REG_ADDRESS_MODE;
uint8_t ReceiveRegAddr_B1 = 0;

uint8_t ReceiveBuffer1[MAX_BUFFER_SIZE] = {0};
uint8_t RXByteCtr_B1 = 0;
uint8_t ReceiveIndex_B1 = 0;
uint8_t TransmitBuffer1[MAX_BUFFER_SIZE] = {0};
uint8_t TXByteCtr_B1 = 0;
uint8_t TransmitIndex_B1 = 0;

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

            ReceiveIndex_B1 = 0;
            TransmitIndex_B1 = 0;
            RXByteCtr_B1 = 0;
            TXByteCtr_B1 = 0;

            switch (i2c_Byte) {
                 case (SET_ALL_OUT_CHANNELS):
                    SlaveMode_B1 = RX_DATA_MODE;
                    RXByteCtr_B1 = 0x02;
                    UCB1IE &= ~UCTXIE;                       // Disable RX interrupt
                    UCB1IE |= UCRXIE;                        // Enable TX interrupt
                    break;
                 case (GET_ANALOG_ADC):
                    SlaveMode_B1 = TX_DATA_MODE;
                    TXByteCtr_B1 = ANALOG_HK_PCKT_LEN + 2;
                    //Fill out the TransmitBuffer
                    analogHkDataPckt.pcktLen = ANALOG_HK_PCKT_LEN;
                    analogHkDataPckt.cmdCode = GET_ANALOG_ADC;
                    analogHkDataPckt.checksum = computeTmChecksum((uint8_t*)&analogHkDataPckt, sizeof(analogHkData_t));

                    if ( xSohSem != NULL) {
                        if ( xSemaphoreTake( xSohSem, ( TickType_t )2500 == pdTRUE)) {
                            getAdcData();
                            CopyArray((uint8_t*)&analogHkDataPckt, TransmitBuffer1, ANALOG_HK_PCKT_LEN + 2);
                            xSemaphoreGive( xSohSem);
                        }
                    }
                    UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
                    UCB1IE |= UCTXIE;                        // Enable TX interrupt
                    break;
                 case (GET_DIGITAL_HK):
                    SlaveMode_B1 = TX_DATA_MODE;
                    TXByteCtr_B1 = DIGITAL_HK_PCKT_LEN + 2;
                    //Fill out the TransmitBuffer
                    digitalHkDataPckt.pcktLen = DIGITAL_HK_PCKT_LEN;
                    digitalHkDataPckt.cmdCode = GET_DIGITAL_HK;
                    digitalHkDataPckt.checksum = computeTmChecksum((uint8_t*)&digitalHkDataPckt, sizeof(digitalHkData_t));

                    if ( xSohSem != NULL) {
                        if ( xSemaphoreTake( xSohSem, ( TickType_t )2500 == pdTRUE)) {
                            getDigitalHkdata();
                            CopyArray((uint8_t*)&digitalHkDataPckt, TransmitBuffer1, DIGITAL_HK_PCKT_LEN + 2);
                            xSemaphoreGive( xSohSem);
                        }
                    }
                    UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
                    UCB1IE |= UCTXIE;                        // Enable TX interrupt
                    break;
                 case (GET_EPS_CONFIG):
                    SlaveMode_B1 = TX_DATA_MODE;
                    TXByteCtr_B1 = CONFIG_DATA_PCKT_LEN + 2;
                    //Fill out the TransmitBuffer
                    pduConfig.pcktLen = CONFIG_DATA_PCKT_LEN;
                    pduConfig.cmdCode = GET_EPS_CONFIG;
                    pduConfig.checksum = computeTmChecksum((uint8_t*)&pduConfig, sizeof(configData_t));

                    if ( xSohSem != NULL) {
                        if ( xSemaphoreTake( xSohSem, ( TickType_t )2500 == pdTRUE)) {
                            getConfigData();
                            CopyArray((uint8_t*)&pduConfig, TransmitBuffer1, CONFIG_DATA_PCKT_LEN + 2);
                            xSemaphoreGive( xSohSem);
                        }
                    }
                    UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
                    UCB1IE |= UCTXIE;                        // Enable TX interrupt
                    break;
                 case (GET_EPS_VERSION):
                    SlaveMode_B1 = TX_DATA_MODE;
                    TXByteCtr_B1 = EPS_VERSION_PCKT_LEN + 2;

                    if ( xSohSem != NULL) {
                        if ( xSemaphoreTake( xSohSem, ( TickType_t )2500 == pdTRUE)) {
                            CopyArray((uint8_t*)epsInfo, TransmitBuffer1, EPS_VERSION_PCKT_LEN + 2);
                            xSemaphoreGive( xSohSem);
                        }
                    }
                    UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
                    UCB1IE |= UCTXIE;                        // Enable TX interrupt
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

// ****************************************************************************
// See taskParse.h for details of how to use this function.
// ****************************************************************************
void I2C_Slave_ProcessCMD(uint8_t cmd)
{
    ReceiveIndex_B1 = 0;
    TransmitIndex_B1 = 0;
    RXByteCtr_B1 = 0;
    TXByteCtr_B1 = 0;

    switch (cmd)
    {
        case (SET_ALL_OUT_CHANNELS):
            SlaveMode_B1 = RX_DATA_MODE;
            RXByteCtr_B1 = 0x02;
            UCB1IE &= ~UCTXIE;                       // Disable RX interrupt
            UCB1IE |= UCRXIE;                        // Enable TX interrupt
                //setAllOutputCmd();
            break;
        case (GET_ANALOG_ADC):
            SlaveMode_B1 = TX_DATA_MODE;
            TXByteCtr_B1 = ANALOG_HK_PCKT_LEN + 2;
            //Fill out the TransmitBuffer
            analogHkDataPckt.pcktLen = ANALOG_HK_PCKT_LEN;
            analogHkDataPckt.cmdCode = GET_ANALOG_ADC;

            CopyArray((uint8_t*)&analogHkDataPckt, TransmitBuffer1, ANALOG_HK_PCKT_LEN + 2);
            UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
            UCB1IE |= UCTXIE;                        // Enable TX interrupt
            break;
        case (GET_DIGITAL_HK):
            SlaveMode_B1 = TX_DATA_MODE;
            TXByteCtr_B1 = DIGITAL_HK_PCKT_LEN + 2;
            //Fill out the TransmitBuffer
            digitalHkDataPckt.pcktLen = DIGITAL_HK_PCKT_LEN;
            digitalHkDataPckt.cmdCode = GET_DIGITAL_HK;

            CopyArray((uint8_t*)&digitalHkDataPckt, TransmitBuffer1, DIGITAL_HK_PCKT_LEN + 2);
            UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
            UCB1IE |= UCTXIE;                        // Enable TX interrupt
            break;
        case (GET_EPS_CONFIG):
            SlaveMode_B1 = TX_DATA_MODE;
            TXByteCtr_B1 = CONFIG_DATA_PCKT_LEN + 2;
            //Fill out the TransmitBuffer
            pduConfig.pcktLen = CONFIG_DATA_PCKT_LEN;
            pduConfig.cmdCode = GET_EPS_CONFIG;

            CopyArray((uint8_t*)&pduConfig, TransmitBuffer1, CONFIG_DATA_PCKT_LEN + 2);
            UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
            UCB1IE |= UCTXIE;                        // Enable TX interrupt
            break;
        case (GET_EPS_VERSION):                        //Send slave device id (This device's id)
            SlaveMode_B1 = TX_DATA_MODE;
            TXByteCtr_B1 = EPS_VERSION_PCKT_LEN + 2;
            //Fill out the TransmitBuffer
            CopyArray((uint8_t*)epsInfo, TransmitBuffer1, EPS_VERSION_PCKT_LEN + 2);
            UCB1IE &= ~UCRXIE;                       // Disable RX interrupt
            UCB1IE |= UCTXIE;                        // Enable TX interrupt
            break;
        default:
            __no_operation();
            break;
    }
}

// ****************************************************************************
// See taskParse.h for details of how to use this function.
// ****************************************************************************
void CopyArray_B1(uint8_t *source, uint8_t *dest, uint8_t count)
{
    uint8_t copyIndex = 0;
    for (copyIndex = 0; copyIndex < count; copyIndex++)
    {
        dest[copyIndex] = source[copyIndex];
    }
}

// ****************************************************************************
// See taskParse.h for details of how to use this function.
// ****************************************************************************
void I2C_Slave_TransactionDone(uint8_t cmd)
{
    switch (cmd)
    {
        case (SET_ALL_OUT_CHANNELS):
            //CopyArray_B1(ReceiveBuffer, MasterType0, E3_LENGTH);
            packetBuffer.data[1] = ReceiveBuffer1[0];
            packetBuffer.data[2] = ReceiveBuffer1[1];
            setAllOutputCmd();
            break;
        case (GET_ANALOG_ADC):
            break;
        case (GET_DIGITAL_HK):
            break;
        case (GET_EPS_CONFIG):
            break;
        case (GET_EPS_VERSION):                        //Slave device id was sent(This device's id)
            break;
        default:
            __no_operation();
            break;
    }
}

//******************************************************************************
// I2C Interrupt ***************************************************************
//******************************************************************************
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector = USCI_B1_VECTOR
__interrupt void USCI_B1_ISR(void)
#elif defined(__GNUC__)
void __attribute__ ((interrupt(USCI_B2_VECTOR))) USCI_B1_ISR (void)
#else
#error Compiler not supported!
#endif
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;

  //Must read from UCB1RXBUF
  uint8_t rx_val1 = 0;
  switch(__even_in_range(UCB1IV, USCI_I2C_UCBIT9IFG))
  {
    case USCI_NONE:          break;         // Vector 0: No interrupts
    case USCI_I2C_UCALIFG:   break;         // Vector 2: ALIFG
    case USCI_I2C_UCNACKIFG:                // Vector 4: NACKIFG
        break;
    case USCI_I2C_UCSTTIFG:  break;         // Vector 6: STTIFG
    case USCI_I2C_UCSTPIFG:
        UCB1IFG &= ~(UCTXIFG0);
        break;         // Vector 8: STPIFG
    case USCI_I2C_UCRXIFG3:  break;         // Vector 10: RXIFG3
    case USCI_I2C_UCTXIFG3:  break;         // Vector 12: TXIFG3
    case USCI_I2C_UCRXIFG2:  break;         // Vector 14: RXIFG2
    case USCI_I2C_UCTXIFG2:  break;         // Vector 16: TXIFG2
    case USCI_I2C_UCRXIFG1:  break;         // Vector 18: RXIFG1
    case USCI_I2C_UCTXIFG1:  break;         // Vector 20: TXIFG1
    case USCI_I2C_UCRXIFG0:                 // Vector 22: RXIFG0
        rx_val1 = UCB1RXBUF;
        switch (SlaveMode_B1)
        {
            case (RX_REG_ADDRESS_MODE):
                ReceiveRegAddr_B1 = rx_val1;
                xQueueSendFromISR( i2cQueue, &ReceiveRegAddr_B1, &xHigherPriorityTaskWoken );

                /*switch(ReceiveRegAddr_B1)
                {
                    case(SET_ALL_OUT_CHANNELS): I2C_Slave_ProcessCMD(ReceiveRegAddr_B1); break;
                    case(GET_ANALOG_ADC): I2C_Slave_ProcessCMD(ReceiveRegAddr_B1); break;
                    case(GET_DIGITAL_HK): I2C_Slave_ProcessCMD(ReceiveRegAddr_B1); break;
                    case(GET_EPS_CONFIG): I2C_Slave_ProcessCMD(ReceiveRegAddr_B1); break;
                    case(GET_EPS_VERSION): I2C_Slave_ProcessCMD(ReceiveRegAddr_B1); break;
                    default: break;
                }*/
                break;
            case (RX_DATA_MODE):
                ReceiveBuffer1[ReceiveIndex_B1++] = rx_val1;
                RXByteCtr_B1--;
                if (RXByteCtr_B1 == 0)
                {
                    //Done Receiving MSG
                    SlaveMode_B1 = RX_REG_ADDRESS_MODE;
                    UCB1IE &= ~(UCTXIE);
                    UCB1IE |= UCRXIE;                          // Enable RX interrupt
                    I2C_Slave_TransactionDone(ReceiveRegAddr_B1);
                }
                break;
            default:
                __no_operation();
                break;
            }
        break;
    case USCI_I2C_UCTXIFG0:                 // Vector 24: TXIFG0
        switch (SlaveMode_B1)
        {
            case (TX_DATA_MODE):
                UCB1TXBUF = TransmitBuffer1[TransmitIndex_B1++];
                TXByteCtr_B1--;
                if (TXByteCtr_B1 == 0)
                {
                    //Done Transmitting MSG
                    SlaveMode_B1 = RX_REG_ADDRESS_MODE;
                    UCB1IE &= ~(UCTXIE);
                    UCB1IE |= UCRXIE;                          // Enable RX interrupt
                    I2C_Slave_TransactionDone(ReceiveRegAddr_B1);
                }
                break;
            default:
                __no_operation();
                break;
        }
        break;                      // Interrupt Vector: I2C Mode: UCTXIFG
    default: break;
  }
  portYIELD_FROM_ISR( xHigherPriorityTaskWoken );

}
