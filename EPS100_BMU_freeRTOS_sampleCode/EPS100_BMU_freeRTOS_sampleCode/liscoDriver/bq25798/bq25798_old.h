// /*
//  * bq25798.h
//  *
//  *  Created on: May 29, 2023
//  *      Author: bensh
//  */

// #ifndef BQ25798_H_
// #define BQ25798_H_

// /******************************************************************************
//  * INCLUDES
//  *****************************************************************************/

// #include <global.h>
// #include "liscoDriver/msp430_i2c.h"
// #include "source/taskI2cManager.h"
// typedef enum TWI_PORT i2c_BaseAddress_t;
// typedef enum I2C_STATUS i2c_status_t;
// // 
// typedef struct telemetry_packet{
//     uint8_t packet_length;
//     uint8_t* data_field;
//     uint16_t crc;
// } tm_packet;

// typedef struct uint8_t_2bytes{
//     uint8_t byte_1;
//     uint8_t byte_2;
// } uint8_t_2byte;

// /******************************************************************************
//  * DEFINES
//  *****************************************************************************/

// #define BQ25798_ADDRESS         0x6B // 0x6B

// #define MIN_SYS_VOLTAGE         0x00
// #define CHARGE_VOLTAGE_LIM      0x01
// #define CHARGE_CURRENT_LIM      0x03
// #define IN_VOLTAGE_LIM          0x05
// #define IN_CURRENT_LIM          0x06
// #define PRECHARGE_CTRL          0x08
// #define TERMINATION_CTRL        0x09
// #define RECHARGE_CTRL           0x0A
// #define VOTG_REGULATION         0x0B
// #define IOTG_REGULATION         0x0D
// #define TIMER_CTRL              0x0E
// #define CHARGER_CTRL0           0x0F
// #define CHARGER_CTRL1           0x10
// #define CHARGER_CTRL2           0x11
// #define CHARGER_CTRL3           0x12
// #define CHARGER_CTRL4           0x13
// #define CHARGER_CTRL5           0x14
// #define MPPT_CTRL               0x15
// #define TEMP_CTRL               0x16
// #define NTC_CTRL0               0x17
// #define NTC_CTRL1               0x18
// #define ICO_CURRENT_LIM         0x19
// #define CHARGER_STATUS0         0x1B
// #define CHARGER_STATUS1         0x1C
// #define CHARGER_STATUS2         0x1D
// #define CHARGER_STATUS3         0x1E
// #define CHARGER_STATUS4         0x1F
// #define FAULT_STATUS0           0x20
// #define FAULT_STATUS1           0x21
// #define CHARGER_FLAG0           0x22
// #define CHARGER_FLAG1           0x23
// #define CHARGER_FLAG2           0x24
// #define CHARGER_FLAG3           0x25
// #define FAULT_FLAG0             0x26
// #define FAULT_FLAG1             0x27
// #define CHARGER_MASK0           0x28
// #define CHARGER_MASK1           0x29
// #define CHARGER_MASK2           0x2A
// #define CHARGER_MASK3           0x2B
// #define FAULT_MASK0             0x2C
// #define FAULT_MASK1             0x2D
// #define ADC_CTRL                0x2E
// #define ADC_FUNCTION_DISABLE0   0x2F
// #define ADC_FUNCTION_DISABLE1   0x30
// #define IBUS_ADC                0x31
// #define IBAT_ADC                0x33
// #define VBUS_ADC                0x35
// #define VAC1_ADC                0x37
// #define VAC2_ADC                0x39
// #define VBAT_ADC                0x3B
// #define VSYS_ADC                0x3D
// #define TS_ADC                  0x3F
// #define TDIE_ADC                0x41
// #define DPLUS_ADC               0x43
// #define DMINUS_ADC              0x45
// #define DPDM_DRIVER             0x47
// #define PART_INFO               0x48

// /* Asynchronous I2C operations */
// void setAllChargersControl1Param(void);
// void getAllChargersOCP(
//     uint8_t ocp_data_b0[2], 
//     uint8_t ocp_data_b1[2], 
//     uint8_t ocp_data_b2[2], 
//     volatile i2c_status_t* statuses
// );
// void getAllChargersChargingStat(
//     uint8_t* chg_stat_b0,
//     uint8_t* chg_stat_b1,
//     uint8_t* chg_stat_b2,
//     volatile i2c_status_t* statuses
// );


// /******************************************************************************
//  * FUNCTIONS
//  *****************************************************************************/

// //*****************************************************************************
// // Battery Charger Select
// //
// // @brief BQ25798 slave address is fixed however, each BQ25798 is connect to
// // different I2C interface bus.
// // @param batChargerSelect Select the target BQ25798 (battery_charger_list)
// // @return NONE
// //*****************************************************************************
// void batChargerInterfaceInit(i2c_BaseAddress_t bus, uint8_t batChargerSelect);

// //*****************************************************************************
// // Read configured minimal Vsys value
// //
// // @brief BQ25798 will keep Vsys output voltage at least to the minimal
// // configured value. At power cycle vSysMin is automatically configured to:
// //
// // - [1s] :: 3.5V
// // - [2s] :: 7V
// // - [3s] :: 9V
// // - [4s] :: 12V
// //
// // @param NONE
// // @return vSysMin value
// //*****************************************************************************
// uint8_t* getMinVsys
// (i2c_BaseAddress_t bus);

// //*****************************************************************************
// // Set a new minimal Vsys value
// //
// // @brief BQ25798 will keep Vsys output voltage at least to the minimal
// // configured value. At power cycle vSysMin is automatically configured to:
// //
// // - [1s] :: 3.5V
// // - [2s] :: 7V
// // - [3s] :: 9V
// // - [4s] :: 12V
// //
// // @param the desired new Vsys min value (range: 2500-16000 mV with 250mV of
// // voltage step. e.g. 2750mV or 10250mV).
// // @return NONE
// //*****************************************************************************
// void setMinVsys(i2c_BaseAddress_t bus, uint16_t voltage);

// //*****************************************************************************
// // Set charger OVP value
// //
// // @brief Returns Charge Voltage Limit. At power cycle OVP is automatically
// // configured to:
// //
// // - [1s] 4.2V
// // - [2s] 8.4V
// // - [3s] 12.6V
// // - [4s] 16.8V
// //
// // @param the desired new Vsys min value (range: 2500-16000 mV with 250mV of
// // voltage step. e.g. 2750mV or 10250mV).
// // @return NONE
// //*****************************************************************************
// uint8_t* getChargerOVP(i2c_BaseAddress_t bus);

// void setChargerOVP(i2c_BaseAddress_t bus, uint16_t voltage);

// //*****************************************************************************
// // Get charger OCP value
// //
// // @brief Returns Charge Current Limit.
// // @param NONE
// // @return ICHG value
// //*****************************************************************************
// uint8_t* getChargerOCP(i2c_BaseAddress_t bus);

// //*****************************************************************************
// // Set charger OCP value
// //
// // @brief Sets Charge Current Limit.
// // @param the desired current limit in mA (offset = 0mA, with step of 10mA)
// // @return NONE
// //*****************************************************************************
// void setChargerOCP(i2c_BaseAddress_t bus, uint16_t current_limit);

// /******************************************************************************
//  * @brief Returns USB Input Voltage Limit [7-0 bits]
//  * @param register address 0x05
//  * @return Input Voltage Limit
//  */
// uint8_t* getVindpmLimit(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns USB Charge Current Limit  [8-0 bits]
//  * @param register address 0x06
//  * @return Input Current Limit
//  */
// uint8_t* getIindpmLimit(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns VBAT_LOWV Threshold and IPRECHG Current Limit
//  * @param register address 0x08 (VBAT_LOWV and IPRECHG register address)
//  * @return None
//  */
// uint8_t* getPreChargeParam(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Writes VBAT_LOWV Threshold and IPRECHG Current Limit to a register
//  * @param vbat_lowv_threshold VBAT_LOWV threshold value (0-3)
//  * @param iprechg_limit IPRECHG current limit (in mA)
//  */
// typedef enum {
//     VBAT_LOWVOLTAGE_630MV = 0,
//     VBAT_LOWVOLTAGE_2612MV = 1,
//     VBAT_LOWVOLTAGE_2800MV = 2,
//     VBAT_LOWVOLTAGE_3000MV = 3,
// } vbat_lowVoltage_t;

// void setPreChargeParam
// (
//     i2c_BaseAddress_t bus,
//     uint8_t vbat_lowv_threshold,
//     uint16_t iprechg_limit
// );

// /******************************************************************************
//  * @brief Returns REG_RST, STOP_WD_CHG, and ITERM values
//  * @param register address 0x09 (register address)
//  * @return None
//  */
// uint8_t* getTerminationChargeParam(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Writes REG_RST, STOP_WD_CHG, and ITERM values to a register
//  * @param reg_rst REG_RST value (0 or 1)
//  * @param stop_wd_chg STOP_WD_CHG value (0 or 1)
//  * @param iterm ITERM value (in mA)
//  */
// typedef enum {
//     NOT_RESET_REGISTERS = 0,
//     RESET_REGISTERS = 1,
// } termination_reset_t;

// typedef enum {
//     NOT_RESET_CHG_EN = 0,
//     RESET_CHG_EN = 1,
// } termination_charge_reset_t;

// void setTerminationChargeParam
// (
//     i2c_BaseAddress_t bus,
//     uint8_t reg_rst,
//     uint8_t stop_wd_chg,
//     uint16_t iterm
// );

// /******************************************************************************
//  * @brief Returns Re-Charge Control
//  * @param register address 0x0A
//  * @return recharge deglich time and threshold
//  */
// uint8_t* getRechargeParam(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Writes Re-Charge Control to a register
//  * @param cell CELL value (0-3)
//  * @param trechg TRECHG value (0-3)
//  * @param vrechg VRECHG value (0-15)
//  */
// typedef enum {
//     PACK_1S = 0,
//     PACK_2S = 1,
//     PACK_3S = 2,
//     PACK_4S = 3,
// } cell_config_t;

// typedef enum {
//     DEGLITCH_64MS = 0,
//     DEGLITCH_256MS = 1,
//     DEGLITCH_1024MS = 2,
//     DEGLITCH_2048MS = 3,
// } recharge_deglitch_t;

// typedef enum {
//     RECHARGE_THRESHOLD_50MV = 0,
//     RECHARGE_THRESHOLD_100MV = 1,
//     RECHARGE_THRESHOLD_150MV = 2,
//     RECHARGE_THRESHOLD_200MV = 3,
//     RECHARGE_THRESHOLD_250MV = 4,
//     RECHARGE_THRESHOLD_300MV = 5,
//     RECHARGE_THRESHOLD_350MV = 6,
//     RECHARGE_THRESHOLD_400MV = 7,
//     RECHARGE_THRESHOLD_450MV = 8,
//     RECHARGE_THRESHOLD_500MV = 9,
//     RECHARGE_THRESHOLD_550MV = 10,
//     RECHARGE_THRESHOLD_600MV = 11,
//     RECHARGE_THRESHOLD_650MV = 12,
//     RECHARGE_THRESHOLD_700MV = 13,
//     RECHARGE_THRESHOLD_750MV = 14,
//     RECHARGE_THRESHOLD_800MV = 15,
// } recharge_threshold_t;

// void setRechargeParam
// (
//     i2c_BaseAddress_t bus,
//     uint8_t cell,
//     uint8_t trechg,
//     uint8_t vrechg
// );

// /******************************************************************************
//  * @brief Returns VOTG regulation [10-0 bits]
//  * @param register address 0x0B
//  * @return OTG mode voltage
//  */
// uint8_t* getVOTGregulation(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Return IOTG regulation [6-0 bits]
//  * @param register address 0X0D
//  * @return OTG mode current
//  */
// uint8_t* getIOTGregulation(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Return the timer configuration of each charging step.
//  * @param register address 0X0E
//  * @return timer configuration
//  */
// uint8_t* getTimerParam(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG0F_Charger_Control_0 register
//  * @param register address 0x0F
//  * @param FORCE_IBATDIS Force battery discharging current (6)
//  * @param EN_CHG Charger Enable Configuration (5)
//  * @param EN_ICO Input Current Optimizer (ICO) Enable (4)
//  * @param FORCE_ICO Force start input current optimizer (ICO) (3)
//  * @param EN_HIZ Enable HIZ mode (2)
//  * @param EN_TERM Enable termination (1)
//  * @param EN_BACKUP Enable backup mode (0)
//  * @return Register value
//  */
// uint8_t* getChargerControl0Param(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Writes REG0F_Charger_Control_0 to a register
//  * @param EN_AUTO_IBATDIS Enable auto battery discharging during battery OVP fault (7)
//  * @param FORCE_IBATDIS Force battery discharging current (6)
//  * @param EN_CHG Charger Enable Configuration (5)
//  * @param EN_ICO Input Current Optimizer (ICO) Enable (4)
//  * @param FORCE_ICO Force start input current optimizer (ICO) (3)
//  * @param EN_HIZ Enable HIZ mode (2)
//  * @param EN_TERM Enable termination (1)
//  * @param EN_BACKUP Enable backup mode (0)
//  */
// void setChargerControl0Param
// (
//     i2c_BaseAddress_t bus,
//     uint8_t EN_AUTO_IBATDIS,
//     uint8_t FORCE_IBATDIS,
//     uint8_t EN_CHG,
//     uint8_t EN_ICO,
//     uint8_t FORCE_ICO,
//     uint8_t EN_HIZ,
//     uint8_t EN_TERM,
//     uint8_t EN_BACKUP
// );

// /******************************************************************************
//  * @brief Returns content of REG10_Charger_Control_1 register
//  * @param register address REG10_Charger_Control_1
//  * @return Register value
//  */
// uint8_t* getChargerControl1Param(i2c_BaseAddress_t bus);
// void setChargerControl1Param(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG11_Charger_Control_2 register
//  * @param register address REG11_Charger_Control_2
//  * @return Register value
//  */
// uint8_t* getChargerControl2Param(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG12_Charger_Control_3 register
//  * @param register address REG12_Charger_Control_3
//  * @return Register value
//  */
// uint8_t* getChargerControl3Param(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG13_Charger_Control_4 register
//  * @param register address REG13_Charger_Control_4
//  * @return Register value
//  */
// uint8_t* getChargerControl4Param(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG14_Charger_Control_5 register
//  * @param register address REG14_Charger_Control_5
//  * @return Register value
//  */
// uint8_t* getChargerControl5Param(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG15_MPPT_Control register
//  * @param register address REG15_MPPT_Control
//  * @return Register value
//  */
// uint8_t* getMPPTParam(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG16_Temperature_Control register
//  * @param register address REG16_Temperature_Control
//  * @return Register value
//  */
// uint8_t* getTempControlParam(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Writes REG16_Temperature_Control to a register
//  * @param TREG CELL value (0-3)
//  * @param TSHUT TRECHG value (0-3)
//  * @param VBUS_PD_EN VRECHG value (0-15)
//  * @param VAC1_PD_EN VRECHG value (0-15)
//  * @param VAC2_PD_EN VRECHG value (0-15)
//  * @param BKUP_ACFET1_ON VRECHG value (0-15)
//  */
// typedef enum {
//     THERMAL_REG_60C = 0,
//     THERMAL_REG_80C = 1,
//     THERMAL_REG_100C = 2,
//     THERMAL_REG_120C = 3,
// } thermal_regulation_t;

// typedef enum {
//     THERMAL_SHUT_150C = 0,
//     THERMAL_SHUT_130C = 1,
//     THERMAL_SHUT_120C = 2,
//     THERMAL_SHUT_85C = 3,
// } thermal_shutdown_t;

// typedef enum {
//     DISABLE_VBUS_PULLDOWN = 0,
//     ENABLE_VBUS_PULLDOWN = 1,
// } vbus_pulldown_t;

// typedef enum {
//     DISABLE_VAC1_PULLDOWN = 0,
//     ENABLE_VAC1_PULLDOWN = 1,
// } vac1_pulldown_t;

// typedef enum {
//     DISABLE_VAC2_PULLDOWN = 0,
//     ENABLE_VAC2_PULLDOWN = 1,
// } vac2_pulldown_t;

// typedef enum {
//     ACFET1_IDLE = 0,
//     ACFET1_TURNON = 1,
// } acfet1_enable_t;

// void setTempControlParam
// (
//     i2c_BaseAddress_t bus,
//     uint8_t tReg,
//     uint8_t tShut,
//     uint8_t vbus_Pd_En,
//     uint8_t vac1_Pd_En,
//     uint8_t vac2_Pd_En,
//     uint8_t bkup_Acfet1_On
// );

// /******************************************************************************
//  * @brief Returns content of REG17_NTC_Control_0 register
//  * @param register address REG17_NTC_Control_0
//  * @return Register value
//  */
// uint8_t* getNTCControl0Param(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Writes REG17_NTC_Control_0 to a register
//  * @param JEITA_VSET_2 JEITA high temperature range (TWARN THOT)charge voltage setting(7-5)
//  * @param JEITA_ISETH_1  JEITA high temperature range (TWARN THOT)charge current setting(4-3)
//  * @param JEITA_ISETC_1 JEITA low temperature range (TCOLD TCOOL) charge current setting (2-1)
//  * @param RESERVED RESERVED (0)
//  */
// typedef enum {
//     JEITA_CHG_SUSPEND = 0,
//     JEITA_VOVP_MINUS_800MV = 1,
//     JEITA_VOVP_MINUS_600MV = 2,
//     JEITA_VOVP_MINUS_400MV = 3,
//     JEITA_VOVP_MINUS_300MV = 4,
//     JEITA_VOVP_MINUS_200MV = 5,
//     JEITA_VOVP_MINUS_100MV = 6,
//     JEITA_VOVP_UNCHANGED = 7
// } jeita_vovp_t;

// typedef enum {
//     JEITA_20PERCENTAGE_IOCP = 1,
//     JEITA_40PERCENTAGE_IOCP = 2,
//     JEITA_IOCP_UNCHANGED = 3,
// } jeita_vocp_t;

// void setNTCControl0Param
// (
//     i2c_BaseAddress_t bus,
//     uint8_t jeitaVset,
//     uint8_t jeita_IsetHot,
//     uint8_t jeita_IsetCold
// );

// /******************************************************************************
//  * @brief Returns content of REG18_NTC_Control_1 register
//  * @param register address REG18_NTC_Control_1
//  * @return Register value
//  */
// uint8_t* getNTCControl1Param(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Writes REG18_NTC_Control_1 to a register
//  * @param TS_COOL_1 JEITA VT2 comparator voltage rising thresholds as a percentage of REGN(7-6)
//  * @param TS_WARM_1  JEITA VT3 comparator voltage falling thresholds as a percentage of REGN(5-4)
//  * @param BHOT_1 OTG mode TS HOT temperature threshold (3-2)
//  * @param BCOLD OTG mode TS COLD temperature threshold (1)
//  * @param TS_IGNORE Ignore the TS feedback (0)
//  */

// typedef enum {
//     TEMP_COOL_THRESHOLD_5C = 0,
//     TEMP_COOL_THRESHOLD_10C = 1,
//     TEMP_COOL_THRESHOLD_15C = 2,
//     TEMP_COOL_THRESHOLD_20C = 3,
// } temp_cool_t;

// typedef enum {
//     TEMP_WARM_THRESHOLD_40C = 0,
//     TEMP_WARM_THRESHOLD_45C = 1,
//     TEMP_WARM_THRESHOLD_50C = 2,
//     TEMP_WARM_THRESHOLD_55C = 3,
// } temp_warm_t;

// typedef enum {
//     TEMP_HOT_THRESHOLD_55C = 0,
//     TEMP_HOT_THRESHOLD_60C = 1,
//     TEMP_HOT_THRESHOLD_65C = 2,
//     DISABLE_TEMP_HOT_THRESHOLD = 3,
// } temp_hot_t;

// typedef enum {
//     TEMP_COLD_THRESHOLD_MINUS_10C = 0,
//     TEMP_COLD_THRESHOLD_MINUS_20C = 0,
// } temp_cold_t;

// typedef enum {
//     DONOT_IGNORE_TEMP = 0,
//     IGNORE_TEMP = 1,
// } ignore_temp_t;

// void setNTCControl1Param
// (
//     i2c_BaseAddress_t bus,
//     uint8_t ts_cool,
//     uint8_t ts_warm,
//     uint8_t bHot,
//     uint8_t bCold,
//     uint8_t ts_ignore
// );

// /******************************************************************************
//  * @brief Returns content of REG19_ICO_Current_Limit register
//  * @param register address REG19_ICO_Current_Limit
//  * @return Register value
//  */
// uint8_t* getICOCurrentLimit(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG1B_Charger_Status_0 register
//  * @param register address REG1B_Charger_Status_0
//  * @return Register value
//  */
// uint8_t* getChargerStatus0(i2c_BaseAddress_t bus);
// bool getChargerWDstat(i2c_BaseAddress_t bus);
// bool getChargerPGstat(i2c_BaseAddress_t bus);
// bool getChargerVBUSstat(i2c_BaseAddress_t bus);


// /******************************************************************************
//  * @brief Returns content of REG1C_Charger_Status_1 register
//  * @param register address REG1C_Charger_Status_1
//  * @return Register value
//  */
// uint8_t getChargerStatus1(i2c_BaseAddress_t bus);
// uint8_t getChargerChargingStat(i2c_BaseAddress_t bus);
// uint8_t getChargerVbusStat(i2c_BaseAddress_t bus);
// /******************************************************************************
//  * @brief Returns content of REG1D_Charger_Status_2 register
//  * @param register address REG1D_Charger_Status_2
//  * @return Register value
//  */
// uint8_t* getChargerStatus2(i2c_BaseAddress_t bus);
// bool getChargerTREGstat(i2c_BaseAddress_t bus);
// bool getChargerVBATstat(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG1E_Charger_Status_3 register
//  * @param register address REG1E_Charger_Status_3
//  * @return Register value
//  */
// uint8_t* getChargerStatus3(i2c_BaseAddress_t bus);
// bool getChargerVSYSstat(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG1F_Charger_Status_4 register
//  * @param register address REG1F_Charger_Status_4
//  * @return Register value
//  */
// uint8_t* getChargerStatus4(i2c_BaseAddress_t bus);
// bool getChargerTScoolStat(i2c_BaseAddress_t bus);
// bool getChargerTSwarmStat(i2c_BaseAddress_t bus);
// /******************************************************************************
//  * @brief Returns content of REG20_FAULT_Status_0 register
//  * @param register address REG20_FAULT_Status_0
//  * @return Register value
//  */
// uint8_t* getFault0stat(i2c_BaseAddress_t bus);
// bool getIbatFaultStat(i2c_BaseAddress_t bus);
// bool getVbusOvpFaultStat(i2c_BaseAddress_t bus);
// bool getVbatOvpFaultStat(i2c_BaseAddress_t bus);
// bool getIbusOcpFaultStat(i2c_BaseAddress_t bus);
// bool getIbatOcpFaultStat(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG21_FAULT_Status_1 register
//  * @param register address REG21_FAULT_Status_1
//  * @return Register value
//  */
// uint8_t* getFault1stat(i2c_BaseAddress_t bus);
// bool getVsysShortFaultStat(i2c_BaseAddress_t bus);
// bool getVsysOvpFaultStat(i2c_BaseAddress_t bus);
// bool getTshutFaultStat(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG22_Charger_Flag_0 register
//  * @param register address REG22_Charger_Flag_0
//  * @return Register value
//  */
// bool getChargerFlag0(i2c_BaseAddress_t bus);
// bool getChargerWDFlag(i2c_BaseAddress_t bus);
// bool getChargerPGFlag(i2c_BaseAddress_t bus);
// bool getChargerVBUSpresentFlag(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG23_Charger_Flag_1 register
//  * @param register address REG23_Charger_Flag_1
//  * @return Register value
//  */
// bool getChargerFlag1(i2c_BaseAddress_t bus);
// bool getChargerChargingFlag(i2c_BaseAddress_t bus);
// bool getChargerVBUSFlag(i2c_BaseAddress_t bus);
// bool getChargerTREGFlag(i2c_BaseAddress_t bus);
// bool getChargetVBATFlag(i2c_BaseAddress_t bus);
// /******************************************************************************
//  * @brief Returns content of REG24_Charger_Flag_2 register
//  * @param register address REG24_Charger_Flag_2
//  * @return Register value
//  */
// bool getChargerFlag2(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG25_Charger_Flag_3 register
//  * @param register address REG25_Charger_Flag_3
//  * @return Register value
//  */
// bool getChargerFlag3(i2c_BaseAddress_t bus);
// bool getChargerTScoolFlag(i2c_BaseAddress_t bus);
// bool getChargerTSwarmFlag(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG26_FAULT_Flag_0 register
//  * @param register address REG26_FAULT_Flag_0
//  * @return Register value
//  */
// bool getFault0Flag(i2c_BaseAddress_t bus);
// bool getIbatFaultFlag(i2c_BaseAddress_t bus);
// bool getVbusOvpFaultFlag(i2c_BaseAddress_t bus);
// bool getVbatOvpFaultFlag(i2c_BaseAddress_t bus);
// bool getIbusOcpFaultFlag(i2c_BaseAddress_t bus);
// bool getVbatOcpFaultFlag(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG27_FAULT_Flag_1 register
//  * @param register address REG27_FAULT_Flag_1
//  * @return Register value
//  */
// bool getFault1Flag(i2c_BaseAddress_t bus);
// bool getVsysShortFaultFlag(i2c_BaseAddress_t bus);
// bool getVsysOvpFaultFlag(i2c_BaseAddress_t bus);
// bool getTshutFaultFlag(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG28_Charger_Mask_0 register
//  * @param register address REG28_Charger_Mask_0
//  * @return Register value
//  */
// uint8_t* getChargerMask0(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Writes REG28_Charger_Mask_0 to a register
//  * @param IINDPM_MASK IINDPM / IOTG mask flag (7)
//  * @param VINDPM_MASK VINDPM / VOTG mask flag (6)
//  * @param WD_MASK I2C watch dog timer mask flag (5)
//  * @param POORSRC_MASK Poor source detection mask flag (4)
//  * @param PG_MASK Power Good mask flag (3)
//  * @param AC2_PRESENT_MASK VAC2 present mask flag (2)
//  * @param AC1_PRESENT_MASK VAC1 present mask flag (1)
//  * @param VBUS_PRESENT_MASK VBUS present mask flag (0)
//  */

// typedef enum {
//     ENABLE_IINDPM_INT = 0,
//     DISABLE_IINDPM_INT = 1,
// } enable_iindpm_int_t;

// typedef enum {
//     ENABLE_VINDPM_INT = 0,
//     DISABLE_IINDOM_INT = 1,
// } enable_vindpm_int_t;

// typedef enum {
//     ENABLE_WD_INT = 0,
//     DISABLE_WD_INT = 1,
// } enable_wd_int_t;

// typedef enum {
//     ENABLE_POORSRC_INT = 0,
//     DISABLE_POORSRC_INT = 1,
// } enable_poorsrc_int_t;

// typedef enum {
//     ENABLE_PG_INT = 0,
//     DISABLE_PG_INT = 1,
// } enable_pg_int_t;

// typedef enum {
//     ENABLE_AC2_PRESENT_INT = 0,
//     DISABLE_AC2_PRESENT_INT = 1,
// } enable_ac2_present_int_t;

// typedef enum {
//     ENABLE_AC1_PRESENT_INT = 0,
//     DISABLE_AC1_PRESENT_INT = 1,
// } enable_ac1_present_int_t;

// typedef enum {
//     ENABLE_VBUS_PRESENT_INT = 0,
//     DISABLE_VBUS_PRESENT_INT = 1,
// } enable_vbus_present_int_t;

// void setChargerMask0
// (
//     i2c_BaseAddress_t bus,
//     uint8_t iInDpm_mask,
//     uint8_t vInDpm_mask,
//     uint8_t wd_mask,
//     uint8_t poorSrc_mask,
//     uint8_t pg_mask,
//     uint8_t ac2_present_mask,
//     uint8_t ac1_present_mask,
//     uint8_t vBus_present_mask
// );

// /******************************************************************************
//  * @brief Returns content of REG29_Charger_Mask_1 register
//  * @param register address REG29_Charger_Mask_1
//  * @return Register value
//  */
// uint8_t* getChargerMask1(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Writes REG29_Charger_Mask_1 to a register
//  * @param CHG_MASK Charge status mask flag (7)
//  * @param ICO_MASK ICO status mask flag (6)
//  * @param VBUS_MASK VBUS status mask flag (4)
//  * @param TREG_MASK IC thermal regulation mask flag (2)
//  * @param VBAT_PRESENT_MASK VBAT present mask flag (1)
//  * @param BC12_DONE_MASK BC1.2 status mask flag (0)
//  */

// typedef enum {
//     ENABLE_CHARGING_STAT_INT = 0,
//     DISABLE_CHARGING_STAT_INT = 1,
// } enable_charging_stat_int_t;

// typedef enum {
//     ENABLE_ICO_STAT_INT = 0,
//     DISABLE_ICO_STAT_INT = 1,
// } enable_ico_stat_int_t;

// typedef enum {
//     ENABLE_VBUS_STAT_INT = 0,
//     DISABLE_VBUS_STAT_INT = 1,
// } enable_vbus_stat_int_t;

// typedef enum {
//     ENABLE_THERMAL_REG_INT = 0,
//     DISABLE_THERMAL_REG_INT = 1,
// } enable_thermal_reg_int_t;

// typedef enum {
//     ENABLE_VBAT_PRESENT_INT = 0,
//     DISABLE_VBAT_PRESENT_INT = 1,
// } enable_vbat_present_int_t;

// typedef enum {
//     ENABLE_BC12_STAT_INT = 0,
//     DISABLE_BC12_STAT_INT = 1,
// } enable_bc12_stat_int_t;

// void setChargerMask1
// (
//     i2c_BaseAddress_t bus,
//     uint8_t chg_mask,
//     uint8_t ico_mask,
//     uint8_t vbus_mask,
//     uint8_t treg_mask,
//     uint8_t vbat_present_mask,
//     uint8_t bc12_done_mask
// );

// /******************************************************************************
//  * @brief Returns content of REG2A_Charger_Mask_2 register
//  * @param register address REG2A_Charger_Mask_2
//  * @return Register value
//  */
// uint8_t* getChargerMask2(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG2B_Charger_Mask_3 register
//  * @param register address REG2B_Charger_Mask_3
//  * @return Register value
//  */
// uint8_t* getChargerMask3(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Writes REG2B_Charger_Mask_3 to a register
//  * @param VBATOTG_LOW_MASK VBAT too low to enable OTG mask (4)
//  * @param TS_COLD_MASK TS cold temperature interrupt mask (3)
//  * @param TS_COOL_MASK TS cool temperature interrupt mask (2)
//  * @param TS_WARM_MASK TS warm temperature interrupt mask (1)
//  * @param TS_HOT_MASK TS hot temperature interrupt mask (0)
//  */

// typedef enum {
//     ENABLE_VBAT_LOW_OTG_INT = 0,
//     DISABLE_VBAT_LOW_OTG_INT = 1,
// } enable_vbat_low_otg_int_t;

// typedef enum {
//     ENABLE_TS_COLD_INT = 0,
//     DISABLE_TS_COLD_INT = 1,
// } enable_ts_cold_int_t;

// typedef enum {
//     ENABLE_TS_COOL_INT = 0,
//     DISABLE_TS_COOL_INT = 1,
// } enable_ts_cool_int_t;

// typedef enum {
//     ENABLE_TS_WARM_INT = 0,
//     DISABLE_TS_WARM_INT = 1,
// } enable_ts_warm_int_t;

// typedef enum {
//     ENABLE_TS_HOT_INT = 0,
//     DISABLE_TS_HOT_INT = 1,
// } enable_ts_hot_int_t;

// void setChargerMask3
// (
//     i2c_BaseAddress_t bus,
//     uint8_t vbatOtg_low_mask,
//     uint8_t ts_cold_mask,
//     uint8_t ts_cool_mask,
//     uint8_t ts_warm_mask,
//     uint8_t ts_hot_mask
// );

// /******************************************************************************
//  * @brief Returns content of REG2C_FAULT_Mask_0 register
//  * @param register address REG2C_FAULT_Mask_0
//  * @return Register value
//  */
// uint8_t* getChargerFaultMask0(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Writes REG2C_FAULT_Mask_0 to a register
//  * @param IBAT_REG_MASK IBAT regulation mask flag (7)
//  * @param VBUS_OVP_MASK VBUS over-voltage mask flag (6)
//  * @param VBAT_OVP_MASK VBAT over-voltage mask flag (5)
//  * @param IBUS_OCP_MASK BUS over-current mask flag (4)
//  * @param IBAT_OCP_MASK BAT over-current mask flag (3)
//  * @param CONV_OCP_MASK Converter over-current mask flag (2)
//  * @param VAC2_OVP_MASK VAC2 over-voltage mask flag (1)
//  * @param VAC1_OVP_MASK VAC1 over-voltage mask flag (0)
//  */

// typedef enum {
//     ENABLE_IBAT_REG_INT = 0,
//     DISABLE_IBAT_REG_INT = 1,
// } enable_ibat_reg_int_t;

// typedef enum {
//    ENABLE_VBUS_OVP_INT = 0,
//    DISABLE_VBUS_OVP_INT = 1,
// } enable_vbus_ovp_int_t;

// typedef enum {
//     ENABLE_VBAT_OVP_INT = 0,
//     DISABLE_VBAT_OVP_INT = 1,
// } enable_vbat_ovp_int_t;

// typedef enum {
//     ENABLE_IBUS_OCP_INT = 0,
//     DISABLE_IBUS_OCP_INT = 1,
// } enable_ibus_ocp_int_t;

// typedef enum {
//     ENABLE_IBAT_OCP_INT = 0,
//     DISABLE_IBAT_OCP_INT = 1,
// } enable_ibat_ocp_int_t;

// typedef enum {
//     ENABLE_CONVERTER_OCP_INT = 0,
//     DISABLE_CONVERTER_OCP_INT = 1,
// } enable_converter_ocp_int_t;

// typedef enum {
//     ENABLE_VAC2_OVP_INT = 0,
//     DISABLE_VAC2_OVP_INT = 1,
// } enable_vac2_ovp_int_t;

// typedef enum {
//     ENABLE_VAC1_OVP_INT = 0,
//     DISABLE_VAC1_OVP_INT = 1,
// } enable_vac1_ovp_int_t;

// void setChargerFaultMask0
// (
//     i2c_BaseAddress_t bus,
//     uint8_t ibat_reg_mask,
//     uint8_t vbus_ovp_mask,
//     uint8_t vbat_ovp_mask,
//     uint8_t ibus_ocp_mask,
//     uint8_t ibat_ocp_mask,
//     uint8_t conv_ocp_mask,
//     uint8_t vac2_ovp_mask,
//     uint8_t vac1_ovp_mask
// );

// /******************************************************************************
//  * @brief Returns content of REG2D_FAULT_Mask_1 register
//  * @param register address REG2D_FAULT_Mask_1
//  * @return Register value
//  */
// uint8_t* getChargerFaultMask1(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Writes REG2D_FAULT_Mask_1 to a register
//  * @param VSYS_SHORT_MASK VSYS short circuit mask flag (7)
//  * @param VSYS_OVP_MASK VSYS over-voltage mask flag (6)
//  * @param OTG_OVP_MASK OTG over-voltage mask flag (5)
//  * @param OTG_UVP_MASK OTG under-voltage mask flag (4)
//  * @param TSHUT_MASK IC thermal shutdown mask flag (2)
//  */

// typedef enum {
//     ENABLE_VSYS_SHORT_INT = 0,
//     DISABLE_VSYS_SHORT_INT = 1,
// } enable_vsys_short_int_t;

// typedef enum {
//     ENABLE_VSYS_OVP_INT = 0,
//     DISABLE_VSYS_OVP_INT = 1,
// } enable_vsys_ovp_int_t;

// typedef enum {
//     ENABLE_OTG_OVP_INT = 0,
//     DISABLE_OTG_OVP_INT = 1,
// } enable_otg_ovp_int_t;

// typedef enum {
//     ENABLE_OTG_UVP_INT = 0,
//     DISABLE_OTG_UVP_INT = 1,
// } enable_otg_uvp_int_t;

// typedef enum {
//     ENABLE_TSHUT_INT = 0,
//     DISABLE_TSHUT_INT = 1,
// } enable_tshut_int_t;

// void setChargerFaultMask1
// (
//     i2c_BaseAddress_t bus,
//     uint8_t vsys_short_mask,
//     uint8_t vsys_ovp_mask,
//     uint8_t otg_ovp_mask,
//     uint8_t otg_uvp_mask,
//     uint8_t tshut_mask
// );

// /******************************************************************************
//  * @brief Returns content of REG2E_ADC_Control register
//  * @param register address REG2E_ADC_Control
//  * @return Register value
//  */

// typedef enum {
//     DISABLE_CHARGER_ADC = 0,
//     ENABLE_CHARGER_ADC = 1,
// } enable_charger_adc_t;

// typedef enum {
//     CONTINUOUS_CONVERSION = 0,
//     ONE_SHOT_CONVERSION = 1,
// } adc_conversion_rate_t;

// typedef enum {
//     RESOLUTION_15BIT = 0,
//     RESOLUTION_14BIT = 1,
//     RESOLUTION_13BIT = 2,
//     RESOLUTION_12BIT = 3,
// } charger_adc_resolution_t;

// typedef enum {
//     SINGLE_VALUE = 0,
//     RUNNING_AVERAGE = 1,
// } adc_average_control_t;

// typedef enum {
//     START_FROM_EXISTING_VALUE = 0,
//     START_USING_NEW_VALUE = 1,
// } adc_average_initial_value_t;

// uint8_t* getAdcControlParam(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Writes REG2E_ADC_Control to a register
//  * @param ADC_EN ADC Control (7)
//  * @param ADC_RATE ADC conversion rate control (6)
//  * @param ADC_SAMPLE ADC sample speed (5-4)
//  * @param ADC_AVG ADC average control (3)
//  * @param ADC_AVG_INIT ADC average initial value control (2)
//  */
// void setAdcControlParam
// (
//     i2c_BaseAddress_t bus,
//     uint8_t adc_en,
//     uint8_t adc_rate,
//     uint8_t adc_sample,
//     uint8_t adc_avg,
//     uint8_t adc_avg_init
// );

// /******************************************************************************
//  * @brief Returns content of REG2F_ADC_Function_Disable_0 register
//  * @param register address REG2F_ADC_Function_Disable_0
//  * @return Register value
//  */

// uint8_t* getAdcEnable0stat(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Writes REG2F_ADC_Function_Disable_0 to a register
//  * @param IBUS_ADC_DIS IBUS ADC control (7)
//  * @param IBAT_ADC_DIS IBAT ADC control (6)
//  * @param VBUS_ADC_DIS VBUS ADC control (5)
//  * @param VBAT_ADC_DIS VBAT ADC control (4)
//  * @param VSYS_ADC_DIS VSYS ADC control (3)
//  * @param TS_ADC_DIS TS ADC control (2)
//  * @param TDIE_ADC_DIS TDIE ADC control (1)
//  */
// typedef enum {
//     ENABLE_IBUS_ADC = 0,
//     DISABLE_IBUS_ADC = 1,
// } enable_ibus_adc_t;

// typedef enum {
//     ENABLE_IBAT_ADC = 0,
//     DISABLE_IBAT_ADC = 1,
// } enable_ibat_adc_t;

// typedef enum {
//     ENABLE_VBUS_ADC = 0,
//     DISABLE_VBUS_ADC = 1,
// } enable_vbus_adc_t;

// typedef enum {
//     ENABLE_VBAT_ADC = 0,
//     DISABLE_VBAT_ADC = 1,
// } enable_vbat_adc_t;

// typedef enum {
//     ENABLE_VSYS_ADC = 0,
//     DISABLE_VSYS_ADC = 1,
// } enable_vsys_adc_t;

// typedef enum {
//     ENABLE_BAT_TEMP_ADC = 0,
//     DISABLE_BAT_TEMP_ADC = 1,
// } enable_bat_temp_adc_t;

// typedef enum {
//     ENABLE_DIE_TEMP_ADC = 0,
//     DISABLE_DIE_TEMP_ADC = 1,
// } enable_die_temp_adc_t;

// void setAdcEnable0stat
// (
//     i2c_BaseAddress_t bus,
//     uint8_t ibus_adc_dis,
//     uint8_t ibat_adc_dis,
//     uint8_t vbus_adc_dis,
//     uint8_t vbat_adc_dis,
//     uint8_t vsys_adc_dis,
//     uint8_t ts_adc_dis,
//     uint8_t tdie_adc_dis
// );

// /******************************************************************************
//  * @brief Returns content of REG30_ADC_Function_Disable_1 register
//  * @param register address REG30_ADC_Function_Disable_1
//  * @return Register value
//  */
// uint8_t* getAdcEnable1stat(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG31_IBUS_ADC register
//  * @param register address REG31_IBUS_ADC
//  * @return Register value
//  */
// uint8_t* getIbus(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG33_IBAT_ADC register
//  * @param register address REG33_IBAT_ADC
//  * @return Register value
//  */
// uint8_t* getIbat(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG35_VBUS_ADC register
//  * @param register address REG35_VBUS_ADC
//  * @return Register value
//  */
// uint8_t* getVbus(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG37_VAC1_ADC register
//  * @param register address REG37_VAC1_ADC
//  * @return Register value
//  */
// uint8_t* getVac1(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG39_VAC2_ADC register
//  * @param register address REG39_VAC2_ADC
//  * @return Register value
//  */
// uint8_t* getVac2(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG3B_VBAT_ADC register
//  * @param register address REG3B_VBAT_ADC
//  * @return Register value
//  */
// uint8_t* getVbat(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG3D_VSYS_ADC register
//  * @param register address REG3D_VSYS_ADC
//  * @return Register value
//  */
// uint8_t* getVsys(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG3F_TS_ADC register
//  * @param register address REG3F_TS_ADC
//  * @return Register value
//  */
// uint8_t* getBatTemp(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG41_TDIE_ADC register
//  * @param register address REG41_TDIE_ADC
//  * @return Register value
//  */
// uint8_t* getDieTemp(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG43_D+_ADC register
//  * @param register address REG43_D+_ADC
//  * @return Register value
//  */
// uint8_t* getVdplus(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG45_D-_ADC register
//  * @param register address REG45_D-_ADC
//  * @return Register value
//  */
// uint8_t* getVdminus(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG47_DPDM_Driver register
//  * @param register address REG47_DPDM_Driver
//  * @return Register value
//  */
// uint8_t* getDpdmDriver(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Returns content of REG48_Part_Information register
//  * @param register address REG48_Part_Information
//  * @return Register value
//  */
// uint8_t* getChargerInfo(i2c_BaseAddress_t bus);

// /******************************************************************************
//  * @brief Convert hex to dec with offset
//  */
// void hex2dec_withOffset(const char* name, uint8_t value2, uint8_t value1, uint8_t bit_size, uint16_t offset, const char* unit);

// #endif /* BQ25798_H_ */
