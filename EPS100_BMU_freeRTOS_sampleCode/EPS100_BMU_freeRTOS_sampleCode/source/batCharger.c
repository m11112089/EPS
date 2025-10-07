/*
 * bmu_bq25798.c
 *
 *  Created on: Sep 6, 2023
 *      Author: bensh
 */

//*****************************************************************************
// List of Includes
//*****************************************************************************
#include <batCharger.h>

//*****************************************************************************
// See bmu_bq25798.h for details of how to use this function.
//*****************************************************************************
uint8_t batChargerInit(void)
{
    volatile i2c_status_t statuses[3];
    
    uint8_t result = 0;
    i2c_BaseAddress_t i2c_port;
    uint16_t charge_current_lim[3] = {0};

    charge_current_lim[0] = (bmuConfig.pack1_currentLimit_Msb << 8) | bmuConfig.pack1_currentLimit_Lsb;
    charge_current_lim[1] = (bmuConfig.pack2_currentLimit_Msb << 8) | bmuConfig.pack2_currentLimit_Lsb;
    charge_current_lim[2] = (bmuConfig.pack3_currentLimit_Msb << 8) | bmuConfig.pack3_currentLimit_Lsb;

    /* Settings of BQ25798 charger */
    //  # Select I2C bus interface for BQ25798 #  //
    //batChargerInterfaceInit(BQ25798_1);
    //  # Set Vsys min as 12V  #  //
    setAllChargersMinVsys(12000, statuses);
    //  # Set VREG as 16.8V  #  //
    setAllChargersOVP(16800, statuses);
    //  # Set Vprechg to 71.4% of Vovp and Iprechg to 120 mA #  //
    setAllChargersPreChargeParam(VBAT_LOWVOLTAGE_3000MV, 120, statuses);
    //  # Set Iterm to 80 mA and do not reset the charger #  //
    setAllChargersTerminationChargeParam(NOT_RESET_REGISTERS, NOT_RESET_CHG_EN, 80, statuses);
    //  # Enable chargers #  move to enableBatteryCharging()//
    // setAllChargersControl0Param(0b10100010, statuses);
    //  # Set pack config to 4 cell in series #  //
    setAllChargersRechargeParam(PACK_4S | DEGLITCH_1024MS | RECHARGE_THRESHOLD_200MV, statuses);
    //  # Set charging current limit as configuration #  //
    setAllChargersOCP(charge_current_lim, statuses);
    //setChargerControl1Param(0x8F);
    //  # Set Thermal Regulation to 100C and Thermal Shutdown 120C #  //
    /*setTempControlParam(THERMAL_REG_100C,
                        THERMAL_SHUT_120C,
                        DISABLE_VBUS_PULLDOWN,
                        DISABLE_VAC1_PULLDOWN,
                        DISABLE_VAC2_PULLDOWN,
                        ACFET1_IDLE);*/
//     //  # JEITA algorithm reduces the charging current during cold and hot temp #  //
//     setNTCControl0Param(i2c_port, JEITA_VOVP_UNCHANGED,
//                         JEITA_IOCP_UNCHANGED,
//                         JEITA_IOCP_UNCHANGED);
//     //  # Cool Temp is set to 10C and Warm Temp is set to 40C #  //
//     setNTCControl1Param(i2c_port, TEMP_COOL_THRESHOLD_10C,
//                         TEMP_WARM_THRESHOLD_55C,
//                         TEMP_HOT_THRESHOLD_65C,
//                         TEMP_COLD_THRESHOLD_MINUS_10C,
//                         IGNORE_TEMP);
//     //  # Enable Watchdog and PowerGood Interrupts from Charger #  //
//     /*setChargerMask0(ENABLE_IINDPM_INT,
//                     ENABLE_VINDPM_INT,
//                     ENABLE_WD_INT,
//                     ENABLE_POORSRC_INT,
//                     ENABLE_PG_INT,
//                     ENABLE_AC2_PRESENT_INT,
//                     ENABLE_AC1_PRESENT_INT,
//                     ENABLE_VBUS_PRESENT_INT);
//     //  # Enable Charging, Vbus, Thermal Regulation, Bat Present Interrupts from Charger #  //
//     setChargerMask1(ENABLE_CHARGING_STAT_INT,
//                     ENABLE_ICO_STAT_INT,
//                     ENABLE_VBUS_STAT_INT,
//                     ENABLE_THERMAL_REG_INT,
//                     ENABLE_VBAT_PRESENT_INT,
//                     ENABLE_BC12_STAT_INT);
//     //  # Enable Cold, Cool, Warm, Hot Interrupts from Charger #  //
//     setChargerMask3(ENABLE_VBAT_LOW_OTG_INT,
//                     ENABLE_TS_COLD_INT,
//                     ENABLE_TS_COOL_INT,
//                     ENABLE_TS_WARM_INT,
//                     ENABLE_TS_HOT_INT);
//     //  # Enable IBAT, VBUS_OVP, VBAT_OVP, IBUS_OCP, IBAT_OCP Interrupts from Charger #  //
//     setChargerFaultMask0(ENABLE_IBAT_REG_INT,
//                          ENABLE_VBUS_OVP_INT,
//                          ENABLE_VBAT_OVP_INT,
//                          ENABLE_IBUS_OCP_INT,
//                          ENABLE_IBAT_OCP_INT,
//                          ENABLE_CONVERTER_OCP_INT,
//                          ENABLE_VAC2_OVP_INT,
//                          ENABLE_VAC1_OVP_INT);
//     //  # Enable VSYS_SHORT, VSYS_OVP, TSHUT Interrupts from Charger #  //
//     setChargerFaultMask1(ENABLE_VSYS_SHORT_INT,
//                          ENABLE_VSYS_OVP_INT,
//                          ENABLE_OTG_OVP_INT,
//                          ENABLE_OTG_UVP_INT,
//                          ENABLE_TSHUT_INT);*/
//     //  # Enable ADC, continuous mode, sampling rate 12bits, running average, new ADC conversion #  //
//     setAdcControlParam(i2c_port, ENABLE_CHARGER_ADC,
//                        CONTINUOUS_CONVERSION,
//                        RESOLUTION_12BIT,
//                        RUNNING_AVERAGE,
//                        START_USING_NEW_VALUE);
//     //  # Enable IBUS, IBAT, VBUS, VBAT, VSYS, TS, TDIE measurements #  //
//     setAdcEnable0stat(i2c_port, ENABLE_IBUS_ADC,
//                       ENABLE_IBAT_ADC,
//                       ENABLE_VBUS_ADC,
//                       ENABLE_VBAT_ADC,
//                       ENABLE_VSYS_ADC,
//                       ENABLE_BAT_TEMP_ADC,
//                       ENABLE_DIE_TEMP_ADC);

//     //  # MCU initialize BQ25798 pins #  //
// //    enableBatteryCharging(CHARGER_1, ENABLE_CHARGE);
// //    selectShipMode(CHARGER_1, DISABLE_SHIP_MODE);
// //    enableCurrentLimiter(CHARGER_1, ENABLE_CURRENT_LIMIT);

    return result;
}

//*****************************************************************************
// See bmu_bq25798.h for details of how to use this function.
//*****************************************************************************
uint8_t enableCurrentLimiter
(
    uint8_t charger,
    uint8_t currentLimitState
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;

    switch(charger)
    {
        case CHARGER_1:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN6;
            break;
        case CHARGER_2:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN6;
            break;
        case CHARGER_3:
            gpio_port = GPIO_PORT_P7;
            gpio_pin = GPIO_PIN4;
            break;
        default:
            break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(currentLimitState)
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
// See bmu_bq25798.h for details of how to use this function.
//*****************************************************************************
uint8_t selectShipMode
(
    uint8_t charger,
    uint8_t shipModeState
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;

    switch(charger)
    {
        case CHARGER_1:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN5;
            break;
        case CHARGER_2:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN5;
            break;
        case CHARGER_3:
            gpio_port = GPIO_PORT_P7;
            gpio_pin = GPIO_PIN3;
            break;
        default:
            break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(shipModeState)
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

uint8_t enableCN21(uint8_t state) {
    uint8_t gpio_port = GPIO_PORT_P6;
    uint8_t gpio_pin = GPIO_PIN3;

    GPIO_setAsOutputPin(GPIO_PORT_P6, gpio_pin);

    switch(state)
    {
        case ENABLE_INPUT_CN21:
            GPIO_setOutputLowOnPin(GPIO_PORT_P6, GPIO_PIN3);
            break;
        case DISABLE_INPUT_CN21:
            GPIO_setOutputHighOnPin(GPIO_PORT_P6, GPIO_PIN3);
            break;
        default:
            break;
    }
}

//*****************************************************************************
// See bmu_bq25798.h for details of how to use this function.
// TODO: combine with setAllChargersControl0Param()
//*****************************************************************************
uint8_t enableBatteryCharging
(
    uint8_t charger,
    uint8_t chargingState
)
{
    uint8_t gpio_port;
    uint8_t gpio_pin;
    i2c_BaseAddress_t i2c_port;
    volatile i2c_status_t* status;

    switch(charger)
    {
        case CHARGER_1:
            gpio_port = GPIO_PORT_P3;
            gpio_pin = GPIO_PIN4;
            i2c_port = CN28_B0_I2C;
            break;
        case CHARGER_2:
            gpio_port = GPIO_PORT_P4;
            gpio_pin = GPIO_PIN4;
            i2c_port = CN32_B1_I2C;
            break;
        case CHARGER_3:
            gpio_port = GPIO_PORT_P7;
            gpio_pin = GPIO_PIN2;
            i2c_port = CN42_B2_I2C;
            break;
        default:
            break;
    }

    GPIO_setAsOutputPin(gpio_port, gpio_pin);

    switch(chargingState)
    {
        case ENABLE_CHARGE:
            GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
            setChargerControl0Param(0b10100010, i2c_port, NULL);
            // printk(KERN_DEBUG "enable charger %d\n", charger);
            break;
        case DISABLE_CHARGE:
            GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
            setChargerControl0Param(0b10100110, i2c_port, NULL);
            // printk(KERN_DEBUG "disable charger %d\n", charger);
            break;
        default:
            break;
    }
    return 0;
}
