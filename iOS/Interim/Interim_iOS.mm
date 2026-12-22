#import "Interim_iOS.hpp"

#import "HostTurns_iOS.hpp"
#import "LaneThreads_iOS.hpp"

#import <QuartzCore/QuartzCore.h>


static const double   MILLIS_PER_SECOND      = 1000;
static const double   SCREEN_GAP             = 8;
static const double   SCREEN_CAPTION         = 0;
static const int      LANE_FRAMES_PER_SECOND = 60;
static const PageSize ALTO_SCREEN(606, 808);
static const PageRect NO_PAGE(0, 0, 0, 0);

Interim_iOS::Interim_iOS(const std::string& promFolder, const Room& room, const std::string& restricted, RoomThreads threads) :
  _audioOutput(),
  _runner(runnerOf(room, threads)),
  _log(),
  _lock(_runner->lock(), this, &_log),
  _machines(machinesOf(promFolder, room, restricted, this, &_lock, &_log)),
  _focus(focusableMachines(), _audioOutput.sink()),
  _lockedFocus(&_focus, &_lock),
  _view(&_lockedFocus, room.size(), NO_PAGE, ALTO_SCREEN, SCREEN_GAP, SCREEN_CAPTION),
  _pointer(&_focus, &_lock),
  _input(&_focus, &_lock)
{
  _runner->start(steppedMachines(), cycledMachines(), _machines.front().get());
}

Interim_iOS::~Interim_iOS() {
  _runner->stop();
}

std::unique_ptr<RoomRunner_iOS> Interim_iOS::runnerOf(const Room& room, RoomThreads threads) {
  if (threads == RoomThreads::LANES && room.size() > 1) {
    return std::make_unique<LaneThreads_iOS>(room.lanes(), LANE_FRAMES_PER_SECOND);
  }
  return std::make_unique<HostTurns_iOS>(room.lanes());
}

std::vector<std::unique_ptr<InterimMachine_iOS>> Interim_iOS::machinesOf(const std::string& promFolder, const Room& room, const std::string& restricted, MillisClock* clock, RoomLock* lock, RoomLog_iOS* log) {
  std::vector<std::unique_ptr<InterimMachine_iOS>> machines;
  for (int machine = 0; machine < room.size(); machine++) {
    const RoomMachine& planned     = room.machine(machine);
    const double       startMillis = clock->nowMillis();
    machines.push_back(std::make_unique<InterimMachine_iOS>(promFolder, planned.run(), restricted, clock, lock));
    log->ready(planned.label(), clock->nowMillis() - startMillis);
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

std::vector<SteppedMachine*> Interim_iOS::steppedMachines() const {
  std::vector<SteppedMachine*> stepped;
  for (const std::unique_ptr<InterimMachine_iOS>& machine : _machines) {
    stepped.push_back(machine.get());
  }
  return stepped;
}

std::vector<CycledMachine*> Interim_iOS::cycledMachines() const {
  std::vector<CycledMachine*> cycled;
  for (const std::unique_ptr<InterimMachine_iOS>& machine : _machines) {
    cycled.push_back(machine->cycledMachine());
  }
  return cycled;
}

void Interim_iOS::step() {
  if (_input.hasMotion()) {
    _pointer.yieldMouse();
  }
  _input.handOverMotion();
  _runner->frame();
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
  return &_pointer;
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
