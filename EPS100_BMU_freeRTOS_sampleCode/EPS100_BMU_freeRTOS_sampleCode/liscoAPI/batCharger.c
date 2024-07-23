/*
 * batCharger.c
 *
 *  Created on: Sep 6, 2023
 *      Author: bensh
 */

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <batCharger.h>

//*****************************************************************************
// See batCharger.h for details of how to use this function.
//*****************************************************************************
bool chargerInterrupt
(
    uint8_t batCharger,
    uint8_t batInterrupt
)
{
    bool result;

    uint8_t gpio_port;
    uint8_t gpio_pin;

    switch(batCharger)
    {
        case BQ25798_1:
            gpio_port = GPIO_PORT_P2;
            gpio_pin = GPIO_PIN2;
            break;
        case BQ25798_2:
            gpio_port = GPIO_PORT_P5;
            gpio_pin = GPIO_PIN2;
            break;
        case BQ25798_3:
            gpio_port = GPIO_PORT_P6;
            gpio_pin = GPIO_PIN2;
            break;
        default:
            break;
    }

    switch(batInterrupt) {
        case ENABLE_CHARGER_INTERRUPT:
            GPIO_enableInterrupt(gpio_port, gpio_pin);
            result = SUCCESSFUL;
            break;
        case DISABLE_CHARGER_INTERRUPT:
            GPIO_disableInterrupt(gpio_port, gpio_pin);
            result = SUCCESSFUL;
            break;
        case CLEAR_CHARGER_INTERRUPT:
            GPIO_clearInterrupt(gpio_port, gpio_pin);
            result = SUCCESSFUL;
            break;
        default:
            result = FAILED;
            break;
    }
    return result;
}

//*****************************************************************************
// See batCharger.h for details of how to use this function.
//*****************************************************************************
bool initChargerInterrupt
(
    uint8_t batCharger
)
{
    bool result = SUCCESSFUL;

    uint8_t gpio_port;
    uint8_t gpio_pin;

    switch(batCharger)
    {
        case BQ25798_1:
            gpio_port = GPIO_PORT_P2;
            gpio_pin = GPIO_PIN2;
            break;
        case BQ25798_2:
            gpio_port = GPIO_PORT_P5;
            gpio_pin = GPIO_PIN2;
            break;
        case BQ25798_3:
            gpio_port = GPIO_PORT_P6;
            gpio_pin = GPIO_PIN2;
            break;
        default:
            break;
    }

    GPIO_disableInterrupt(gpio_port, gpio_pin);
    GPIO_clearInterrupt(gpio_port, gpio_pin);
    GPIO_enableInterrupt(gpio_port, gpio_pin);

    return result;;
}

//*****************************************************************************
// See batCharger.h for details of how to use this function.
//*****************************************************************************
bool enableBatCharger
(
    uint8_t batCharger,
    uint8_t enableState
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;

    switch(batCharger)
    {
        case BQ25798_1:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN4;
            break;
        case BQ25798_2:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN4;
            break;
        case BQ25798_3:
            gpio_port = GPIO_PORT_P7;
            gpio_pin = GPIO_PIN2;
            break;
        default:
            break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(enableState)
    {
        case ENABLE_CHARGE:
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            break;
        case DISABLE_CHARGE:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            break;
        default:
            break;
    }
    return 0;
}

//*****************************************************************************
// See batCharger.h for details of how to use this function.
//*****************************************************************************
bool selectShipMode
(
    uint8_t batCharger,
    uint8_t enableState
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;

    switch(batCharger)
    {
        case BQ25798_1:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN5;
            break;
        case BQ25798_2:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN5;
            break;
        case BQ25798_3:
            gpio_port = GPIO_PORT_P7;
            gpio_pin = GPIO_PIN3;
            break;
        default:
            break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(enableState)
    {
        case ENABLE_SHIP_MODE:
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            break;
        case DISABLE_SHIP_MODE:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            break;
        default:
            break;
    }
    return 0;
}

//*****************************************************************************
// See batCharger.h for details of how to use this function.
//*****************************************************************************
bool enableCurrentLimiter
(
    uint8_t output_channel,
    uint8_t enable_state
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;
    switch(output_channel)
    {
        case BQ25798_1:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN6;
            break;
        case BQ25798_2:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN6;
            break;
        case BQ25798_3:
            gpio_port = GPIO_PORT_P7;
            gpio_pin = GPIO_PIN4;
            break;
        default:
            break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(enable_state)
    {
        case DISABLE_CURRENT_LIMIT:
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            break;
        case ENABLE_CURRENT_LIMIT:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            break;
        default:
            break;
    }
    return 0;
}

//*****************************************************************************
// See batCharger.h for details of how to use this function.
//*****************************************************************************
bool initBatCharger
(
    uint8_t batCharger
)
{
    bool result;
    switch(batCharger)
    {
        case BQ25798_1:
            //initChargerInterrupt(BQ25798_1);  // BQ25798 #1 Interrupt
            enableBatCharger(BQ25798_1, ENABLE_CHARGE);
            selectShipMode(BQ25798_1, DISABLE_SHIP_MODE);
            enableCurrentLimiter(BQ25798_1, ENABLE_CURRENT_LIMIT);

            result = SUCCESSFUL;
            break;
        case BQ25798_2:
            //initChargerInterrupt(BQ25798_2);  // BQ25798 #2 Interrupt
            enableBatCharger(BQ25798_2, DISABLE_CHARGE);
            selectShipMode(BQ25798_2, ENABLE_SHIP_MODE);
            enableCurrentLimiter(BQ25798_2, DISABLE_CURRENT_LIMIT);

            result = SUCCESSFUL;
            break;
        case BQ25798_3:
            //initChargerInterrupt(BQ25798_3);  // BQ25798 #3 Interrupt
            enableBatCharger(BQ25798_3, DISABLE_CHARGE);
            selectShipMode(BQ25798_3, ENABLE_SHIP_MODE);
            enableCurrentLimiter(BQ25798_3, DISABLE_CURRENT_LIMIT);

            result = SUCCESSFUL;
            break;
        default:
            result = FAILED;
            break;
    }

    //  # Set Vsys min as 12V  #  //
    setMinVsys(17000);
    //  # Set charging current limit as 1625 mA #  //
    setChargerOCP(700);
    //  # Set Vprechg to 71.4% of Vovp and Iprechg to 120 mA #  //
    setPreChargeParam(VBAT_LOWVOLTAGE_630MV,
                      200);
    //  # Set Iterm to 200 mA #  //
    setTerminationChargeParam(NOT_RESET_REGISTERS,
                              NOT_RESET_CHG_EN,
                              0);
    setChargerControl0Param(1, 0, 1, 0, 0, 0, 0, 0);
    //  # Set pack config to 4 cell in series #  //
    setRechargeParam(PACK_4S,
                     DEGLITCH_1024MS,
                     RECHARGE_THRESHOLD_200MV);
    //setChargerControl1Param(0x8F);
    //  # Set Thermal Regulation to 100C and Thermal Shutdown 120C #  //
    /*setTempControlParam(THERMAL_REG_100C,
                        THERMAL_SHUT_120C,
                        DISABLE_VBUS_PULLDOWN,
                        DISABLE_VAC1_PULLDOWN,
                        DISABLE_VAC2_PULLDOWN,
                        ACFET1_IDLE);*/
    //  # JEITA algorithm reduces the charging current during cold and hot temp #  //
    setNTCControl0Param(JEITA_VOVP_UNCHANGED,
                        JEITA_IOCP_UNCHANGED,
                        JEITA_IOCP_UNCHANGED);
    //  # Cool Temp is set to 10C and Warm Temp is set to 40C #  //
    setNTCControl1Param(TEMP_COOL_THRESHOLD_10C,
                        TEMP_WARM_THRESHOLD_55C,
                        TEMP_HOT_THRESHOLD_65C,
                        TEMP_COLD_THRESHOLD_MINUS_10C,
                        IGNORE_TEMP);
    //  # Enable Watchdog and PowerGood Interrupts from Charger #  //
    /*setChargerMask0(ENABLE_IINDPM_INT,
                    ENABLE_VINDPM_INT,
                    ENABLE_WD_INT,
                    ENABLE_POORSRC_INT,
                    ENABLE_PG_INT,
                    ENABLE_AC2_PRESENT_INT,
                    ENABLE_AC1_PRESENT_INT,
                    ENABLE_VBUS_PRESENT_INT);
    //  # Enable Charging, Vbus, Thermal Regulation, Bat Present Interrupts from Charger #  //
    setChargerMask1(ENABLE_CHARGING_STAT_INT,
                    ENABLE_ICO_STAT_INT,
                    ENABLE_VBUS_STAT_INT,
                    ENABLE_THERMAL_REG_INT,
                    ENABLE_VBAT_PRESENT_INT,
                    ENABLE_BC12_STAT_INT);
    //  # Enable Cold, Cool, Warm, Hot Interrupts from Charger #  //
    setChargerMask3(ENABLE_VBAT_LOW_OTG_INT,
                    ENABLE_TS_COLD_INT,
                    ENABLE_TS_COOL_INT,
                    ENABLE_TS_WARM_INT,
                    ENABLE_TS_HOT_INT);
    //  # Enable IBAT, VBUS_OVP, VBAT_OVP, IBUS_OCP, IBAT_OCP Interrupts from Charger #  //
    setChargerFaultMask0(ENABLE_IBAT_REG_INT,
                         ENABLE_VBUS_OVP_INT,
                         ENABLE_VBAT_OVP_INT,
                         ENABLE_IBUS_OCP_INT,
                         ENABLE_IBAT_OCP_INT,
                         ENABLE_CONVERTER_OCP_INT,
                         ENABLE_VAC2_OVP_INT,
                         ENABLE_VAC1_OVP_INT);
    //  # Enable VSYS_SHORT, VSYS_OVP, TSHUT Interrupts from Charger #  //
    setChargerFaultMask1(ENABLE_VSYS_SHORT_INT,
                         ENABLE_VSYS_OVP_INT,
                         ENABLE_OTG_OVP_INT,
                         ENABLE_OTG_UVP_INT,
                         ENABLE_TSHUT_INT);*/
    //  # Enable ADC, continuous mode, sampling rate 12bits, running average, new ADC conversion #  //
    setAdcControlParam(ENABLE_CHARGER_ADC,
                       CONTINUOUS_CONVERSION,
                       RESOLUTION_12BIT,
                       RUNNING_AVERAGE,
                       START_USING_NEW_VALUE);
    //  # Enable IBUS, IBAT, VBUS, VBAT, VSYS, TS, TDIE measurements #  //
    setAdcEnable0stat(ENABLE_IBUS_ADC,
                      ENABLE_IBAT_ADC,
                      ENABLE_VBUS_ADC,
                      ENABLE_VBAT_ADC,
                      ENABLE_VSYS_ADC,
                      ENABLE_BAT_TEMP_ADC,
                      ENABLE_DIE_TEMP_ADC);

    return result;
}
