#include "HeadlessLane.hpp"


HeadlessLane::HeadlessLane(const std::vector<CycledMachine*>& machines) :
  _clock(),
  _lane(machines, &_clock)
{
}

void HeadlessLane::runFor(long long cycles) {
  const long long end = _lane.cycles() + cycles;
  while (_lane.cycles() < end && !_lane.isHalted()) {
    _clock.nextFrame();
    _lane.step();
  }
}

void HeadlessLane::awaitSilence() {
  _lane.awaitSilence();
}
