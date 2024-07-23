/*
 * taskBmu.c
 *
 *  Created on: Dec 19, 2023
 *      Author: bensh
 */

// ****************************************************************************
// INCLUDES
// ****************************************************************************
#include <taskBmu.h>

// ****************************************************************************
// VARIABLES
// ****************************************************************************
#pragma PERSISTENT( bmuByte )
uint8_t bmuByte = 0;

#pragma PERSISTENT( bmuUartByteCtrl )
uint8_t bmuUartByteCtrl = LENGTH_BYTE;
#pragma PERSISTENT( bmuUartLenCtrl )
uint8_t bmuUartLenCtrl = 0;
#pragma PERSISTENT( bmuUartPcktChecksum )
uint8_t bmuUartPcktChecksum = 0x00;
#pragma PERSISTENT( bmuUartDataIndex )
uint8_t bmuUartDataIndex = 0;

#pragma PERSISTENT( bmuPacketBuffer )
bmuPacket_t bmuPacketBuffer = {0x00};

// ****************************************************************************
// See taskBmu.h for details of how to use this function.
// ****************************************************************************
void initBmuPacket(bmuPacket_t* bmuPacket) {
    memset(&bmuPacket, 0x00, sizeof(bmuPacket_t));
}

//******************************************************************************
// UART A1 Interrupt - This port is used to interface with BMU
//******************************************************************************
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector=USCI_A1_VECTOR
__interrupt
#elif defined(__GNUC__)
__attribute__((interrupt(USCI_A1_VECTOR)))
#endif
void USCI_A1_ISR(void) {
    switch(__even_in_range(UCA1IV,USCI_UART_UCTXCPTIFG)) {
        case USCI_NONE:
            break;
        case USCI_UART_UCRXIFG:
            while(!(UCA1IFG & UCTXIFG));
            bmuByte = UCA1RXBUF;
            //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, bmuByte);
            switch(bmuUartByteCtrl)
            {
                case LENGTH_BYTE:
                    //printk("len\n");
                    bmuPacketBuffer.packetLen = bmuByte;
                    bmuUartLenCtrl = bmuByte;
                    bmuUartByteCtrl = DATA_BYTE;
                    bmuUartPcktChecksum = checksumOperation(bmuUartPcktChecksum, bmuByte, XOR_MODE);
                    break;
                case DATA_BYTE:
                    //printk("data\n");
                    bmuPacketBuffer.data[bmuUartDataIndex++] = bmuByte;
                    bmuUartPcktChecksum = checksumOperation(bmuUartPcktChecksum, bmuByte, XOR_MODE);
                    bmuUartLenCtrl--;
                    if (bmuUartLenCtrl == 0) {
                        bmuUartByteCtrl = CHECKSUM_BYTE;
                    }

                    break;
                case CHECKSUM_BYTE:
                    //printk("check\n");
                    bmuPacketBuffer.checksum = bmuByte;
                    //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, bmuPacketBuffer.checksum);
                    //EUSCI_A_UART_transmitData(EUSCI_A3_BASE, bmuUartPcktChecksum);
                    if (bmuUartPcktChecksum == bmuPacketBuffer.checksum) {
                        //uartTransmitData(CN59_A3_uart, (uint8_t*)&bmuPacketBuffer, sizeof(bmuPacket_t));
                        switch(bmuPacketBuffer.data[0])
                        {
                            case GET_ANALOG_ADC:
                                memcpy(&analogHkDataPckt.pack1_voltage_Msb, &bmuPacketBuffer.data[1], 60);
                                memcpy(&analogHkDataPckt.bmuPcbTemp_Msb, &bmuPacketBuffer.data[61], 2);
                                break;
                            case GET_DIGITAL_HK:
                                memcpy(&digitalHkDataPckt.epsMode, &bmuPacketBuffer.data[1], 1);
                                memcpy(&digitalHkDataPckt.pack1_soc, &bmuPacketBuffer.data[2], 33);
                                break;
                            case GET_EPS_CONFIG:
                                memcpy(&pduConfig.chargerConfig, &bmuPacketBuffer.data[1], 12);
                                break;
                            default:
                                break;
                        }
                    }
                    bmuUartByteCtrl = LENGTH_BYTE;
                    bmuUartDataIndex = 0;
                    bmuUartLenCtrl = 0;
                    bmuPacketBuffer.checksum = 0x00;
                    bmuUartPcktChecksum = 0x00;
                    break;
                default:
                    bmuUartByteCtrl = LENGTH_BYTE;
                    bmuUartDataIndex = 0;
                    bmuUartLenCtrl = 0;
                    bmuPacketBuffer.checksum = 0x00;
                    bmuUartPcktChecksum = 0x00;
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
