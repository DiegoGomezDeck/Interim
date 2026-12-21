#include "Interim_Emscripten.hpp"

#include <emscripten/emscripten.h>


static void Interim_Emscripten_step(void* userData) {
  ((Interim_Emscripten*) userData)->step();
}

Interim_Emscripten::Interim_Emscripten(const std::string& canvasID, const std::string& promFolder, const Room& room) :
  _machines(machinesOf(canvasID, promFolder, room)),
  _audioOutput(),
  _focus(focusableMachines(), _audioOutput.sink()),
  _input(canvasID, &_focus)
{
}

Interim_Emscripten::~Interim_Emscripten() {
  emscripten_cancel_main_loop();
}

std::vector<std::unique_ptr<InterimMachine_Emscripten>> Interim_Emscripten::machinesOf(const std::string& canvasID, const std::string& promFolder, const Room& room) {
  std::vector<std::unique_ptr<InterimMachine_Emscripten>> machines;
  for (int machine = 0; machine < room.size(); machine++) {
    machines.push_back(std::make_unique<InterimMachine_Emscripten>(machine, canvasID, promFolder, room.machine(machine).run()));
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

const InterimMachine_Emscripten& Interim_Emscripten::firstMachine() const {
  return *_machines.front();
}

void Interim_Emscripten::start() {
  const int  browserFrameRate = 0;
  const bool simulateInfinite = false;
  emscripten_set_main_loop_arg(Interim_Emscripten_step, this, browserFrameRate, simulateInfinite);
}

void Interim_Emscripten::step() {
  for (const std::unique_ptr<InterimMachine_Emscripten>& machine : _machines) {
    machine->step();
  }
}

AltoHardware* Interim_Emscripten::machine() {
  return _machines.front()->machine();
}

long long Interim_Emscripten::cycles() const {
  return firstMachine().cycles();
}

const DiskPackFile* Interim_Emscripten::pack(DiskUnit unit) const {
  return firstMachine().pack(unit);
}

void Interim_Emscripten::paste(const std::string& text) {
  _input.paste(text);
}

std::vector<unsigned char> Interim_Emscripten::printedPagesPDF() const {
  return firstMachine().printedPagesPDF();
}
