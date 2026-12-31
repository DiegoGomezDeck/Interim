#include "LaneWorker_Emscripten.hpp"

#include <emscripten/emscripten.h>
#include <emscripten/val.h>

using emscripten::typed_memory_view;
using emscripten::val;


static void LaneWorker_Emscripten_step(void* userData) {
  ((LaneWorker_Emscripten*) userData)->step();
}

LaneWorker_Emscripten::LaneWorker_Emscripten(const std::string& promFolder, const std::vector<Run>& runs, const RoomLane& lane, bool applePlatform) :
  LaneWorker_Emscripten(lane, applePlatform, [&promFolder, &runs](int machine, MillisClock* clock) {
    return std::make_unique<InterimMachine_Emscripten>(machine, promFolder, runs[(size_t) machine], clock);
  })
{
}

LaneWorker_Emscripten::LaneWorker_Emscripten(const std::string& promFolder, const Room& room, const RoomSnapshot& snapshot, const RoomLane& lane, bool applePlatform) :
  LaneWorker_Emscripten(lane, applePlatform, [&promFolder, &room, &snapshot](int machine, MillisClock* clock) {
    return std::make_unique<InterimMachine_Emscripten>(machine, promFolder, room.machine(machine).run(), snapshot.machinesFor(room).at((size_t) machine), clock);
  })
{
}

LaneWorker_Emscripten::LaneWorker_Emscripten(const RoomLane& lane, bool applePlatform, const MachineMaker& make) :
  _browser(),
  _clock(&_browser),
  _roomMachines(roomMachinesOf(lane)),
  _machines(machinesOf(_roomMachines, make, &_clock)),
  _runSessions(runSessionsOf(_machines)),
  _sessions(_runSessions.sessions()),
  _sound(),
  _focus(_sessions.focusable(), &_sound),
  _input(&_focus, applePlatform),
  _altoThreads(AltoThreads::countFor(lane.size()), keepPriority),
  _turns(lane, _sessions.stepped(), _sessions.cycled(), &_clock),
  _focused(NOT_FOCUSED)
{
  _turns.giveTurnsWith(&_altoThreads);
}

LaneWorker_Emscripten::~LaneWorker_Emscripten() {
  emscripten_cancel_main_loop();
}

void LaneWorker_Emscripten::keepPriority() {
}

std::vector<int> LaneWorker_Emscripten::roomMachinesOf(const RoomLane& lane) {
  std::vector<int> machines;
  for (int index = 0; index < lane.size(); index++) {
    machines.push_back(lane.machine(index));
  }
  return machines;
}

std::vector<std::unique_ptr<InterimMachine_Emscripten>> LaneWorker_Emscripten::machinesOf(const std::vector<int>& roomMachines, const MachineMaker& make, MillisClock* clock) {
  std::vector<std::unique_ptr<InterimMachine_Emscripten>> machines;
  for (const int machine : roomMachines) {
    machines.push_back(make(machine, clock));
  }
  return machines;
}

RunSessions LaneWorker_Emscripten::runSessionsOf(const std::vector<std::unique_ptr<InterimMachine_Emscripten>>& machines) {
  std::vector<RunSession*> sessions;
  for (const std::unique_ptr<InterimMachine_Emscripten>& machine : machines) {
    sessions.push_back(machine->runSession());
  }
  return RunSessions(sessions);
}

void LaneWorker_Emscripten::start() {
  for (const std::unique_ptr<InterimMachine_Emscripten>& machine : _machines) {
    machine->showPower();
    machine->showPrintedPages();
  }
  const int  browserFrameRate = 0;
  const bool simulateInfinite = false;
  emscripten_set_main_loop_arg(LaneWorker_Emscripten_step, this, browserFrameRate, simulateInfinite);
}

void LaneWorker_Emscripten::step() {
  _turns.step();
  sendCycles();
  sendSound();
  sendNoises();
}

void LaneWorker_Emscripten::sendCycles() const {
  val onCycles = val::module_property("onAltoCycles");
  for (size_t index = 0; index < _machines.size(); index++) {
    onCycles(_roomMachines[index], (double) _machines[index]->cycles());
  }
}

void LaneWorker_Emscripten::sendSound() {
  if (_sound.isEmpty()) {
    return;
  }
  const std::vector<double>          cycles(_sound.cycles().begin(), _sound.cycles().end());
  const std::vector<unsigned short>& samples = _sound.samples();
  val::module_property("onRoomSound")(_focused, val(typed_memory_view(cycles.size(), cycles.data())).call<val>("slice"),
                                      val(typed_memory_view(samples.size(), samples.data())).call<val>("slice"));
  _sound.clear();
}

void LaneWorker_Emscripten::sendNoises() const {
  for (const std::unique_ptr<InterimMachine_Emscripten>& machine : _machines) {
    machine->sendNoises();
  }
}

int LaneWorker_Emscripten::laneIndexOf(int roomMachine) const {
  for (size_t index = 0; index < _roomMachines.size(); index++) {
    if (_roomMachines[index] == roomMachine) {
      return (int) index;
    }
  }
  return NOT_FOCUSED;
}

void LaneWorker_Emscripten::focus(int roomMachine) {
  const int laneIndex = laneIndexOf(roomMachine);
  _sound.clear();
  if (laneIndex == NOT_FOCUSED) {
    _focused = NOT_FOCUSED;
    _focus.overview();
    return;
  }
  _focused = roomMachine;
  _focus.focus(laneIndex);
}

void LaneWorker_Emscripten::pause() {
  _focus.pause();
  _clock.pause();
}

void LaneWorker_Emscripten::resume() {
  _focus.resume();
  _clock.resume();
}

void LaneWorker_Emscripten::powerOff(int roomMachine) {
  machine(roomMachine).powerOff();
}

void LaneWorker_Emscripten::powerOn(int roomMachine) {
  machine(roomMachine).powerOn();
}

std::optional<int> LaneWorker_Emscripten::haltedMachine() const {
  const std::optional<int> halted = _sessions.haltedOne();
  return halted.has_value() ? std::optional<int>(_roomMachines[(size_t) *halted]) : std::nullopt;
}

RoomSnapshot LaneWorker_Emscripten::snapshot() {
  _turns.awaitSilence();
  return _runSessions.snapshot();
}

BrowserInput* LaneWorker_Emscripten::input() {
  return &_input;
}

InterimMachine_Emscripten& LaneWorker_Emscripten::machine(int roomMachine) const {
  return *_machines[(size_t) laneIndexOf(roomMachine)];
}

const std::vector<unsigned char>& LaneWorker_Emscripten::packImage(int roomMachine, DiskUnit unit) const {
  return machine(roomMachine).pack(unit)->bytes();
}

std::vector<unsigned char> LaneWorker_Emscripten::printedPagesPDF(int roomMachine) const {
  return machine(roomMachine).printedPagesPDF();
}
