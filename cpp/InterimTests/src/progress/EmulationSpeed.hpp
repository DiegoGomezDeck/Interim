#ifndef EmulationSpeed_hpp
#define EmulationSpeed_hpp

#include <string>


class EmulationSpeed {
private:
  const double _cycles;
  const double _seconds;

public:
  EmulationSpeed(long long cycles, double seconds);

  double megacyclesPerSecond() const;

  double realTimeRatio() const;

  std::string text() const;

};


#endif
