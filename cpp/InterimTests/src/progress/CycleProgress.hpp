#ifndef CycleProgress_hpp
#define CycleProgress_hpp

#include "progress/Clock.hpp"
#include "progress/EmulationSpeed.hpp"

#include <ostream>


class CycleProgress {
private:
  std::ostream&   _out;
  const Clock&    _clock;
  const double    _startSeconds;
  const long long _cycles;
  const int       _cyclesPerReport;
  long long       _cyclesDone;

  bool reportIsDue() const;

  EmulationSpeed speed() const;

  void report();

public:
  static const int TEN_MILLION = 10000000;

  CycleProgress(std::ostream& out, const Clock& clock, long long cycles, int cyclesPerReport);

  void cycled();

};


#endif
