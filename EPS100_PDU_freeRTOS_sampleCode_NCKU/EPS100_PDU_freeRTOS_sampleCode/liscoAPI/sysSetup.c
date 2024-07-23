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
// List of Functions
// ****************************************************************************

// ****************************************************************************
// See sysSetup.h for details of how to use this function.
// ****************************************************************************
void sysSetup( void )
{
    /* Stop Watchdog timer. */
    //WDT_A_hold( __MSP430_BASEADDRESS_WDT_A__ );
    WDTCTL = WDTPW | WDTHOLD;

    //  # Clock Initialization :: SMCLK = 16MHz #  //
    initClockTo16MHz();                                    // Initialize MPS430 Clock

    /* Set all GPIO pins to output and low. */
    // Disable ADC channels //
    /*GPIO_setAsOutputPin( GPIO_PORT_P1, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P2, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P3, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P4, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P5, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P6, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P7, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P8, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 );
    //GPIO_setAsOutputPin( GPIO_PORT_PJ, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );

    GPIO_setOutputLowOnPin( GPIO_PORT_P1, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P2, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P3, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P4, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P5, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P6, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P7, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P8, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 );
    //GPIO_setOutputLowOnPin( GPIO_PORT_PJ, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );*/

    //  # Enable all Always-On power outputs #  //
    enableAlwaysonOutput(CN39_3V3, SWITCH_ON);
    enableAlwaysonOutput(CN31_3V3, SWITCH_ON);
    enableAlwaysonOutput(CN36_5V, SWITCH_ON);
    enableAlwaysonOutput(CN31_5V, SWITCH_ON);
    enableAlwaysonOutput(CN33CN35_12V, SWITCH_OFF);  // This is needed for 12V outputs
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

    digitalHkDataPckt.fullModeEnabledOutputs_Msb =      0xFF;
    digitalHkDataPckt.fullModeEnabledOutputs_Lsb =      0xFF;
    digitalHkDataPckt.normalModeEnabledOutputs_Msb =    0xFF;
    digitalHkDataPckt.normalModeEnabledOutputs_Lsb =    0xFF;
    digitalHkDataPckt.safeModeEnabledOutputs_Msb =      0xFF;
    digitalHkDataPckt.safeModeEnabledOutputs_Lsb =      0xFF;
    digitalHkDataPckt.criticalModeEnabledOutputs_Msb =  0xFF;
    digitalHkDataPckt.criticalModeEnabledOutputs_Lsb =  0xFF;
    digitalHkDataPckt.epsMode = BAT_FULL_MODE;

    setUnusedPins();
    /* Disable the GPIO power-on default high-impedance mode. */
    //PMM_unlockLPM5();
    PM5CTL0 &= ~LOCKLPM5;

    uartInit(CN59_A3_uart,
             BAUDRATE_9600,
             NO_PARITY,
             ONE_STOP_BIT);  // Debug

    uartInit(CN58_A1_uart,
             BAUDRATE_9600,
             NO_PARITY,
             ONE_STOP_BIT);  // To PCU

    uartInit(CN41_A2_uart,
             BAUDRATE_9600,
             NO_PARITY,
             ONE_STOP_BIT);  // To BMU

    /*i2cInit(CN40_B1_I2C,
            I2C_BAUDRATE_400KHZ,
            SLAVE_MODE);  // To OBC*/

    //  # I2C Initialization #  //
    i2cInit(ADC_B0_I2C,
                 I2C_BAUDRATE_100KHZ,
                 MASTER_MODE);

    adc12Init();

    adc128Init(adc128_0);
    adc128Init(adc128_1);
    adc128Init(adc128_2);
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

// ****************************************************************************
// See sysSetup.h for details of how to use this function.
// ****************************************************************************
int _system_pre_init( void )
{
    /* Stop Watchdog timer. */
    WDT_A_hold( __MSP430_BASEADDRESS_WDT_A__ );

    /* Return 1 for segments to be initialised. */
    return 1;
}

