/**
 * *****************************************************************************
 * 
 * @file bq25798.c
 * @brief 
 * @details 
 * @author Wayne Lee
 * @date 2025-09-25
 * @version 0.1
 * 
 * *****************************************************************************
 * @copyright Copyright (c) 2025 Liscotech. All rights reserved.
 * *****************************************************************************
 */

#include "liscoDriver/bq25798/bq25798.h"

#if DISPLAY_DEBUG_INFO == 1
    #pragma PERSISTENT (chg_stat_info)
    char *chg_stat_info[] = {
        "Not Charging",
        "Trickle Charge",
        "Pre-charge",
        "Fast charge (CC mode)",
        "Taper Charge (CV mode)",
        "Reserved",
        "Top-off Timer Active Charging",
        "Charge Termination Done"
    };
#endif


void setAllChargersControl0Param(uint8_t reg_data, volatile i2c_status_t* statuses)
{   
    uint8_t *reg_data_ptr[3] = {&reg_data, &reg_data, &reg_data};
    // Wrap the common write operation into a single function
    batch_write_i2c_buses(
        BQ25798_ADDRESS, 
        CHARGER_CTRL0, 
        reg_data_ptr, 
        1, 
        statuses
    );
}

void setAllChargersControl0Param_split(uint8_t *reg_data, volatile i2c_status_t* statuses)
{   
    uint8_t *reg_data_ptr[3] = {&reg_data[0], &reg_data[1], &reg_data[2]};
    // Wrap the common write operation into a single function
    batch_write_i2c_buses(
        BQ25798_ADDRESS, 
        CHARGER_CTRL0, 
        reg_data_ptr, 
        1, 
        statuses
    );
}

void getAllChargersControl0Param(
    uint8_t* data_b0, 
    uint8_t* data_b1, 
    uint8_t* data_b2, 
    volatile i2c_status_t* statuses
)
{
    batch_read_i2c_buses(
        BQ25798_ADDRESS, 
        CHARGER_CTRL0, 
        data_b0, 
        data_b1, 
        data_b2, 
        1,
        statuses
    );

#ifdef DISPLAY_DEBUG_INFO == 1
    uint8_t control0_param;
    /*
     * Range 50-5000mA
     * Bit Step Size : 10mA, Fixed Offset : 50mA
     */
    control0_param = *data_b0;
    printk("Charger 1 Control0 Param: 0x%02X", control0_param);
    if (control0_param & 0b00000001) printk("[EN_BACKUP] ");
    else printk("[DIS_BACKUP] ");
    if (control0_param & 0b00000010) printk("EN_TERM ");
    else printk("DIS_TERM ");
    if (control0_param & 0b00000100) printk("EN_HIZ ");
    else printk("DIS_HIZ ");
    if (control0_param & 0b00001000) printk("FORCE_ICON ");
    else printk("AUTO_ICOFF ");
    if (control0_param & 0b00010000) printk("EN_ICON ");
    else printk("DIS_ICON ");
    if (control0_param & 0b00100000) printk("EN_CHG ");
    else printk("DIS_CHG ");
    if (control0_param & 0b01000000) printk("FORCE_IBATDIS ");
    else printk("AUTO_IBATEN ");
    if (control0_param & 0b10000000) printk("EN_AUTO_IBATDIS ");
    else printk("DIS_AUTO_IBATDIS ");
    printk("\n");
#endif
}

void setAllChargersEnDisableCharging_split(
    uint8_t *en_dis_data,
    volatile i2c_status_t* statuses
)
{
    uint8_t Control0Param[3] = {0};
    uint8_t gpio_port;
    uint8_t gpio_pin;
    i2c_BaseAddress_t i2c_port;

    gpio_port = GPIO_PORT_P3;
    gpio_pin = GPIO_PIN4;
    i2c_port = CN28_B0_I2C;
    if(en_dis_data[0]) {
        Control0Param[0] = 0b10100010;
        GPIO_setAsOutputPin(gpio_port, gpio_pin);
        GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
    }
    else {
        Control0Param[0] = 0b10100110;
        GPIO_setAsOutputPin(gpio_port, gpio_pin);
        GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
    }
    
    gpio_port = GPIO_PORT_P4;
    gpio_pin = GPIO_PIN4;
    i2c_port = CN32_B1_I2C;
    if(en_dis_data[1]) {
        Control0Param[1] = 0b10100010;
        GPIO_setAsOutputPin(gpio_port, gpio_pin);
        GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
    }
    else {
        Control0Param[1] = 0b10100110;
        GPIO_setAsOutputPin(gpio_port, gpio_pin);
        GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
    }

    gpio_port = GPIO_PORT_P7;
    gpio_pin = GPIO_PIN2;
    i2c_port = CN42_B2_I2C;
    if(en_dis_data[2]) {
        Control0Param[2] = 0b10100010;
        GPIO_setAsOutputPin(gpio_port, gpio_pin);
        GPIO_setOutputHighOnPin(gpio_port, gpio_pin);
    }
    else {
        Control0Param[2] = 0b10100110;
        GPIO_setAsOutputPin(gpio_port, gpio_pin);
        GPIO_setOutputLowOnPin(gpio_port, gpio_pin);
    }
    setAllChargersControl0Param_split(Control0Param, statuses);
}

void setAllChargersControl1Param(volatile i2c_status_t* statuses)
{
    /* [7-6] VBUS_BACKUP    : 0h = 40%, 1h = 60%, 2h = 80% (default), 3h = 100% (VINDPM)
     * [5-4] VAC_OVP        : 0h = 26V, 1h = 22V, 2h = 12V, 3h = 7V (default)
     * [3]   WD_RST         : 0h = Normal (default), 1h = reset
     * [2-0] WATCHDOG       : 0h = Disable, 1h = .5s, 2h = 1s, 3h = 2s, 
     *                        4h = 20s, 5h = 40s (default), 6h = 80s, 7h = 160s
     */
    uint8_t reg_data = 0x9D; // Default value`
    uint8_t *reg_data_ptr[3] = {&reg_data, &reg_data, &reg_data};
    // Wrap the common write operation into a single function
    batch_write_i2c_buses(
        BQ25798_ADDRESS, 
        CHARGER_CTRL1, 
        reg_data_ptr, 
        sizeof(reg_data), 
        statuses
    );
}

void setAllChargersMinVsys(uint16_t voltage, volatile i2c_status_t* statuses)
{   
    if (voltage < 2500 || voltage > 16000) {
        // Handle error: voltage out of range
        return;
    }

    uint8_t value = (voltage - 2500) / 250;
    uint8_t reg_data = (value & 0x3F);

    uint8_t *reg_data_ptr[3] = {&reg_data, &reg_data, &reg_data};

    // Wrap the common write operation into a single function
    batch_write_i2c_buses(
        BQ25798_ADDRESS, 
        MIN_SYS_VOLTAGE, 
        reg_data_ptr,
        sizeof(reg_data), 
        statuses
    );
}

void setAllChargersOVP(uint16_t voltage, volatile i2c_status_t* statuses)
{   
    if (voltage < 3000 || voltage > 18800) {
        // Handle error: voltage out of range
        return;
    }

    uint8_t value = (voltage - 3000) / 10;
    uint8_t reg_data[2] = {((value >> 8) & 0x07), (value & 0xFF) };
    uint8_t *reg_data_ptr[3] = {reg_data, reg_data, reg_data};
    // Wrap the common write operation into a single function
    batch_write_i2c_buses(
        BQ25798_ADDRESS, 
        CHARGE_VOLTAGE_LIM, 
        reg_data_ptr,
        2,
        statuses
    );
}

void setAllChargersOCP(uint16_t current_lim[3], volatile i2c_status_t* statuses)
{   
    uint8_t *reg_data_ptr[3];
    uint8_t reg_data[3][2];
    size_t i;
    for (i = 0; i < 3; i++) {
        if (current_lim[i] < 50 || current_lim[i] > 5000) {
            // Handle error: current out of range
            return;
        }
        uint16_t reg_value = (current_lim[i] / 10) & 0x01FF;
        reg_data[i][0] = (reg_value >> 8) & 0xFF;
        reg_data[i][1] = reg_value & 0xFF;
        reg_data_ptr[i] = reg_data[i];
    }

    // Wrap the common write operation into a single function
    batch_write_i2c_buses(
        BQ25798_ADDRESS, 
        CHARGE_CURRENT_LIM, 
        reg_data_ptr, 
        2, 
        statuses
    );
}

void setAllChargersPreChargeParam(uint8_t vbat_lowv_threshold, uint16_t iprechg_limit, volatile i2c_status_t* statuses)
{   
    if (vbat_lowv_threshold > 3 
        || iprechg_limit < 40 
        || iprechg_limit > 2000
    ) 
    {
        // Invalid values, do not proceed
        return;
    }

    // Calculate the register value for VBAT_LOWV
    uint8_t vbat_lowv = vbat_lowv_threshold & 0x03;
    // Calculate the register value for IPRECHG
    uint8_t iprechg = (iprechg_limit / 40) & 0x3F;
    // Combine the VBAT_LOWV and IPRECHG values into a single byte
    uint8_t reg_data = (vbat_lowv << 6) | iprechg;
    uint8_t *reg_data_ptr[3] = {&reg_data, &reg_data, &reg_data};

    // Wrap the common write operation into a single function
    batch_write_i2c_buses(
        BQ25798_ADDRESS, 
        PRECHARGE_CTRL, 
        reg_data_ptr, 
        1,
        statuses
    );
}

void setAllChargersTerminationChargeParam(uint8_t reg_rst, uint8_t stop_wd_chg, uint16_t iterm, volatile i2c_status_t* statuses)
{   
    if (reg_rst > 1 || stop_wd_chg > 1 || iterm < 40 || iterm > 1000) {
        // Invalid values, do not proceed
        return;
    }

    uint8_t reg_data = ((reg_rst & 0x01) << 6) 
        | ((stop_wd_chg & 0x01) << 5) 
        | ((iterm / 40) & 0x1F);

    uint8_t *reg_data_ptr[3] = {&reg_data, &reg_data, &reg_data};

    // Wrap the common write operation into a single function
    batch_write_i2c_buses(
        BQ25798_ADDRESS, 
        TERMINATION_CTRL, 
        reg_data_ptr, 
        1, 
        statuses
    );
}

void setAllChargersRechargeParam(uint8_t reg_data, volatile i2c_status_t* statuses)
{   
    uint8_t *reg_data_ptr[3] = {&reg_data, &reg_data, &reg_data};

    // Wrap the common write operation into a single function
    batch_write_i2c_buses(
        BQ25798_ADDRESS, 
        TERMINATION_CTRL, 
        reg_data_ptr, 
        1, 
        statuses
    );
}

void getAllChargersOCP(
    uint8_t* ocp_data_b0, 
    uint8_t* ocp_data_b1, 
    uint8_t* ocp_data_b2, 
    volatile i2c_status_t* statuses
)
{
    batch_read_i2c_buses(
        BQ25798_ADDRESS, 
        CHARGE_CURRENT_LIM, 
        ocp_data_b0, 
        ocp_data_b1, 
        ocp_data_b2, 
        2, // Read 2 bytes (big-endian)
        statuses
    );

#ifdef DISPLAY_DEBUG_INFO == 1
    uint16_t ocp_value;
    /*
     * Range 50-5000mA
     * Bit Step Size : 10mA, Fixed Offset : 50mA
     */
    ocp_value = (ocp_data_b0[0] << 8) | ocp_data_b0[1];
    printk(KERN_DEBUG "Charger 1 OCP = %u\n", ocp_value * 10);
    ocp_value = (ocp_data_b1[0] << 8) | ocp_data_b1[1];
    printk(KERN_DEBUG "Charger 2 OCP = %u\n", ocp_value * 10);
    ocp_value = (ocp_data_b2[0] << 8) | ocp_data_b2[1];
    printk(KERN_DEBUG "Charger 3 OCP = %u\n", ocp_value * 10);
#endif
}

void getAllChargersChargingStat(
    uint8_t* chg_stat_b0, 
    uint8_t* chg_stat_b1, 
    uint8_t* chg_stat_b2, 
    volatile i2c_status_t* statuses
)
{
    if (!chg_stat_b0 || !chg_stat_b1 || !chg_stat_b2 || !statuses) return;

    uint8_t raw_status_b0, raw_status_b1, raw_status_b2;

    batch_read_i2c_buses(BQ25798_ADDRESS, CHARGER_STATUS1, &raw_status_b0, &raw_status_b1, &raw_status_b2, 1, statuses);

    // Handle the results
    uint8_t* raw_buffers[] = {&raw_status_b0, &raw_status_b1, &raw_status_b2};
    uint8_t* output_params[] = {chg_stat_b0, chg_stat_b1, chg_stat_b2};

    size_t i;
    for (i = 0; i < 3; i++) {
        if (statuses[i] == I2C_STATUS_SUCCESS) {
            *output_params[i] = (*raw_buffers[i] & CHG_STAT_MASK) >> 5;
#if DISPLAY_DEBUG_INFO == 1
            printk(KERN_DEBUG "Bus %d CHG_STAT = %s\n", 
                i+1, chg_stat_info[*output_params[i]]);
#endif
        } else {
            *output_params[i] = 0xFF; 
        }
    }
}
