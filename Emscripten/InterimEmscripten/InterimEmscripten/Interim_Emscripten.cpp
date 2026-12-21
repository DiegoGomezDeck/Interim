#include "Interim_Emscripten.hpp"

#include <emscripten/emscripten.h>


static void Interim_Emscripten_step(void* userData) {
  ((Interim_Emscripten*) userData)->step();
}

Interim_Emscripten::Interim_Emscripten(const std::string& canvasID, const std::string& promFolder, const Run& run) :
  _machine(canvasID, promFolder, run),
  _input(canvasID, _machine.input()),
  _audioOutput()
{
  _machine.connectAudioSink(_audioOutput.sink());
}

Interim_Emscripten::~Interim_Emscripten() {
  emscripten_cancel_main_loop();
}

void Interim_Emscripten::start() {
  const int  browserFrameRate = 0;
  const bool simulateInfinite = false;
  emscripten_set_main_loop_arg(Interim_Emscripten_step, this, browserFrameRate, simulateInfinite);
}

void Interim_Emscripten::step() {
  _machine.step();
}

AltoHardware* Interim_Emscripten::machine() {
  return _machine.machine();
}

long long Interim_Emscripten::cycles() const {
  return _machine.cycles();
}

const DiskPackFile* Interim_Emscripten::pack(DiskUnit unit) const {
  return _machine.pack(unit);
}

void Interim_Emscripten::paste(const std::string& text) {
  _input.paste(text);
}
