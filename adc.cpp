#include "adc.h"

ISR(ADC_vect, ISR_NAKED) {
  reti(); // just wake
}

inline uint16_t readADC(){
  ADCSRA |= _BV(ADIE);
  asm("SLEEP");
  ADCSRA &= ~_BV(ADIE);   // allow sleep()
  return ADC;
}