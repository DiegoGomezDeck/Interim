#import "Interim_iOS.hpp"

#import <QuartzCore/QuartzCore.h>


static const double   MILLIS_PER_SECOND = 1000;
static const double   SCREEN_GAP        = 8;
static const PageSize ALTO_SCREEN(606, 808);
static const PageRect NO_PAGE(0, 0, 0, 0);

Interim_iOS::Interim_iOS(const std::string& promFolder, const Room& room, const std::string& restricted) :
  _audioOutput(),
  _machines(machinesOf(promFolder, room, restricted, this)),
  _focus(focusableMachines(), _audioOutput.sink()),
  _view(&_focus, room.size(), NO_PAGE, ALTO_SCREEN, SCREEN_GAP),
  _lock(),
  _input(&_focus, &_lock)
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

int Interim_iOS::size() const {
  return (int) _machines.size();
}

InterimMachine_iOS* Interim_iOS::machine(int index) const {
  return _machines.at((size_t) index).get();
}

RoomView* Interim_iOS::view() {
  return &_view;
}

InterimMachine_iOS* Interim_iOS::shownMachine() const {
  return machine(_view.focused().value_or(0));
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

Pointer* Interim_iOS::pointer() {
  return _focus.pointer();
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
