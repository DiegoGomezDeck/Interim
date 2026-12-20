#include "CycleProgress.hpp"

#include <string>


static const int MILLION = 1000000;

static std::string millions(long long cycles) {
  return std::to_string(cycles / MILLION) + "M";
}

CycleProgress::CycleProgress(std::ostream& out, const Clock& clock, long long cycles, int cyclesPerReport) :
  _out(out),
  _clock(clock),
  _startSeconds(clock.seconds()),
  _cycles(cycles),
  _cyclesPerReport(cyclesPerReport),
  _cyclesDone(0)
{
}

void CycleProgress::cycled() {
  _cyclesDone++;
  if (reportIsDue()) {
    report();
  }
}

bool CycleProgress::reportIsDue() const {
  return _cyclesDone % _cyclesPerReport == 0;
}

EmulationSpeed CycleProgress::speed() const {
  return EmulationSpeed(_cyclesDone, _clock.seconds() - _startSeconds);
}

void CycleProgress::report() {
  _out << "  " << millions(_cyclesDone) << "/" << millions(_cycles) << " cycles · " << speed().text() << std::endl;
}
