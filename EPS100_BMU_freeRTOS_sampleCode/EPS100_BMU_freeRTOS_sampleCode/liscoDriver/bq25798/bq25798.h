/**
 * *****************************************************************************
 * 
 * @file bq25798.h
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

#ifndef __BQ25798_H_
#define __BQ25798_H_

#include "source/taskI2cManager.h"
#include "source/global.h"

typedef enum I2C_STATUS i2c_status_t;

/* Macro definitions for BQ25798 I2C address */
#define BQ25798_ADDRESS         0x6B

/* Macro definitions for BQ25798 registers */
#define MIN_SYS_VOLTAGE         0x00
#define CHARGE_VOLTAGE_LIM      0x01
#define CHARGE_CURRENT_LIM      0x03
#define IN_VOLTAGE_LIM          0x05
#define IN_CURRENT_LIM          0x06
#define PRECHARGE_CTRL          0x08
#define TERMINATION_CTRL        0x09
#define RECHARGE_CTRL           0x0A
#define VOTG_REGULATION         0x0B
#define IOTG_REGULATION         0x0D
#define TIMER_CTRL              0x0E
#define CHARGER_CTRL0           0x0F
#define CHARGER_CTRL1           0x10
#define CHARGER_CTRL2           0x11
#define CHARGER_CTRL3           0x12
#define CHARGER_CTRL4           0x13
#define CHARGER_CTRL5           0x14
#define MPPT_CTRL               0x15
#define TEMP_CTRL               0x16
#define NTC_CTRL0               0x17
#define NTC_CTRL1               0x18
#define ICO_CURRENT_LIM         0x19
#define CHARGER_STATUS0         0x1B
#define CHARGER_STATUS1         0x1C
#define CHARGER_STATUS2         0x1D
#define CHARGER_STATUS3         0x1E
#define CHARGER_STATUS4         0x1F
#define FAULT_STATUS0           0x20
#define FAULT_STATUS1           0x21
#define CHARGER_FLAG0           0x22
#define CHARGER_FLAG1           0x23
#define CHARGER_FLAG2           0x24
#define CHARGER_FLAG3           0x25
#define FAULT_FLAG0             0x26
#define FAULT_FLAG1             0x27
#define CHARGER_MASK0           0x28
#define CHARGER_MASK1           0x29
#define CHARGER_MASK2           0x2A
#define CHARGER_MASK3           0x2B
#define FAULT_MASK0             0x2C
#define FAULT_MASK1             0x2D
#define ADC_CTRL                0x2E
#define ADC_FUNCTION_DISABLE0   0x2F
#define ADC_FUNCTION_DISABLE1   0x30
#define IBUS_ADC                0x31
#define IBAT_ADC                0x33
#define VBUS_ADC                0x35
#define VAC1_ADC                0x37
#define VAC2_ADC                0x39
#define VBAT_ADC                0x3B
#define VSYS_ADC                0x3D
#define TS_ADC                  0x3F
#define TDIE_ADC                0x41
#define DPLUS_ADC               0x43
#define DMINUS_ADC              0x45
#define DPDM_DRIVER             0x47
#define PART_INFO               0x48

/* type definitions */
typedef enum {
    VBAT_LOWVOLTAGE_630MV = 0,
    VBAT_LOWVOLTAGE_2612MV = 1,
    VBAT_LOWVOLTAGE_2800MV = 2,
    VBAT_LOWVOLTAGE_3000MV = 3,
} vbat_lowVoltage_t;

typedef enum {
    NOT_RESET_REGISTERS = 0,
    RESET_REGISTERS = 1,
} termination_reset_t;

typedef enum {
    NOT_RESET_CHG_EN = 0,
    RESET_CHG_EN = 1,
} termination_charge_reset_t;

/* Macro definition of masks */
#define CHG_STAT_MASK   0xE0 // Bits 7-5
#define VBUS_STAT_MASK  0x0E // Bits 4-1

// Reg 0x0A bitfields
#define PACK_1S                     0x00 // Bits 7-6
#define PACK_2S                     0x40 // Bits 7-6
#define PACK_3S                     0x80 // Bits 7-6
#define PACK_4S                     0xC0 // Bits 7-6
#define DEGLITCH_64MS               0x00 // Bits 5-4
#define DEGLITCH_256MS              0x10 // Bits 5-4
#define DEGLITCH_1024MS             0x20 // Bits 5-4
#define DEGLITCH_2048MS             0x30 // Bits 5-4
#define RECHARGE_THRESHOLD_50MV     0x00 // Bits 3-0
#define RECHARGE_THRESHOLD_100MV    0x01 // Bits 3-0
#define RECHARGE_THRESHOLD_150MV    0x02 // Bits 3-0
#define RECHARGE_THRESHOLD_200MV    0x03 // Bits 3-0
#define RECHARGE_THRESHOLD_250MV    0x04 // Bits 3-0
#define RECHARGE_THRESHOLD_300MV    0x05 // Bits 3-0
#define RECHARGE_THRESHOLD_350MV    0x06 // Bits 3-0
#define RECHARGE_THRESHOLD_400MV    0x07 // Bits 3-0
#define RECHARGE_THRESHOLD_450MV    0x08 // Bits 3-0
#define RECHARGE_THRESHOLD_500MV    0x09 // Bits 3-0
#define RECHARGE_THRESHOLD_550MV    0x0A // Bits 3-0
#define RECHARGE_THRESHOLD_600MV    0x0B // Bits 3-0
#define RECHARGE_THRESHOLD_650MV    0x0C // Bits 3-0
#define RECHARGE_THRESHOLD_700MV    0x0D // Bits 3-0
#define RECHARGE_THRESHOLD_750MV    0x0E // Bits 3-0
#define RECHARGE_THRESHOLD_800MV    0x0F // Bits 3-0

void setAllChargersControl0Param(
    uint8_t reg_data, 
    volatile i2c_status_t* statuses
);

// I don't know why the i2c_BaseAddress_t causes compile error here, so use uint8_t instead. 
// or you can typedefine typedef enum TWI_PORT i2c_BaseAddress_t; in this file again.
// TODO: conbine the enableBatteryCharging() and setChargerControl0Param() to reduce code size.
void setChargerControl0Param(uint8_t reg_data, 
    uint8_t i2c_port, 
    volatile i2c_status_t* status
);

void setAllChargersControl1Param(
    volatile i2c_status_t* statuses
);

void setAllChargersMinVsys(
    uint16_t voltage, 
    volatile i2c_status_t* statuses
);

void setAllChargersOVP(
    uint16_t voltage, 
    volatile i2c_status_t* statuses
);

void setAllChargersOCP(
    uint16_t* current_limits, 
    volatile i2c_status_t* statuses
);

void setAllChargersPreChargeParam(
    uint8_t vbat_lowv_threshold, 
    uint16_t iprechg_limit, 
    volatile i2c_status_t* statuses
);

void setAllChargersTerminationChargeParam(
    uint8_t reg_rst, 
    uint8_t stop_wd_chg, 
    uint16_t iterm, 
    volatile i2c_status_t* statuses
);

void setAllChargersRechargeParam(
    uint8_t reg_data, 
    volatile i2c_status_t* statuses
);

void getAllChargersChargingStat(
    uint8_t* chg_stat_b0, 
    uint8_t* chg_stat_b1, 
    uint8_t* chg_stat_b2, 
    volatile i2c_status_t* statuses
);

void getAllChargersOCP(
    uint8_t* ocp_data_b0, 
    uint8_t* ocp_data_b1, 
    uint8_t* ocp_data_b2, 
    volatile i2c_status_t* statuses
);

#endif /* __BQ25798_H_ */
