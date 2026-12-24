#include "sleep.h"
#include <avr/interrupt.h>

void delayCycles(uint32_t cycles) {  // 30 minimum
  cycles -= 6 + 3 + 4;  // LD/CALL/RET
  #define LOOP_CYCLES 10   
  while ((cycles -= LOOP_CYCLES) >= LOOP_CYCLES + 7 + CALL_RET_CYCLES);
  delayCycles((int16_t) cycles);  // 7 minimum
}

#ifdef TEST_DELAY_CYCLES
#include "send.h"
void testDelayCycles(int maxDelay) {
  TCCR1 = 1;
  for (int d = 7 + CALL_RET_CYCLES; d < maxDelay; ++d) {
    send(d);
    TCNT1 = 0;
    delayCycles(d); // LD not timed
    send(TCNT1);
    send('\n');
  }
}

void testDelayCycles(uint32_t maxDelay) {
  TCCR1 = 1;
  for (uint32_t d = 30 + CALL_RET_CYCLES; d < maxDelay; ++d) {
    send(d);
    TCNT1 = 0;
    delayCycles(d); // LD not timed
    send(TCNT1);
    send('\n');
  }
}
#endif

void usleep(uint16_t us) {
  while (us--) __builtin_avr_delay_cycles(MF_CPU / 1000000 - 3);
}

void sleep16ms() {
  MCUCR |= _BV(SE);  // SleepEnable
  sei();
  asm("WDR");
  WDTCR = _BV(WDIE) | _BV(WDCE) | _BV(WDIF);  // ~16 ms
  asm("SLEEP");
}

void msleep(uint16_t ms) {
  if (ms <= 63) {
    usleep(ms << 10);  // more accurate than WDT
    return;
  }
  ms >>= 4;
  do sleep16ms(); while (--ms);
}


void WDT_off() {
  asm("WDR");
  MCUSR = 0; // clear WDRF
  WDTCR = _BV(WDCE) | _BV(WDE);
  WDTCR = 0;
}

ISR(WDT_vect) {
  WDT_off();
}

// WDT 128kHz accuracy is +/- 10%  typ. 6% slow at 5V?
//   could calibrate to +/-1% using CPUperWDT()

void sleep(uint16_t secs) {
  MCUCR = _BV(SE);  // SleepEnable, Idle mode
  sei();

  uint8_t wdp = 9;
  uint8_t wdt_secs = 8;
  asm("WDR");
  while (1) {
    while (secs >= wdt_secs) {
      WDTCR = _BV(WDIF) | _BV(WDIE) | (wdp & 8) << (WDP3 - 3) | _BV(WDCE) | (wdp & 7);
      asm("SLEEP");
      if (!(secs -= wdt_secs)) return;
    }
    wdt_secs >>= 1;
    --wdp;
  }
}
