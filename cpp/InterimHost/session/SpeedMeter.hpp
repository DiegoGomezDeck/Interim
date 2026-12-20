#ifndef SpeedMeter_hpp
#define SpeedMeter_hpp

#include "session/Speed.hpp"


class SpeedMeter {
private:
  const double _windowMillis;
  bool         _started;
  long long    _startCycles;
  double       _startMillis;
  int          _frames;
  double       _frameMillis;
  Speed        _speed;

  void startWindow(long long cycles, double startMillis);

  void countFrame(double startMillis, double endMillis);

  bool windowIsOver(double startMillis) const;

public:
  explicit SpeedMeter(double windowMillis);

  bool frameRan(long long cycles, double startMillis, double endMillis);

  const Speed& speed() const;

};


#endif
