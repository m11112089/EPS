/**
 * ************************************************************************
 * 
 * @file adcOffsetAndGain.h
 * @brief This file lists all offset and gain values of each adc.
 * @author Wayne Lee
 * @date 2024-08-14 (Created: 2024-04-02)
 * @version 0.1
 * 
 * @todo Complete the deterimination of the offset and gain values.
 * @note The gain and offset values are not determined yet.
 * 
 * ************************************************************************
 * @copyright 
 * Copyright (c) 2024 Liscotech. All rights reserved.
 * ************************************************************************
 */


#ifndef SOURCE_ADCOFFSETANDGAIN_H_
#define SOURCE_ADCOFFSETANDGAIN_H_


// ****************************************************************************
// [IN] CN22 (from solar panels or batteries)
// range: 10V ~ 17V, < 3A
// ****************************************************************************
#define CN22_INPUT_GAIN
#define CN22_INPUT_DIV
#define CN22_INPUT_OFFSET

// ****************************************************************************
// [OUT] CN26 (Always-On#1 Unregulated Voltage)
// range: 10V ~ 17V, < 2A
// ****************************************************************************
#define CN26_UNREG_ALW1_GAIN
#define CN26_UNREG_ALW1_DIV
#define CN26_UNREG_ALW1_OFFSET

// ****************************************************************************
// [OUT] H2-45/46 (Always-On#2 Unregulated Voltage)
// range: 10V ~ 17V, < 2A
// ****************************************************************************
#define H2_UNREG_ALW2_GAIN
#define H2_UNREG_ALW2_DIV
#define H2_UNREG_ALW2_OFFSET

// ****************************************************************************
// [OUT] CN33 (Switchable#1 Regulated 12V)
// range: 12V, < 2A
// ****************************************************************************
#define CN33_12V_SW1_GAIN
#define CN33_12V_SW1_DIV
#define CN33_12V_SW1_OFFSET

// ****************************************************************************
// [OUT] CN35 (Switchable#2 Regulated 12V)
// range: 12V, < 2A
// ****************************************************************************
#define CN35_12V_SW2_GAIN
#define CN35_12V_SW2_DIV
#define CN35_12V_SW2_OFFSET

// ****************************************************************************
// [OUT] H1-47 (Switchable#1 Regulated 5V)
// range: 5V, < 2A
// ****************************************************************************
#define H1_5V_SW1_GAIN
#define H1_5V_SW1_DIV
#define H1_5V_SW1_OFFSET

// ****************************************************************************
// [OUT] H1-49 (Switchable#2 Regulated 5V)
// range: 5V, < 2A
// ****************************************************************************
#define H1_5V_SW2_GAIN
#define H1_5V_SW2_DIV
#define H1_5V_SW2_OFFSET

// ****************************************************************************
// [OUT] H1-51 (Switchable#3 Regulated 5V)
// range: 5V, < 2A
// ****************************************************************************
#define H1_5V_SW3_GAIN
#define H1_5V_SW3_DIV
#define H1_5V_SW3_OFFSET

// ****************************************************************************
// [OUT] CN38 (Switchable#4 Regulated 5V)
// range: 10V ~ 17V, < 2A
// ****************************************************************************
#define CN38_5V_SW4_GAIN
#define CN38_5V_SW4_DIV
#define CN38_5V_SW4_OFFSET

// ****************************************************************************
// [OUT] CN36 (Always-On#1 Regulated 5V)
// range: 5V, < 2A
// ****************************************************************************
#define CN36_5V_ALW1_GAIN
#define CN36_5V_ALW1_DIV
#define CN36_5V_ALW1_OFFSET

// ****************************************************************************
// [OUT] H2-25/26 (Always-On#2 Regulated 5V)
// range: 10V ~ 17V, < 2A
// ****************************************************************************
#define H2_5V_ALW2_GAIN
#define H2_5V_ALW2_DIV
#define H2_5V_ALW2_OFFSET

// ****************************************************************************
// [OUT] H1-48 (Switchable#1 Regulated 3V3)
// range: 3V3, < 2A
// ****************************************************************************
#define H1_3V3_SW1_GAIN
#define H1_3V3_SW1_DIV
#define H1_3V3_SW1_OFFSET

// ****************************************************************************
// [OUT] H1-50 (Switchable#2 Regulated 3V3)
// range: 3V3, < 2A
// ****************************************************************************
#define H1_3V3_SW2_GAIN
#define H1_3V3_SW2_DIV
#define H1_3V3_SW2_OFFSET

// ****************************************************************************
// [OUT] H1-52 (Switchable#3 Regulated 3V3)
// range: 3V3, < 2A
// ****************************************************************************
#define H1_3V3_SW3_GAIN
#define H1_3V3_SW3_DIV
#define H1_3V3_SW3_OFFSET

// ****************************************************************************
// [OUT] CN39 (Switchable#4 Regulated 3V3)
// range: 3V3, < 2A
// ****************************************************************************
#define CN39_3V3_SW4_GAIN
#define CN39_3V3_SW4_DIV
#define CN39_3V3_SW4_OFFSET

// ****************************************************************************
// [OUT] CN36 (Always-On#1 Regulated 3V3)
// range: 3V3, < 2A
// ****************************************************************************
#define CN36_3V3_ALW1_GAIN
#define CN36_3V3_ALW1_DIV
#define CN36_3V3_ALW1_OFFSET

// ****************************************************************************
// [OUT] H2-27/28 (Always-On#2 Regulated 3V3)
// range: 3V3, < 2A
// ****************************************************************************
#define H2_3V3_ALW2_GAIN
#define H2_3V3_ALW2_DIV
#define H2_3V3_ALW2_OFFSET

#endif /* SOURCE_ADCOFFSETANDGAIN_H_ */
