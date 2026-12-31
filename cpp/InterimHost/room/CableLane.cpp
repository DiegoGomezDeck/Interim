#include "CableLane.hpp"

#include <stdexcept>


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

void CableLane::giveTurnsWith(EthernetTurns* turns) {
  _stations.giveTurnsWith(turns);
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

void CableLane::awaitSilence() {
  const long long end = cycles() + LONGEST_WAIT_CYCLES;
  while (!_stations.isCableSilent()) {
    if (cycles() == end) {
      throw std::runtime_error("no snapshot: after one more second of Alto time there is still a packet on the Ethernet cable");
    }
    _stations.run(ONE_CYCLE);
  }
}
