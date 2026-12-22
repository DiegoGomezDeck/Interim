#include "CableLane.hpp"


CableLane::CableLane(const std::vector<CycledMachine*>& machines, MillisClock* clock) :
  _machines(machines),
  _clock(clock),
  _hub(),
  _ports(portsOn(&_hub, machines.size())),
  _pacer()
{
  plugInMachines();
}

std::vector<std::unique_ptr<EthernetHubPort>> CableLane::portsOn(EthernetHub* hub, size_t count) {
  std::vector<std::unique_ptr<EthernetHubPort>> ports;
  for (size_t port = 0; port < count; port++) {
    ports.push_back(std::make_unique<EthernetHubPort>(hub));
  }
  return ports;
}

void CableLane::plugInMachines() {
  for (size_t machine = 0; machine < _machines.size(); machine++) {
    _hub.plug(_ports[machine].get());
    _machines[machine]->plugInto(_ports[machine].get());
  }
}

void CableLane::step() {
  const double                      startMillis = _clock->nowMillis();
  const std::vector<CycledMachine*> running     = runningMachines();
  for (CycledMachine* machine : running) {
    machine->startFrame(startMillis);
  }
  runInTurns(running, _pacer.cyclesFor(startMillis));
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

void CableLane::runInTurns(const std::vector<CycledMachine*>& running, int cycles) {
  for (int cycle = 0; cycle < cycles; cycle++) {
    for (CycledMachine* machine : running) {
      machine->cycle();
    }
    _hub.cycle();
  }
}

bool CableLane::isHalted() const {
  return runningMachines().empty();
}

long long CableLane::cycles() const {
  return _hub.cycles();
}
