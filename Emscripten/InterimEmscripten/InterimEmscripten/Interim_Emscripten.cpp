#include "Interim_Emscripten.hpp"

#include "activity/ActivityJSON.hpp"
#include "session/SpeedText.hpp"

#include <emscripten/emscripten.h>
#include <emscripten/val.h>

using emscripten::val;


static void Interim_Emscripten_step(void* userData) {
  ((Interim_Emscripten*) userData)->step();
}

Interim_Emscripten::Interim_Emscripten(const std::string& canvasID, const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress) :
  _session(proms, system, controlMemory, hostAddress, this),
  _display(canvasID, _session.screen()),
  _input(canvasID, _session.input()),
  _audioOutput()
{
  _session.connectAudioSink(_audioOutput.sink());
}

Interim_Emscripten::~Interim_Emscripten() {
  emscripten_cancel_main_loop();
}

void Interim_Emscripten::loadPack(DiskUnit unit, DiskPack* pack) {
  _session.loadPack(unit, pack);
}

void Interim_Emscripten::connectTrident() {
  _session.connectTrident();
}

void Interim_Emscripten::loadTridentPack(int drive, TridentPack* pack) {
  _session.loadTridentPack(drive, pack);
}

void Interim_Emscripten::start() {
  const int  browserFrameRate = 0;
  const bool simulateInfinite = false;
  emscripten_set_main_loop_arg(Interim_Emscripten_step, this, browserFrameRate, simulateInfinite);
}

void Interim_Emscripten::step() {
  _session.step();
}

AltoHardware* Interim_Emscripten::machine() {
  return _session.machine();
}

long long Interim_Emscripten::cycles() const {
  return _session.cycles();
}

void Interim_Emscripten::paste(const std::string& text) {
  _input.paste(text);
}

double Interim_Emscripten::nowMillis() {
  return emscripten_get_now();
}

void Interim_Emscripten::showFrame() {
  _display.show();
}

void Interim_Emscripten::showSpeed(const Speed& speed) {
  val onSpeed = val::module_property("onAltoSpeed");
  if (!onSpeed.isUndefined()) {
    onSpeed(SpeedText::withFrameTime(speed), speed.isBelowRealTime());
  }
}

void Interim_Emscripten::showActivity(const AltoHardwareActivity& activity, bool halted) {
  val onActivity = val::module_property("onAltoActivity");
  if (!onActivity.isUndefined()) {
    onActivity(ActivityJSON::of(activity, halted));
  }
}

void Interim_Emscripten::showHalt(const std::string& reason, long long cycles) {
  emscripten_cancel_main_loop();
  val onHalted = val::module_property("onAltoHalted");
  if (!onHalted.isUndefined()) {
    onHalted(reason, (double) cycles);
  }
}
