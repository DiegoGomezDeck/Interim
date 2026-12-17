#ifndef SpeedMeter_hpp
#define SpeedMeter_hpp

#include "Speed.hpp"


class SpeedMeter {
private:
  const double _windowMillis;
  bool         _started;
  long long    _startCycles;
  double       _startMillis;
  Speed        _speed;

  void startWindow(long long cycles, double nowMillis);

  bool windowIsOver(double nowMillis) const;

public:
  explicit SpeedMeter(double windowMillis);

  bool frameRan(long long cycles, double nowMillis);

  const Speed& speed() const;

};


#endif
