/**
 * ************************************************************************
 * 
 * @file sysSetup.c
 * @brief This file contains the implementation of system setup for the
 *  further application on MSP430FR5994.
 * @details For the use of functions, please see sysSetup.h.
 * @author Wayne Lee
 * @date 2024-08-15 (Created: 2023-10-17)
 * @version 0.1
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */

// List of Includes
#include "source/sysSetup.h"
#include "source/taskPcu.h"
#include "source/taskBmu.h"


void sysSetup( void )
{
    //  # Stop Watchdog timer. #  //
    WDTCTL = WDTPW | WDTHOLD;

    //  # Clock Initialization :: SMCLK = 16MHz #  //
    init_aclk_40k();                                        // Initialize Auxiliary Clock
    initClockTo16MHz();                                    // Initialize MPS430 Clock

    //  # Set unused pins #  //
    setUnusedPins();

    // Initialize timer for SOH task (trigger rate about 1 Hz, ACLK)
    init_timer(TA1);

    //  # Enable all Always-On power outputs #  //
    enableAlwaysonOutput(CN39_3V3, SWITCH_ON);
    enableAlwaysonOutput(CN31_3V3, SWITCH_ON);
    enableAlwaysonOutput(CN36_5V, SWITCH_ON);
    enableAlwaysonOutput(CN31_5V, SWITCH_ON);
    enableAlwaysonOutput(CN33CN35_12V, SWITCH_ON);  // This is needed for 12V outputs
    enableAlwaysonOutput(CN26_VBAT, SWITCH_ON);
    enableAlwaysonOutput(CN31_VBAT, SWITCH_ON);

    //  # Disable all switchables power outputs #  //
    enableSwitchableOutput(CN30_3V3SW1, SWITCH_OFF);
    enableSwitchableOutput(CN30_3V3SW2, SWITCH_OFF);
    enableSwitchableOutput(CN30_3V3SW3, SWITCH_OFF);
    enableSwitchableOutput(CN37_3V3SW4, SWITCH_OFF);
    enableSwitchableOutput(CN30_5VSW1, SWITCH_OFF);
    enableSwitchableOutput(CN30_5VSW2, SWITCH_OFF);
    enableSwitchableOutput(CN30_5VSW3, SWITCH_OFF);
    enableSwitchableOutput(CN38_5VSW4, SWITCH_OFF);
    enableSwitchableOutput(CN33_12VSW1, SWITCH_OFF);
    enableSwitchableOutput(CN35_12VSW2, SWITCH_OFF);

//    enableSwitchableOutput(CN30_3V3SW1, SWITCH_ON);
//    enableSwitchableOutput(CN30_3V3SW2, SWITCH_ON);
//    enableSwitchableOutput(CN30_3V3SW3, SWITCH_ON);
//    enableSwitchableOutput(CN37_3V3SW4, SWITCH_ON);
//    enableSwitchableOutput(CN30_5VSW1, SWITCH_ON);
//    enableSwitchableOutput(CN30_5VSW2, SWITCH_ON);
//    enableSwitchableOutput(CN30_5VSW3, SWITCH_ON);
//    enableSwitchableOutput(CN38_5VSW4, SWITCH_ON);
//    enableSwitchableOutput(CN33_12VSW1, SWITCH_ON);
//    enableSwitchableOutput(CN35_12VSW2, SWITCH_ON);


    //  # Initialize SOH packet #  //
    initAnalogHkPckt(&analogHkDataPckt);
    
    // Update the number of boots
    uint16_t reboot_num = (digitalHkDataPckt.nBoots_Msb << 8) | digitalHkDataPckt.nBoots_Lsb;
    reboot_num++;
    digitalHkDataPckt.nBoots_Msb = reboot_num >> 8;
    digitalHkDataPckt.nBoots_Lsb = reboot_num;

    pduConfig.fullModeOutputConfig_Msb = 0xFF;
    pduConfig.fullModeOutputConfig_Lsb = 0xFF;
    pduConfig.nrmlModeOutputConfig_Msb = 0xFF;
    pduConfig.nrmlModeOutputConfig_Lsb = 0xFF;

    digitalHkDataPckt.epsMode = FULL_MODE;

    //  # Disable the GPIO power-on default high-impedance mode. #  //
    PM5CTL0 &= ~LOCKLPM5;

#if (DISPLAY_DEBUG_INFO == 1)
    uart_init(A3_UART);
#endif
    uart_init(A1_UART);

    // Initialize DMA for UART RX from BMU
//    init_DMA(DMA0);
//    init_DMA(DMA1);

    // Start the DMA routine
//    start_DMA(DMA1);

    uart_init(A2_UART);

    /* To OBC */
    i2c_init(CN40_B1_I2C,I2C_BAUDRATE_100KHZ,SLAVE_MODE);

    /* To on-board I2C device (ADC128D818) */
    i2c_init(ADC_B0_I2C, I2C_BAUDRATE_100KHZ, MASTER_MODE);
    i2c_enable(ADC_B0_I2C);
    i2c_set_interrupt(ADC_B0_I2C, UCNACKIE | UCCLTOIE);

    adc12Init();

    adc128Init(adc128_0);
    adc128Init(adc128_1);
    adc128Init(adc128_2);

    getAllAdcData();

    //Set state of Watch disable
    GPIO_setAsOutputPin(GPIO_PORT_P2, GPIO_PIN2);
    GPIO_setOutputLowOnPin(GPIO_PORT_P2, GPIO_PIN2);

    // Disable USCI_A2 interrupt
//    UCA2IE &= ~UCRXIE;
//    UCA1IE &= ~UCRXIE;
}

void setUnusedPins(void)
{
    // Not connected pins, please refer to circuit
    GPIO_setAsOutputPin( GPIO_PORT_P7, GPIO_PIN2 |  GPIO_PIN3 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P7, GPIO_PIN2 |  GPIO_PIN3 );

    // WDG
    // 2.2 2.7
    // RBF
    // 8.0
}
