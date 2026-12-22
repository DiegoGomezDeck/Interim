#include "SteadyRunClock.hpp"

#include <thread>


SteadyRunClock::SteadyRunClock() :
  _start(std::chrono::steady_clock::now())
{
}

double SteadyRunClock::nowMillis() {
  return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - _start).count();
}

void SteadyRunClock::waitMillis(int millis) {
  std::this_thread::sleep_for(std::chrono::milliseconds(millis));
}
