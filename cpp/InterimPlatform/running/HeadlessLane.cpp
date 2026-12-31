#include "HeadlessLane.hpp"

#include "SharedConversions.hpp"


HeadlessLane::HeadlessLane(const std::vector<CycledMachine*>& machines) :
  _altoThreads(AltoThreads::countFor(SharedConversions::toInt(machines.size())), keepPriority),
  _clock(),
  _lane(machines, &_clock)
{
  _lane.giveTurnsWith(&_altoThreads);
}

void HeadlessLane::keepPriority() {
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
