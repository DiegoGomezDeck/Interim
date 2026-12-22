#ifndef EthernetTiming_hpp
#define EthernetTiming_hpp

#include "timing/AltoTiming.hpp"
#include "words/Word16.hpp"


class EthernetTiming {
public:
  static const int       BIT_CYCLES             = 2;
  static const int       WORD_CYCLES            = BIT_CYCLES * Word16::BITS;
  static const int       FIRST_WORD_CYCLES      = BIT_CYCLES + WORD_CYCLES;
  static const long long WORD_NANOSECONDS       = WORD_CYCLES * AltoTiming::NOMINAL_CYCLE_NANOSECONDS;
  static const long long FIRST_WORD_NANOSECONDS = FIRST_WORD_CYCLES * AltoTiming::NOMINAL_CYCLE_NANOSECONDS;

};


#endif
