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
    initClockTo16MHz(); // Initialize MPS430 Clock

    /* Set all GPIO pins to output and low. */
    //setUnusedPins();

    powerConditioningInit();
    /* Disable the GPIO power-on default high-impedance mode. */
    //PMM_unlockLPM5();
    PM5CTL0 &= ~LOCKLPM5;

    //UCA3CTLW0 = UCSWRST;                    // Put eUSCI in reset
    //UCA3CTLW0 |= UCSSEL__SMCLK;             // CLK = SMCLK
    // Baud Rate calculation
    // 8000000/(16*9600) = 52.083
    // Fractional portion = 0.083
    // User's Guide Table 21-4: UCBRSx = 0x04
    // UCBRFx = int ( (52.083-52)*16) = 1
    //UCA3BRW = 104;                           // 8000000/16/9600
    //UCA3MCTLW |= UCOS16 | UCBRF_2 | 0xD600;
    //UCA3CTLW0 &= ~UCSWRST;                  // Initialize eUSCI
    //UCA3IE |= UCRXIE;                       // Enable USCI_A3 RX interrupt

    uartInit(CN48_A3_uart,
             BAUDRATE_9600,
             NO_PARITY,
             ONE_STOP_BIT);  // Debug

    /*uartInit(CN19_A1_uart,
             BAUDRATE_9600,
             NO_PARITY,
             ONE_STOP_BIT);  // ------

    uartInit(CN47_A2_uart,
             BAUDRATE_9600,
             NO_PARITY,
             ONE_STOP_BIT);  // ------*/

    i2cInit(ADC_B0_I2C,
            I2C_BAUDRATE_100KHZ,
            MASTER_MODE);

    adc12Init();
    adc128Init(adc128_0);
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

// ****************************************************************************
// See sysSetup.h for details of how to use this function.
// ****************************************************************************
void setUnusedPins ( void ) {
    //  Some of pins of the MCU will not be used.
    //  Configure them as Output and Set as low
    /*GPIO_setAsOutputPin( GPIO_PORT_P2, GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P4, GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P5, GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P7, GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P8, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 );

    GPIO_setOutputLowOnPin( GPIO_PORT_P2, GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P4, GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P5, GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P7, GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P8, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 );*/

    //  SPI Interface of this board is optional.
    //  If the user do not want to use it, disable it.
    //GPIO_setOutputLowOnPin( GPIO_PORT_P6, GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    //GPIO_setAsOutputPin( GPIO_PORT_P6, GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );

    //  UART1 Interface of this board is optional.
    //  If the user do not want to use it, disable it.
    //GPIO_setOutputLowOnPin( GPIO_PORT_P2, GPIO_PIN5 | GPIO_PIN6 );
    //GPIO_setAsOutputPin( GPIO_PORT_P2, GPIO_PIN5 | GPIO_PIN6 );

    //  UART2 Interface of this board is optional.
    //  If the user do not want to use it, disable it.
    //GPIO_setOutputLowOnPin( GPIO_PORT_P5, GPIO_PIN4 | GPIO_PIN5 );
    //GPIO_setAsOutputPin( GPIO_PORT_P5, GPIO_PIN4 | GPIO_PIN5 );

    GPIO_setAsOutputPin( GPIO_PORT_P2, GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P4, GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P5, GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P6, GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P7, GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P8, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 );

    GPIO_setOutputLowOnPin( GPIO_PORT_P2, GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P4, GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P5, GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P6, GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P7, GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P8, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 );
}
