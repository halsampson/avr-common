#pragma once

#include "avr/io.h"

const uint8_t ADCpinBit[4] = {_BV(PB5), _BV(PB2), _BV(PB4), _BV(PB3)};

#define REFS_1p1V   (_BV(REFS1))
#define REFS_2p56V  (_BV(REFS2) | _BV(REFS1))
#define REFS_Vcc    0
#define REFS_PB0    _BV(REFS0)
#define REFS_2p56V_PB0  (REFS_2p56V | REFS_PB0)

// differential pairs:
#define ADC_DIFF_22  4  //offset cal
#define ADC_DIFF_23  6
#define ADC_DIFF_00  8  // offset cal
#define ADC_DIFF_01 10
#define X20          1  // gain bit (LSB)

#define ADC_BG      12
#define ADC_GND     13
#define TEMP_SENSE  15
