#pragma once
#include <avr/io.h>
#include "config.h"

// Beware: parameter passing cycles vary:
//  MOVW (1 cycle) or LD H; LD L (2 cycles)

#if 1 // def DELAY_INLINE // inline delayCycles for intervals below 14 cycles (7 min)
  #define CALL_RET_CYCLES 0
  inline 
#else // called
  #define CALL_RET_CYCLES (3 + 4) // RCALL RET
#endif
  
static void delayCycles(int cycles) {        //(3 RCALL)
  cycles -= 1 + 3 + 3  + CALL_RET_CYCLES;           // 1
  while ((cycles -= 4) >= 0);                       // 3 min

  // delay by remainder -4 -3 -2 -1 = FC FD FE FF      3..7 cycles
  asm volatile("CPI %[d],-3" : : [d] "r" (cycles)); // 1
  asm volatile("BRLO .+6");                         // 1 / 2
  asm volatile("BREQ .+4");                         // 1 / 2
  asm volatile("SBRC %[d],0" : : [d] "r" (cycles)); // 1 / 2
  asm volatile("RJMP .+1");                         // 2
  asm volatile("NOP");                              // 1
                                             //(4 RET)
  // https://gcc.gnu.org/onlinedocs/gcc/extensions-to-the-c-language-family/how-to-use-inline-assembly-language-in-c-code.html
  // https://gcc.gnu.org/onlinedocs/gcc-4.3.1/gcc/Extended-Asm.html#Extended-Asm
}                                                    

void delayCycles(uint32_t delay);

void testDelayCycles(int maxDelay = 32); 
void testDelayCycles(uint32_t maxDelay = 64);

void usleep(uint16_t us);
void msleep(uint16_t ms);
void sleep17ms();
void sleep(uint16_t secs);

void WDT_off();




