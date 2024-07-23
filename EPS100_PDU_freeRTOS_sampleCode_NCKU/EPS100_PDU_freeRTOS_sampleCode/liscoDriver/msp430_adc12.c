/*
 * adc12.c
 *
 *  Created on: Jul 21, 2023
 *      Author: bensh
 */

//*****************************************************************************
// List of includes
//*****************************************************************************
#include <msp430_adc12.h>

//*****************************************************************************
// See adc12.h for details of how to use this function.
//*****************************************************************************
int configPinAsAdc
(
    uint8_t adcChannel
)
{
    switch (adcChannel)
    {
        case VREF_2V5_VSNS:  // P1.2 A2 VREF
            P1SEL0 |= (BIT2); P1SEL1 |= (BIT2); break;
        case CN30_3V3_SW1_ISNS:   // P3.0 A12 3V3 SW1
            P3SEL0 |= (BIT0); P3SEL1 |= (BIT0); break;
        case CN30_3V3_SW2_ISNS:   // P3.1 A13 3V3 SW2
            P3SEL0 |= (BIT1); P3SEL1 |= (BIT1); break;
        case CN30_3V3_SW3_ISNS:   // P3.2 A14 3V3 SW3
            P3SEL0 |= (BIT2); P3SEL1 |= (BIT2); break;
        case CN37_3V3_SW4_ISNS:   // P3.3 A15 3V3 SW4
            P3SEL0 |= (BIT3); P3SEL1 |= (BIT3); break;
        case CN22_VSYS_ISNS:      // P1.3 A3 VSYS
            P1SEL0 |= (BIT3); P1SEL1 |= (BIT3); break;
        case CN26_VBAT_ISNS:      // P1.4 A4 VBAT
            P1SEL0 |= (BIT4); P1SEL1 |= (BIT4); break;
        case CN31_VBAT_ISNS:      // P1.5 A5 VBAT
            P1SEL0 |= (BIT5); P1SEL1 |= (BIT5); break;
        case CN30_5V_SW1_ISNS:    // P7.4 A16 5V SW1
            P7SEL0 |= (BIT4); P7SEL1 |= (BIT4); break;
        case CN30_5V_SW2_ISNS:    // P7.5 A17 5V SW2
            P7SEL0 |= (BIT5); P7SEL1 |= (BIT5); break;
        case CN30_5V_SW3_ISNS:    // P7.6 A18 5V SW3
            P7SEL0 |= (BIT6); P7SEL1 |= (BIT6); break;
        case CN38_5V_SW4_ISNS:    // P7.7 A19 5V SW4
            P7SEL0 |= (BIT7); P7SEL1 |= (BIT7); break;
        case CN31_5V_ALW2_ISNS:   // P4.0 A8 5V ALW2
            P4SEL0 |= (BIT0); P4SEL1 |= (BIT0); break;
        case CONV_3V3_ISNS:        // P4.1 A9 3V3
            P4SEL0 |= (BIT1); P4SEL1 |= (BIT1); break;
        case CN39_3V3_ALW1_ISNS:  // P4.2 A10 3V3 ALW1
            P4SEL0 |= (BIT2); P4SEL1 |= (BIT2); break;
        case CN31_3V3_ALW2_ISNS:  // P4.3 A11 3V3 ALW2
            P4SEL0 |= (BIT3); P4SEL1 |= (BIT3); break;
        case CONV_5V_ISNS:        // P2.3 A6 5V
            P2SEL0 |= (BIT3); P2SEL1 |= (BIT3); break;
        case CN36_5V_ALW1_ISNS:   // P2.5 A7 5V ALW1
            P2SEL0 |= (BIT4); P2SEL1 |= (BIT4); break;
        default: break;
    }
    return 0;
}

//*****************************************************************************
// See adc12.h for details of how to use this function.
//*****************************************************************************
int adc12Config (void)
{
    // 16 ADC12CLK cycles and ADC ON
    ADC12CTL0 = ADC12SHT0_2 | ADC12ON | ADC12MSC;
    // sample-and-hold pulse-mode select from the sampling timer and ADCC12OSC (MODOSC)
    ADC12CTL1 = ADC12SHP | ADC12CONSEQ_1;
    // 12-bits conversion result
    ADC12CTL2 |= ADC12RES_2;
    // Enable ADC conversion complete interrupt
    //ADC12IER0 |= ADC12IE0;

    // Sampling and conversion start
    //ADC12CTL0 |= ADC12ENC | ADC12SC;

    return 0;
}

//*****************************************************************************
// See adc12.h for details of how to use this function.
//*****************************************************************************
int adc12ChannelReference(void)
{
    ADC12MCTL0 |= ADC12INCH_0 | ADC12VRSEL_1;   // P1.0 A0  Vref-  // Tertiary Function
    ADC12MCTL1 |= ADC12INCH_1 | ADC12VRSEL_1;   // P1.1 A1  Vref+  // Tertiary Function
    ADC12MCTL2 |= ADC12INCH_2 | ADC12VRSEL_1;   // P1.2 A2  Vref  // Tertiary Function
    ADC12MCTL3 |= ADC12INCH_3 | ADC12VRSEL_1;   // P1.3 A3  Vsys  // Tertiary Function
    ADC12MCTL4 |= ADC12INCH_4 | ADC12VRSEL_1;   // P1.4 A4  Vbat  // Tertiary Function
    ADC12MCTL5 |= ADC12INCH_5 | ADC12VRSEL_1;   // P1.5 A5  Vbat  // Tertiary Function
    ADC12MCTL6 |= ADC12INCH_6 | ADC12VRSEL_1;   // P2.3 A6  5V  // Tertiary
    ADC12MCTL7 |= ADC12INCH_7 | ADC12VRSEL_1;   // P2.4 A7  5VAlw1  // Tertiary
    ADC12MCTL8 |= ADC12INCH_8 | ADC12VRSEL_1;   // P4.0 A8  5VAlw2  // Primary
    ADC12MCTL9 |= ADC12INCH_9 | ADC12VRSEL_1;   // P4.1 A9  3V3  // Primary
    ADC12MCTL10 |= ADC12INCH_10 | ADC12VRSEL_1; // P4.2 A10 3V3Alw1  // Primary
    ADC12MCTL11 |= ADC12INCH_11 | ADC12VRSEL_1; // P4.3 A11 3V3Alw2  // Primary
    ADC12MCTL12 |= ADC12INCH_12 | ADC12VRSEL_1; // P3.0 A12 3V3SW1  // Primary Function
    ADC12MCTL13 |= ADC12INCH_13 | ADC12VRSEL_1; // P3.1 A13 3V3SW2  // Primary Function
    ADC12MCTL14 |= ADC12INCH_14 | ADC12VRSEL_1; // P3.2 A14 3V3SW3  // Primary Function
    ADC12MCTL15 |= ADC12INCH_15 | ADC12VRSEL_1; // P3.3 A15 3V3SW4  // Primary Function
    ADC12MCTL16 |= ADC12INCH_16 | ADC12VRSEL_1; // P7.4 A16 5VSW1  // Second
    ADC12MCTL17 |= ADC12INCH_17 | ADC12VRSEL_1; // P7.5 A17 5VSW2  // Primary
    ADC12MCTL18 |= ADC12INCH_18 | ADC12VRSEL_1; // P7.6 A18 5VSW3  // Primary
    ADC12MCTL19 |= ADC12INCH_19 | ADC12VRSEL_1 | ADC12EOS;    // P7.7 A19 5VSw4  // Primary
    return 0;
}

//*****************************************************************************
// See adc12.h for details of how to use this function.
//*****************************************************************************
int adc12Init
(
    void
)
{
    configPinAsAdc(VREF_2V5_VSNS);
    configPinAsAdc(CN22_VSYS_ISNS);
    configPinAsAdc(CN26_VBAT_ISNS);
    configPinAsAdc(CN31_VBAT_ISNS);
    configPinAsAdc(CONV_5V_ISNS);
    configPinAsAdc(CN36_5V_ALW1_ISNS);
    configPinAsAdc(CN31_5V_ALW2_ISNS);
    configPinAsAdc(CN30_5V_SW1_ISNS);
    configPinAsAdc(CN30_5V_SW2_ISNS);

    configPinAsAdc(CN30_5V_SW3_ISNS);
    configPinAsAdc(CN38_5V_SW4_ISNS);
    configPinAsAdc(CONV_3V3_ISNS);
    configPinAsAdc(CN39_3V3_ALW1_ISNS);
    configPinAsAdc(CN31_3V3_ALW2_ISNS);
    configPinAsAdc(CN30_3V3_SW1_ISNS);
    configPinAsAdc(CN30_3V3_SW2_ISNS);
    configPinAsAdc(CN30_3V3_SW3_ISNS);
    configPinAsAdc(CN37_3V3_SW4_ISNS);

    // By default, REFMSTR=1 => REFCTL is used to config the internal ref
    while(REFCTL0 & REFGENBUSY);  // if ref generator is busy, WAIT
    REFCTL0 |= REFVSEL_2 | REFON | REFOUT;  // Select internal ref = 2.5V and REF ON
    // Now reference voltage is working, let us proceed to the next step

    adc12Config();

    adc12ChannelReference();

    // Wait for reference generator to settle
    while(!(REFCTL0 & REFGENRDY));

    return 0;
}

//*****************************************************************************
// ADC12 Interrupt Handler
//*****************************************************************************
#if defined(__TI_COMPILER_VERSION__) || defined(__IAR_SYSTEMS_ICC__)
#pragma vector=ADC12_VECTOR
__interrupt
#elif defined(__GNUC__)
__attribute__((interrupt(ADC12_VECTOR)))
#endif
void ADC12_ISR(void)
{
  switch(__even_in_range(ADC12IV,12))
  {
    case  0: break;                         // Vector  0:  No interrupt
    case  2: break;                         // Vector  2:  ADC12BMEMx Overflow
    case  4: break;                         // Vector  4:  Conversion time overflow
    case  6: break;                         // Vector  6:  ADC12BHI
    case  8: break;                         // Vector  8:  ADC12BLO
    case 10: break;                         // Vector 10:  ADC12BIN
    case 12: break;                         // Vector 12:  ADC12BMEM0 Interrupt
    case 14: break;                         // Vector 14:  ADC12BMEM1
    case 16: break;                         // Vector 16:  ADC12BMEM2
    case 18: break;                         // Vector 18:  ADC12BMEM3
    case 20: break;                         // Vector 20:  ADC12BMEM4
    case 22: break;                         // Vector 22:  ADC12BMEM5
    case 24: break;                         // Vector 24:  ADC12BMEM6
    case 26: break;                         // Vector 26:  ADC12BMEM7
    case 28: break;                         // Vector 28:  ADC12BMEM8
    case 30: break;                         // Vector 30:  ADC12BMEM9
    case 32: break;                         // Vector 32:  ADC12BMEM10
    case 34: break;                         // Vector 34:  ADC12BMEM11
    case 36: break;                         // Vector 36:  ADC12BMEM12
    case 38: break;                         // Vector 38:  ADC12BMEM13
    case 40: break;                         // Vector 40:  ADC12BMEM14
    case 42: break;                         // Vector 42:  ADC12BMEM15
    case 44: break;                         // Vector 44:  ADC12BMEM16
    case 46: break;                         // Vector 46:  ADC12BMEM17
    case 48: break;                         // Vector 48:  ADC12BMEM18
    case 50: break;                         // Vector 50:  ADC12BMEM19
    case 52: break;                         // Vector 52:  ADC12BMEM20
    case 54: break;                         // Vector 54:  ADC12BMEM21
    case 56: break;                         // Vector 56:  ADC12BMEM22
    case 58: break;                         // Vector 58:  ADC12BMEM23
    case 60: break;                         // Vector 60:  ADC12BMEM24
    case 62: break;                         // Vector 62:  ADC12BMEM25
    case 64: break;                         // Vector 64:  ADC12BMEM26
    case 66: break;                         // Vector 66:  ADC12BMEM27
    case 68: break;                         // Vector 68:  ADC12BMEM28
    case 70: break;                         // Vector 70:  ADC12BMEM29
    case 72: break;                         // Vector 72:  ADC12BMEM30
    case 74: break;                         // Vector 74:  ADC12BMEM31
    case 76: break;                         // Vector 76:  ADC12BRDY
    default: break;
  }
}

