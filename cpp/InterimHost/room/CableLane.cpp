#include "CableLane.hpp"


CableLane::CableLane(const std::vector<CycledMachine*>& machines, MillisClock* clock) :
  _machines(machines),
  _clock(clock),
  _stations(),
  _pacer()
{
  for (CycledMachine* machine : _machines) {
    _stations.add(machine);
  }
}

void CableLane::step() {
  const double                      startMillis = _clock->nowMillis();
  const std::vector<CycledMachine*> running     = runningMachines();
  for (CycledMachine* machine : running) {
    machine->startFrame(startMillis);
  }
  _stations.run(_pacer.cyclesFor(startMillis));
  for (CycledMachine* machine : running) {
    machine->endFrame();
  }
}

std::vector<CycledMachine*> CableLane::runningMachines() const {
  std::vector<CycledMachine*> running;
  for (CycledMachine* machine : _machines) {
    if (!machine->isHalted()) {
      running.push_back(machine);
    }
  }
  return running;
}

bool CableLane::isHalted() const {
  return _stations.isHalted();
}

long long CableLane::cycles() const {
  return _stations.cycles();
}
