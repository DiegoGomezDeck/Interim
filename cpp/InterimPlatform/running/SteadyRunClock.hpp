#ifndef SteadyRunClock_hpp
#define SteadyRunClock_hpp

#include "running/RunClock.hpp"

#include <chrono>


class SteadyRunClock : public RunClock {
private:
  const std::chrono::steady_clock::time_point _start;

public:
  SteadyRunClock();

  double nowMillis() override;

  void waitMillis(int millis) override;

};


#endif
