#ifndef CycleProgress_hpp
#define CycleProgress_hpp

#include <ostream>


class CycleProgress {
private:
  std::ostream& _out;
  const int     _cycles;
  const int     _cyclesPerReport;
  int           _cyclesDone;

  bool reportIsDue() const;

  void report();

public:
  static const int TEN_MILLION = 10000000;

  CycleProgress(std::ostream& out, int cycles, int cyclesPerReport);

  void cycled();

};


#endif
