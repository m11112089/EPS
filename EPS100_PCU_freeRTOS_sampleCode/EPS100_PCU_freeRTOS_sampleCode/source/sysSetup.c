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

extern configData_t pcuConfig;

// ****************************************************************************
// See sysSetup.h for details of how to use this function.
// ****************************************************************************
void sysSetup( void )
{
    //  # Stop Watchdog timer. #  //
    WDTCTL = WDTPW | WDTHOLD;

    //  # Clock Initialization :: SMCLK = 16MHz #  //
    init_aclk_40k();
    initClockTo16MHz(); // Initialize MPS430 Clock

    // Initialize timer for SOH task (trigger rate about 1 Hz, ACLK)
    init_timer(TA1);

    //  # Set unused pins #  //
    setUnusedPins();

    // Test to cut the power to the PDU (Customized feature for NCKU)
    powerOutputSwitch(CN4_TO_PDU, DISABLE_OUTPUT);
    wait_ms(20);

    //  # Enable MPPT channels # //
    /** The function is no longer used. The corresponding circuit is removed. */
    // mpptEnable(MPPT_X_AXIS, ENABLE_MPPT);
    // mpptEnable(MPPT_Y_AXIS, ENABLE_MPPT);
    // mpptEnable(MPPT_Z_AXIS, ENABLE_MPPT);

    //  # Enable input channels #  //
    uint8_t last_setting_input_channel = pcuConfig.input_Channels_Msb;

    switch ( (last_setting_input_channel >> 6) & 0b11 ) {
        case (0b10):
            powerInputSwitch(INPUT_X_AXIS, ENABLE_INPUT);
            break;
        case (0b01):
            powerInputSwitch(INPUT_X_AXIS, DISABLE_INPUT);
            break;
        default:
            powerInputSwitch(INPUT_X_AXIS, ENABLE_INPUT);
            break;
    }

    switch ( (last_setting_input_channel >> 4) & 0b11 ) {
        case (0b10):
            powerInputSwitch(INPUT_Y_AXIS, ENABLE_INPUT);
            break;
        case (0b01):
            powerInputSwitch(INPUT_Y_AXIS, DISABLE_INPUT);
            break;
        default:
            powerInputSwitch(INPUT_Y_AXIS, ENABLE_INPUT);
            break;
    }

    switch ( (last_setting_input_channel >> 2) & 0b11 ) {
        case (0b10):
            powerInputSwitch(INPUT_Z_AXIS, ENABLE_INPUT);
            break;
        case (0b01):
            powerInputSwitch(INPUT_Z_AXIS, DISABLE_INPUT);
            break;
        default:
            powerInputSwitch(INPUT_Z_AXIS, ENABLE_INPUT);
            break;
    }


    //  # Enable output channels #  //
    uint8_t last_powersource = pcuConfig.powersource;
    
    switch ((pcuConfig.powersource >> 7) & 0b01)
    {
        case (0b00) :
            powerOutputSwitch(CN4_TO_PDU, ENABLE_OUTPUT);
            break;
        case (0b01) :
            powerOutputSwitch(CN4_TO_PDU, ENABLE_OUTPUT);
            // powerOutputSwitch(CN4_TO_PDU, DISABLE_OUTPUT); // Do not disable the power output to the PDU
            break;
        default:
            powerOutputSwitch(CN4_TO_PDU, ENABLE_OUTPUT);
            break;
    }

    switch ((pcuConfig.powersource >> 6) & 0b01)
    {
        case (0b00) :
            powerOutputSwitch(CN3_TO_EXT_DEVICE, ENABLE_OUTPUT);
            break;
        case (0b01) :
            powerOutputSwitch(CN3_TO_EXT_DEVICE, DISABLE_OUTPUT);
            break;
        default:
            powerOutputSwitch(CN3_TO_EXT_DEVICE, ENABLE_OUTPUT);
            break;
    }

    switch ((pcuConfig.powersource >> 4) & 0b11)
    {
        case (0b01) :
            powerPathSelect(SWITCH_TO_BATTERIES);
            break;
        case (0b10) :
            powerPathSelect(SWITCH_TO_PANELS);
            break;
        default:
            powerPathSelect(SWITCH_TO_PANELS);
            break;
    }

    //  # Disable the GPIO power-on default high-impedance mode. #  //
    PM5CTL0 &= ~LOCKLPM5;

    //  # UART Initialization #  //
    uartInit(CN48_A3_uart,
             BAUDRATE_9600,
             NO_PARITY,
             ONE_STOP_BIT);

    // uartInit(CN19_A1_uart,
    //          BAUDRATE_9600,
    //          NO_PARITY,
    //          ONE_STOP_BIT);
    
    //  # UART Initialization #  //
    #if (DISPLAY_DEBUG_INFO == 1)
        uartInit(CN19_A1_uart,
                BAUDRATE_9600,
                NO_PARITY,
                ONE_STOP_BIT); // Debug
    #endif
    //  # I2C Initialization #  //
    i2c_init(ADC_B0_I2C,
            I2C_BAUDRATE_100KHZ,
            MASTER_MODE);

    //  # ADC Initialization #  //
    adc12Init();
    adc128Init(adc128_0);

    // Warm up the ADCs
    getAllAdcData();
    getAllAdcData();
}

// ****************************************************************************
// See sysSetup.h for details of how to use this function.
// ****************************************************************************
void setUnusedPins
(
    void
)
{
    //  Some of pins of the MCU will not be used.
    GPIO_setAsOutputPin( GPIO_PORT_P2, GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P4, GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P5, GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P7, GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P8, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 );

    GPIO_setOutputLowOnPin( GPIO_PORT_P2, GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P4, GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P5, GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P7, GPIO_PIN2 | GPIO_PIN3 | GPIO_PIN7 );
    GPIO_setOutputLowOnPin( GPIO_PORT_P8, GPIO_PIN0 | GPIO_PIN1 | GPIO_PIN2 | GPIO_PIN3 );

    //  SPI Interface of this board is optional.
    GPIO_setOutputLowOnPin( GPIO_PORT_P6, GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );
    GPIO_setAsOutputPin( GPIO_PORT_P6, GPIO_PIN4 | GPIO_PIN5 | GPIO_PIN6 | GPIO_PIN7 );

    //  UART1 Interface of this board is optional.
    GPIO_setOutputLowOnPin( GPIO_PORT_P2, GPIO_PIN5 | GPIO_PIN6 );
    GPIO_setAsOutputPin( GPIO_PORT_P2, GPIO_PIN5 | GPIO_PIN6 );

    //  UART2 Interface of this board is optional.
    GPIO_setOutputLowOnPin( GPIO_PORT_P5, GPIO_PIN4 | GPIO_PIN5 );
    GPIO_setAsOutputPin( GPIO_PORT_P5, GPIO_PIN4 | GPIO_PIN5 );
}
