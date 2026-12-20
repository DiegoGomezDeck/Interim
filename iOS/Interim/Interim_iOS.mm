#import "Interim_iOS.hpp"

#import <QuartzCore/QuartzCore.h>


static const double MILLIS_PER_SECOND = 1000;

Interim_iOS::Interim_iOS(const std::string& promFolder, const Room& room, const std::string& restricted) :
  _audioOutput(),
  _machines(machinesOf(promFolder, room, restricted, this)),
  _focus(focusableMachines(), _audioOutput.sink()),
  _input(&_focus)
{
}

std::vector<std::unique_ptr<InterimMachine_iOS>> Interim_iOS::machinesOf(const std::string& promFolder, const Room& room, const std::string& restricted, HostClock* clock) {
  std::vector<std::unique_ptr<InterimMachine_iOS>> machines;
  for (int machine = 0; machine < room.size(); machine++) {
    machines.push_back(std::make_unique<InterimMachine_iOS>(promFolder, room.machine(machine).run(), restricted, clock));
  }
  return machines;
}

std::vector<FocusableMachine*> Interim_iOS::focusableMachines() const {
  std::vector<FocusableMachine*> focusable;
  for (const std::unique_ptr<InterimMachine_iOS>& machine : _machines) {
    focusable.push_back(machine.get());
  }
  return focusable;
}

void Interim_iOS::step() {
  if (_input.hasMotion()) {
    pointer()->yieldMouse();
  }
  _input.handOverMotion();
  for (const std::unique_ptr<InterimMachine_iOS>& machine : _machines) {
    machine->step();
  }
}

InterimMachine_iOS* Interim_iOS::shownMachine() const {
  return _machines.front().get();
}

AltoScreenView* Interim_iOS::screenView() const {
  return shownMachine()->screenView();
}

InfoView* Interim_iOS::panelInfoView() const {
  return shownMachine()->panelInfoView();
}

PrintTrayView* Interim_iOS::printTrayView() const {
  return shownMachine()->printTrayView();
}

InputDevices_iOS* Interim_iOS::input() {
  return &_input;
}

HostPointer* Interim_iOS::pointer() {
  return shownMachine()->pointer();
}

const AltoScreen* Interim_iOS::screen() const {
  return shownMachine()->screen();
}

const PeerCable* Interim_iOS::peerCable() const {
  return shownMachine()->peerCable();
}

long long Interim_iOS::cycles() const {
  return shownMachine()->cycles();
}

double Interim_iOS::nowMillis() {
  return CACurrentMediaTime() * MILLIS_PER_SECOND;
}
