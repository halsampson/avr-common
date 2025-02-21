#pragma once

#define MF_CPU      24000000

#define F30Hz       _BV(PB0)
#define TxDbit      1  // or any but 5? (which requires RSTDISBL & HV to restore)
#define RxDbit      1
#define LED         _BV(PB1)
#define ANT_60HZ    _BV(PB2)
#define FREQO       _BV(PB4)
#define GND         _BV(PB5)