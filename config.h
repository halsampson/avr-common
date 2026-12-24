#pragma once

#define MF_CPU     16000000

// GND --> HP-IL Out (Black) (Right)

#define ILIP       _BV(PB0) // diode anode and 100 Ohm to Vcc
#define ILIN       _BV(PB1) // diode cathode and HP-IL Out (Red)
// #define LED        _BV(PB1) // LED, 1K Ohm to Gnd removed?

#define TxDbit     2
// #define RxDbit     2
#define SerialIO   _BV(PB2) // ADC1

#define ILOP      _BV(PB3) // 60 Ohms to HP-IL In (White)
#define ILON      _BV(PB4) // 60 Ohms to HP-IL In (Green) (left)

#define dWire     _BV(PB5) // ADC0 < 2V resets