#import "Interim_iOS.hpp"

#import "HostTurns_iOS.hpp"
#import "InfoView.h"
#import "LaneThreads_iOS.hpp"

#include "panels/InfoText.hpp"

#import <QuartzCore/QuartzCore.h>

#include <mutex>
#include <stdexcept>


static const double   MILLIS_PER_SECOND      = 1000;
static const int      LANE_FRAMES_PER_SECOND = 60;
static const PageSize ALTO_SCREEN(606, 808);

Interim_iOS::Interim_iOS(const std::string& promFolder, const Room& room, const RoomStart& start, RoomThreads threads, id<SoundEngine> soundEngine) :
  _clock(this),
  _audioOutput(soundEngine, NSNotificationCenter.defaultCenter),
  _runner(runnerOf(room, threads)),
  _log(),
  _deviceConditions(^(NSProcessInfoThermalState thermalState, bool lowPowerMode) {
    RoomLog_iOS::device(thermalState, lowPowerMode);
  }),
  _lock(_runner->lock(), this, &_log),
  _machines(machinesOf(promFolder, room, start, &_clock, &_lock, &_log)),
  _focus(focusableMachines(), _audioOutput.sink()),
  _lockedFocus(&_focus, &_lock),
  _stage(&_lockedFocus, room.size(), ALTO_SCREEN),
  _panelInfoView([[InfoView alloc] initWithLines:InfoText::of(room)]),
  _pointer(&_focus, &_lock),
  _input(&_focus, &_lock)
{
  _runner->start(steppedMachines(), cycledMachines(), &_clock);
}

Interim_iOS::~Interim_iOS() {
  switchOff();
}

std::unique_ptr<RoomRunner_iOS> Interim_iOS::runnerOf(const Room& room, RoomThreads threads) {
  if (threads == RoomThreads::LANES && room.size() > 1) {
    return std::make_unique<LaneThreads_iOS>(room.lanes(), LANE_FRAMES_PER_SECOND);
  }
  return std::make_unique<HostTurns_iOS>(room.lanes());
}

std::vector<std::unique_ptr<InterimMachine_iOS>> Interim_iOS::machinesOf(const std::string& promFolder, const Room& room, const RoomStart& start, MillisClock* clock, RoomLock* lock, RoomLog_iOS* log) {
  std::vector<std::unique_ptr<InterimMachine_iOS>> machines;
  for (int machine = 0; machine < room.size(); machine++) {
    const double startMillis = clock->nowMillis();
    machines.push_back(std::make_unique<InterimMachine_iOS>(promFolder, room, machine, start, clock, lock));
    log->ready(room.machine(machine).label(), clock->nowMillis() - startMillis);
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

void Interim_iOS::switchOff() {
  _runner->stop();
}

void Interim_iOS::pause() {
  const std::lock_guard<RoomLock> locked(_lock);
  _focus.pause();
  _clock.pause();
}

void Interim_iOS::resume() {
  const std::lock_guard<RoomLock> locked(_lock);
  for (const std::unique_ptr<InterimMachine_iOS>& machine : _machines) {
    machine->missPackets();
  }
  _focus.resume();
  _clock.resume();
}

bool Interim_iOS::isPaused() const {
  return _clock.isPaused();
}

void Interim_iOS::powerOff(int machine) {
  const std::lock_guard<RoomLock> locked(_lock);
  _machines.at((size_t) machine)->powerOff();
}

void Interim_iOS::powerOn(int machine) {
  const std::lock_guard<RoomLock> locked(_lock);
  _machines.at((size_t) machine)->powerOn();
}

RoomSnapshot Interim_iOS::snapshot() {
  const std::lock_guard<RoomLock> locked(_lock);
  std::vector<MachineSnapshot>    machines;
  refuseAHaltedMachine();
  _runner->awaitSilence();
  for (const std::unique_ptr<InterimMachine_iOS>& machine : _machines) {
    machines.push_back(machine->snapshot());
  }
  return RoomSnapshot(machines);
}

void Interim_iOS::refuseAHaltedMachine() const {
  for (const std::unique_ptr<InterimMachine_iOS>& machine : _machines) {
    if (machine->isHalted() && !machine->isOff()) {
      throw std::runtime_error(machine->label() + " has halted");
    }
  }
}

int Interim_iOS::size() const {
  return (int) _machines.size();
}

InterimMachine_iOS* Interim_iOS::machine(int index) const {
  return _machines.at((size_t) index).get();
}

RoomStage* Interim_iOS::stage() {
  return &_stage;
}

InterimMachine_iOS* Interim_iOS::shownMachine() const {
  return machine(_stage.focused().value_or(0));
}

std::vector<RunCommand> Interim_iOS::offeredCommands() const {
  if (!_stage.focused().has_value()) {
    return {};
  }
  return shownMachine()->run().commands();
}

AltoScreenView* Interim_iOS::screenView() const {
  return shownMachine()->screenView();
}

InfoView* Interim_iOS::panelInfoView() const {
  return _panelInfoView;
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
