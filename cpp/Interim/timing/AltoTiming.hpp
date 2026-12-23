#ifndef AltoTiming_hpp
#define AltoTiming_hpp


class AltoTiming {
public:
  static const long long NANOSECONDS_PER_MILLI     = 1000000;
  static const long long NANOSECONDS_PER_SECOND    = 1000000000;
  static const long long OSCILLATOR_HERTZ          = 29400000;
  static const long long CYCLE_OSCILLATIONS        = 5;
  static const long long CYCLES_PER_SECOND         = OSCILLATOR_HERTZ / CYCLE_OSCILLATIONS;
  static const long long NOMINAL_CYCLE_NANOSECONDS = 170;
  static const int       MRT_WAKEUP_CYCLES         = 224;
  static const long long SCANLINE_NANOSECONDS      = MRT_WAKEUP_CYCLES * NOMINAL_CYCLE_NANOSECONDS;
  static const int       FRAME_SCANLINES           = 875;
  static const int       FIELD_CYCLES              = FRAME_SCANLINES * MRT_WAKEUP_CYCLES / 2;

  static long long cyclesIn(long long nanoseconds);

  static long long schedulerNanoseconds(long long nanoseconds);

};


#endif
