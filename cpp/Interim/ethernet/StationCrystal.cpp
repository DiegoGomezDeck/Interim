#include "StationCrystal.hpp"

#include "words/Conversions.hpp"


StationCrystal::StationCrystal(int station) :
  _gainedPerMillion(station * NEXT_STATION_PER_MILLION % TOLERANCE_PER_MILLION)
{
}

int StationCrystal::cyclesToNextGain(long long cycles) const {
  if (_gainedPerMillion == 0) {
    return NEVER;
  }
  const int period = CYCLES_IN_A_MILLION / _gainedPerMillion;
  return period - 1 - Conversions::lowIntOf(cycles % period);
}
