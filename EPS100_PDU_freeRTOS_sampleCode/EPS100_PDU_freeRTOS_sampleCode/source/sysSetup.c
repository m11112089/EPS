/*
 * sysSetup.c
 *
 *  Created on: Oct 17, 2023
 *      Author: bensh
 */

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <sysSetup.h>

// ****************************************************************************
// See sysSetup.h for details of how to use this function.
// ****************************************************************************
void sysSetup( void )
{
    //  # Stop Watchdog timer. #  //
    WDTCTL = WDTPW | WDTHOLD;

    //  # Clock Initialization :: SMCLK = 16MHz #  //
    initClockTo16MHz();                                    // Initialize MPS430 Clock

    //  # Set unused pins #  //
    setUnusedPins();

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

    //  # Initialize SOH packet #  //
    initAnalogHkPckt(&analogHkDataPckt);

    digitalHkDataPckt.nBoots_Lsb++;

    pduConfig.fullModeOutputConfig_Msb = 0xFF;
    pduConfig.fullModeOutputConfig_Lsb = 0xFF;
    pduConfig.nrmlModeOutputConfig_Msb = 0xFF;
    pduConfig.nrmlModeOutputConfig_Lsb = 0xFF;
    pduConfig.safeModeOutputConfig_Msb = 0xFF;
    pduConfig.safeModeOutputConfig_Lsb = 0xFF;
    pduConfig.ctrcModeOutputConfig_Msb = 0xFF;
    pduConfig.ctrcModeOutputConfig_Lsb = 0xFF;
    digitalHkDataPckt.epsMode = FULL_MODE;

    //  # Disable the GPIO power-on default high-impedance mode. #  //
    PM5CTL0 &= ~LOCKLPM5;

    uartInit(CN59_A3_uart,
             BAUDRATE_9600,
             NO_PARITY,
             ONE_STOP_BIT);  // Debug

    uartInit(CN58_A1_uart,
             BAUDRATE_9600,
             NO_PARITY,
             ONE_STOP_BIT);  // To BMU

    uartInit(CN41_A2_uart,
             BAUDRATE_9600,
             NO_PARITY,
             ONE_STOP_BIT);  // To PCU

    i2cInit(CN40_B1_I2C,
            I2C_BAUDRATE_100KHZ,
            SLAVE_MODE);  // To OBC*/

    //  # I2C Initialization #  //
    i2cInit(ADC_B0_I2C,
                 I2C_BAUDRATE_100KHZ,
                 MASTER_MODE);

    adc12Init();

    adc128Init(adc128_0);
    adc128Init(adc128_1);
    adc128Init(adc128_2);

    sohTimerInit();
}

// ****************************************************************************
// See sysSetup.h for details of how to use this function.
// ****************************************************************************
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
