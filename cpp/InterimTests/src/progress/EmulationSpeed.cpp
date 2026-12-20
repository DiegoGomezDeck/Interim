#include "EmulationSpeed.hpp"

#include "timing/AltoTiming.hpp"

#include <iomanip>
#include <sstream>


static const double MILLION                  = 1000000.0;
static const double ALTO_SECONDS_PER_CYCLE   = 1.0 / AltoTiming::CYCLES_PER_SECOND;
static const int    MEGACYCLES_DECIMALS      = 1;
static const int    REAL_TIME_RATIO_DECIMALS = 2;

EmulationSpeed::EmulationSpeed(long long cycles, double seconds) :
  _cycles((double) cycles),
  _seconds(seconds)
{
}

double EmulationSpeed::megacyclesPerSecond() const {
  return _cycles / _seconds / MILLION;
}

double EmulationSpeed::realTimeRatio() const {
  return _cycles * ALTO_SECONDS_PER_CYCLE / _seconds;
}

std::string EmulationSpeed::text() const {
  std::ostringstream text;
  text << std::fixed
       << std::setprecision(MEGACYCLES_DECIMALS) << megacyclesPerSecond() << " Mcycles/s · "
       << std::setprecision(REAL_TIME_RATIO_DECIMALS) << realTimeRatio() << "× real time";
  return text.str();
}
