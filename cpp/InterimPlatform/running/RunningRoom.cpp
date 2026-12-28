#include "RunningRoom.hpp"

#include "display/FrameBuffer.hpp"
#include "panels/PageSize.hpp"

#include <mutex>
#include <optional>
#include <stdexcept>


static const PageSize ALTO_SCREEN(FrameBuffer::WIDTH, FrameBuffer::HEIGHT);

RunningRoom::RunningRoom(const Room& room, const std::vector<RunningMachine*>& machines, AudioSink* speaker, RoomClock* clock, RoomLock* lock, RoomRunner* runner) :
  _room(room),
  _machines(machines),
  _sessions(sessionsOf(machines)),
  _clock(clock),
  _lock(lock),
  _runner(runner),
  _focus(_sessions.focusable(), speaker),
  _lockedFocus(&_focus, lock),
  _stage(&_lockedFocus, room.size(), ALTO_SCREEN),
  _pointer(&_focus, lock),
  _input(&_focus, lock)
{
  _runner->start(_sessions.stepped(), _sessions.cycled(), _clock);
}

RunningRoom::~RunningRoom() {
  switchOff();
}

RoomSessions RunningRoom::sessionsOf(const std::vector<RunningMachine*>& machines) {
  std::vector<RunSession*> sessions;
  for (RunningMachine* machine : machines) {
    sessions.push_back(machine->runSession());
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
    machine->runSession()->session()->missPackets();
  }
  _focus.resume();
  _clock->resume();
}

bool RunningRoom::isPaused() const {
  return _clock->isPaused();
}

void RunningRoom::powerOff(int machine) {
  const std::lock_guard<RoomLock> locked(*_lock);
  RunningMachine* const           off = _machines.at((size_t) machine);
  off->runSession()->session()->powerOff();
  off->showPower();
}

void RunningRoom::powerOn(int machine) {
  const std::lock_guard<RoomLock> locked(*_lock);
  RunningMachine* const           on = _machines.at((size_t) machine);
  on->runSession()->session()->powerOn();
  on->showPower();
}

RoomSnapshot RunningRoom::snapshot() {
  const std::lock_guard<RoomLock> locked(*_lock);
  refuseAHaltedMachine();
  _runner->awaitSilence();
  return _sessions.snapshot();
}

void RunningRoom::refuseAHaltedMachine() const {
  const std::optional<int> halted = _sessions.haltedOne();
  if (halted.has_value()) {
    throw std::runtime_error(_room.machine(*halted).label() + " has halted");
  }
}

RoomStage* RunningRoom::stage() {
  return &_stage;
}

int RunningRoom::shownMachine() const {
  return _stage.focused().value_or(0);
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
