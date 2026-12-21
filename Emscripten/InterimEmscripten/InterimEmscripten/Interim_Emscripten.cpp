#include "Interim_Emscripten.hpp"

#include <emscripten/emscripten.h>


static void Interim_Emscripten_step(void* userData) {
  ((Interim_Emscripten*) userData)->step();
}

Interim_Emscripten::Interim_Emscripten(const std::string& inputID, const std::vector<std::string>& canvasIDs, const std::string& promFolder, const Room& room) :
  _machines(machinesOf(canvasIDs, promFolder, room)),
  _audioOutput(),
  _focus(focusableMachines(), _audioOutput.sink()),
  _input(inputID, &_focus)
{
}

Interim_Emscripten::~Interim_Emscripten() {
  emscripten_cancel_main_loop();
}

std::vector<std::unique_ptr<InterimMachine_Emscripten>> Interim_Emscripten::machinesOf(const std::vector<std::string>& canvasIDs, const std::string& promFolder, const Room& room) {
  std::vector<std::unique_ptr<InterimMachine_Emscripten>> machines;
  for (int machine = 0; machine < room.size(); machine++) {
    machines.push_back(std::make_unique<InterimMachine_Emscripten>(machine, canvasIDs.at((size_t) machine), promFolder, room.machine(machine).run()));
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

void Interim_Emscripten::start() {
  const int  browserFrameRate = 0;
  const bool simulateInfinite = false;
  emscripten_set_main_loop_arg(Interim_Emscripten_step, this, browserFrameRate, simulateInfinite);
}

void Interim_Emscripten::step() {
  for (const std::unique_ptr<InterimMachine_Emscripten>& machine : _machines) {
    if (!machine->isHalted()) {
      machine->step();
    }
  }
  if (isEveryAltoHalted()) {
    emscripten_cancel_main_loop();
  }
}

bool Interim_Emscripten::isEveryAltoHalted() const {
  for (const std::unique_ptr<InterimMachine_Emscripten>& machine : _machines) {
    if (!machine->isHalted()) {
      return false;
    }
  }
  return true;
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
