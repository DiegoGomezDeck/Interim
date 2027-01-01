#include "RunningRoom.hpp"

#include "SharedConversions.hpp"
#include "display/FrameBuffer.hpp"
#include "panels/PageSize.hpp"

#include <mutex>
#include <optional>


static const PageSize ALTO_SCREEN(FrameBuffer::WIDTH, FrameBuffer::HEIGHT);

RunningRoom::RunningRoom(const Room& room, const std::vector<RunningMachine*>& machines, RoomClock* clock, RoomLock* lock, RoomRunner* runner) :
  _room(room),
  _machines(machines),
  _sessions(sessionsOf(machines)),
  _clock(clock),
  _lock(lock),
  _runner(runner),
  _focus(_sessions.focusable()),
  _lockedFocus(&_focus, lock),
  _focuses(&_lockedFocus),
  _packs(room),
  _stage(&_focuses, room.size(), ALTO_SCREEN),
  _pointer(&_focus, lock),
  _input(&_focus, lock)
{
  start();
}

RunningRoom::RunningRoom(const Room& room, const std::vector<RunningMachine*>& machines, AudioSink* speaker, RoomClock* clock, RoomLock* lock, RoomRunner* runner) :
  _room(room),
  _machines(machines),
  _sessions(sessionsOf(machines)),
  _clock(clock),
  _lock(lock),
  _runner(runner),
  _focus(_sessions.focusable(), speaker),
  _lockedFocus(&_focus, lock),
  _focuses(&_lockedFocus),
  _packs(room),
  _stage(&_focuses, room.size(), ALTO_SCREEN),
  _pointer(&_focus, lock),
  _input(&_focus, lock)
{
  start();
}

void RunningRoom::start() {
  if (_stage.focused().has_value()) {
    _focus.focus(*_stage.focused());
  }
  _stage.wire(_packs.wiring());
  _runner->start(_sessions.stepped(), _sessions.cycled(), _clock);
}

RunningRoom::~RunningRoom() {
  switchOff();
}

RoomSessions RunningRoom::sessionsOf(const std::vector<RunningMachine*>& machines) {
  std::vector<InterimSession*> sessions;
  for (RunningMachine* machine : machines) {
    sessions.push_back(machine->session());
  }
  return RoomSessions(sessions);
}

void RunningRoom::step() {
  if (_input.hasMotion()) {
    _pointer.yieldMouse();
  }
  _input.handOverMotion();
  _runner->frame();
}

void RunningRoom::switchOff() {
  _runner->stop();
}

void RunningRoom::pause() {
  const std::lock_guard<RoomLock> locked(*_lock);
  _focus.pause();
  _clock->pause();
}

void RunningRoom::resume() {
  const std::lock_guard<RoomLock> locked(*_lock);
  for (RunningMachine* machine : _machines) {
    machine->session()->missPackets();
  }
  _focus.resume();
  _clock->resume();
}

bool RunningRoom::isPaused() const {
  return _clock->isPaused();
}

void RunningRoom::powerOff(int machine) {
  const std::lock_guard<RoomLock> locked(*_lock);
  RunningMachine* const           off = _machines.at(SharedConversions::toIndex(machine));
  off->session()->powerOff();
  off->showPower(false);
}

void RunningRoom::powerOn(int machine) {
  const std::lock_guard<RoomLock> locked(*_lock);
  RunningMachine* const           on = _machines.at(SharedConversions::toIndex(machine));
  on->session()->powerOn();
  on->showPower(true);
}

void RunningRoom::startAgain(int machine) {
  if (!_machines.at(SharedConversions::toIndex(machine))->session()->isOff()) {
    powerOff(machine);
  }
  powerOn(machine);
}

void RunningRoom::showPack(int machine, DiskUnit unit, const std::string& pack) {
  _packs.change(machine, unit, pack);
  _stage.wire(_packs.wiring());
}

void RunningRoom::followFocus(MachineFocus* follower) {
  _focuses.add(follower);
  if (_stage.focused().has_value()) {
    follower->focus(*_stage.focused());
  }
}

RoomStage* RunningRoom::stage() {
  return &_stage;
}

int RunningRoom::shownMachine() const {
  const std::optional<int> focused = _stage.focused();
  return focused.value_or(0);
}

std::vector<RunCommand> RunningRoom::offeredCommands() const {
  if (!_stage.focused().has_value()) {
    return {};
  }
  return _room.machine(shownMachine()).run().commands();
}

RoomInput* RunningRoom::input() {
  return &_input;
}

Pointer* RunningRoom::pointer() {
  return &_pointer;
}
