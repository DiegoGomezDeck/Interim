#include "Interim_Emscripten.hpp"

#include <emscripten/emscripten.h>


static void Interim_Emscripten_step(void* userData) {
  ((Interim_Emscripten*) userData)->step();
}

Interim_Emscripten::Interim_Emscripten(const std::string& inputID, const std::vector<std::string>& canvasIDs, const std::string& promFolder, const Room& room) :
  _displays(canvasIDs),
  _machines(machinesOf(&_displays, promFolder, room)),
  _audioOutput(),
  _focus(focusableMachines(), _audioOutput.sink()),
  _input(inputID, &_focus),
  _turns(steppedMachines())
{
}

Interim_Emscripten::~Interim_Emscripten() {
  emscripten_cancel_main_loop();
}

std::vector<std::unique_ptr<InterimMachine_Emscripten>> Interim_Emscripten::machinesOf(const MachineDisplays* displays, const std::string& promFolder, const Room& room) {
  std::vector<std::unique_ptr<InterimMachine_Emscripten>> machines;
  for (int machine = 0; machine < room.size(); machine++) {
    machines.push_back(std::make_unique<InterimMachine_Emscripten>(machine, displays, promFolder, room.machine(machine).run()));
  }
  return machines;
}

std::vector<FocusableMachine*> Interim_Emscripten::focusableMachines() const {
  std::vector<FocusableMachine*> focusable;
  for (const std::unique_ptr<InterimMachine_Emscripten>& machine : _machines) {
    focusable.push_back(machine.get());
  }
  return focusable;
}

std::vector<SteppedMachine*> Interim_Emscripten::steppedMachines() const {
  std::vector<SteppedMachine*> stepped;
  for (const std::unique_ptr<InterimMachine_Emscripten>& machine : _machines) {
    stepped.push_back(machine.get());
  }
  return stepped;
}

void Interim_Emscripten::start() {
  const int  browserFrameRate = 0;
  const bool simulateInfinite = false;
  emscripten_set_main_loop_arg(Interim_Emscripten_step, this, browserFrameRate, simulateInfinite);
}

void Interim_Emscripten::step() {
  _turns.step();
  if (_turns.isOver()) {
    emscripten_cancel_main_loop();
  }
}

AltoHardware* Interim_Emscripten::machine(int index) {
  return _machines.at((size_t) index)->machine();
}

long long Interim_Emscripten::cycles(int machine) const {
  return _machines.at((size_t) machine)->cycles();
}

const DiskPackFile* Interim_Emscripten::pack(int machine, DiskUnit unit) const {
  return _machines.at((size_t) machine)->pack(unit);
}

void Interim_Emscripten::mouseButtonDown(int button) {
  _input.mouseButtonDown(button);
}

void Interim_Emscripten::mouseButtonUp(int button) {
  _input.mouseButtonUp(button);
}

void Interim_Emscripten::paste(const std::string& text) {
  _input.paste(text);
}

std::vector<unsigned char> Interim_Emscripten::printedPagesPDF(int machine) const {
  return _machines.at((size_t) machine)->printedPagesPDF();
}

int Interim_Emscripten::size() const {
  return (int) _machines.size();
}

RoomFocus* Interim_Emscripten::focus() {
  return &_focus;
}
