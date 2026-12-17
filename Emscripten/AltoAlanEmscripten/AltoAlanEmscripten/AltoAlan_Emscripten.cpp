#include "AltoAlan_Emscripten.hpp"

#include <emscripten/emscripten.h>
#include <emscripten/val.h>

using emscripten::val;


static void AltoAlan_Emscripten_step(void* userData) {
  ((AltoAlan_Emscripten*) userData)->step();
}

AltoAlan_Emscripten::AltoAlan_Emscripten(const std::string& canvasID, const PROMImages* proms) :
  _microcode(proms),
  _constants(proms),
  _devices(),
  _alto(&_microcode, &_constants, &_devices),
  _screen(&_alto.displayFrame()),
  _runner(&_alto),
  _display(canvasID, &_screen),
  _input(canvasID, &_devices)
{
  _alto.connectMouse(_devices.mouse());
}

void AltoAlan_Emscripten::loadPack(int drive, const DiskPack* pack) {
  _alto.loadPack(drive, pack);
}

void AltoAlan_Emscripten::start() {
  const int  browserFrameRate = 0;
  const bool simulateInfinite = false;
  emscripten_set_main_loop_arg(AltoAlan_Emscripten_step, this, browserFrameRate, simulateInfinite);
}

void AltoAlan_Emscripten::step() {
  _runner.runFrame();
  _display.show();
  if (_runner.isHalted()) {
    emscripten_cancel_main_loop();
    reportHalt();
  }
}

void AltoAlan_Emscripten::reportHalt() const {
  val onHalted = val::module_property("onAltoHalted");
  if (!onHalted.isUndefined()) {
    onHalted(_runner.haltReason(), (double) _runner.cycles());
  }
}
