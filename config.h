#pragma once

#define MF_CPU    24000000

#define FREQO     _BV(PB0)
#define MOSI      _BV(PB0) // also DI, SDA
#define AIN0      _BV(PB0)
#define OC0A      _BV(PB0)

#define LED       _BV(PB1) // LED, 1K to Gnd
#define MISO      _BV(PB1) // also DO
#define AIN1      _BV(PB1)
#define OCB0      _BV(PB1)
#define OC1A      _BV(PB1)

#define REQOCKLI  _BV(PB2)
#define ANT_60HZ  _BV(PB2)
#define SCL       _BV(PB2)
#define ADC1      _BV(PB2)

#define TxDbit    3
#define RxDbit    TxDbit
#define ADC3      _BV(PB3)
#define NOC1B     _BV(PB3)
#define USBM      _BV(PB3) // 3.6V Zener to Gnd  1.5K to Vcc

#define ADC2      _BV(PB4)
#define OC1B      _BV(PB4)
#define USBP      _BV(PB4) // 3.6V Zener to Gnd

#define ADC0      _BV(PB5) // < 2V resets
#define dWire     _BV(PB5)

// TODO: HID KBD could respond to Scroll Lock with keystroke data to focussed window
//   or use thermometer or other HID protocol (driver?)
// (or 24MHz -> 12MHz USB Full speed using SDA?)