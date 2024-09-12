/*
 * system.c
 *
 *  Created on: Aug 2, 2023
 *      Author: bensh
 */

// ****************************************************************************
// List of Includes
// ****************************************************************************
#include <sysSetup.h>

// ****************************************************************************
// See sysSetup.h for details of how to use this function.
// ****************************************************************************
void sysSetup(void) {
    //  # Stop Watchdog Timer #  //
    WDTCTL = WDTPW | WDTHOLD;

    //  # Clock Initialization :: SMCLK = 16MHz #  //
    initClockTo16MHz();

    //  # Enter LMP5 #  //
    PM5CTL0 &= ~LOCKLPM5;

    digitalHkDataPckt.epsMode = FULL_MODE;

    //  # UART Initialization #  //
    uartInit(CN45_A3_UART,
            BAUDRATE_9600,
            NO_PARITY,
            ONE_STOP_BIT);

    //  # UART Initialization #  //
#if (DISPLAY_DEBUG_INFO == 1)
    uartInit(CN46_A1_UART,
            BAUDRATE_9600,
            NO_PARITY,
            ONE_STOP_BIT);// Debug
#endif
    
    //  # I2C Initialization #  //
    bmu_i2c_init(CN42_B2_I2C,
                 I2C_BAUDRATE_100KHZ,
                 MASTER_MODE);

    //  # ADC Initialization #  //
    adc12Init();

    //  # Bat Charger #  //
    //batChargerInit(CHARGER_1);
    //batChargerInit(CHARGER_2);
    batChargerInit(CHARGER_3);

    //  # Bat Monitor #  //
    batMonitorInit(BAT_MONITOR_3);

    //  # Bat Heater #  //
    enableBatHeater(PACK_1, TURN_OFF_HEATER);
    enableBatHeater(PACK_2, TURN_OFF_HEATER);
    enableBatHeater(PACK_3, TURN_OFF_HEATER);

    //  # Self-Healter Check #
    //TBD
}
