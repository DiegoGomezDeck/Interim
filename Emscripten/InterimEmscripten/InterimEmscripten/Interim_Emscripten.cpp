#include "Interim_Emscripten.hpp"

#include "ActivityJSON.hpp"
#include "SpeedText.hpp"

#include <emscripten/emscripten.h>
#include <emscripten/val.h>

using emscripten::val;


static const double ONE_SECOND_MILLIS = 1000;

static void Interim_Emscripten_step(void* userData) {
  ((Interim_Emscripten*) userData)->step();
}

Interim_Emscripten::Interim_Emscripten(const std::string& canvasID, const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory) :
  _microcode(proms, &system->microcodePROMs()),
  _constants(proms, &system->constantPROMs()),
  _dispatchChip(),
  _dispatch(proms, &_dispatchChip),
  _devices(),
  _dac(&_devices),
  _mainMemory(system->newMainMemory(&_dac)),
  _alto(&_microcode, &_constants, _mainMemory.get(), AltoII::DEFAULT_HOST_ADDRESS),
  _screen(&_alto.frameBuffer()),
  _runner(&_alto),
  _activity(&_alto, &_runner),
  _pacer(),
  _display(canvasID, &_screen),
  _input(canvasID, &_devices),
  _speedMeter(ONE_SECOND_MILLIS),
  _audioOutput()
{
  _alto.configureSystemType(&system->systemType());
  _alto.configureDispatchPROM(&_dispatch);
  _alto.configureControlMemory(controlMemory);
  _alto.connectMouse(_devices.mouse());
  _activity.connectAudioSink(&_dac, _audioOutput.sink());
}

Interim_Emscripten::~Interim_Emscripten() {
  emscripten_cancel_main_loop();
}

void Interim_Emscripten::loadPack(DiskUnit unit, DiskPack* pack) {
  _activity.loadPack(unit, pack);
}

void Interim_Emscripten::start() {
  const int  browserFrameRate = 0;
  const bool simulateInfinite = false;
  emscripten_set_main_loop_arg(Interim_Emscripten_step, this, browserFrameRate, simulateInfinite);
}

void Interim_Emscripten::step() {
  const double startMillis = emscripten_get_now();
  const int    cycles      = _pacer.cyclesFor(startMillis);
  _runner.run(cycles);
  _input.elapse(cycles);
  _display.show();
  measureSpeed(startMillis);
  reportActivity();
  _activity.startFrame();
  if (_runner.isHalted()) {
    emscripten_cancel_main_loop();
    reportHalt();
  }
}

long long Interim_Emscripten::cycles() const {
  return _runner.cycles();
}

void Interim_Emscripten::paste(const std::string& text) {
  _input.paste(text);
}

void Interim_Emscripten::reportHalt() const {
  val onHalted = val::module_property("onAltoHalted");
  if (!onHalted.isUndefined()) {
    onHalted(_runner.haltReason(), (double) _runner.cycles());
  }
}

void Interim_Emscripten::measureSpeed(double startMillis) {
  if (_speedMeter.frameRan(_runner.cycles(), startMillis, emscripten_get_now())) {
    reportSpeed();
  }
}

void Interim_Emscripten::reportSpeed() const {
  val onSpeed = val::module_property("onAltoSpeed");
  if (!onSpeed.isUndefined()) {
    onSpeed(SpeedText::withFrameTime(_speedMeter.speed()), _speedMeter.speed().isBelowRealTime());
  }
}

void Interim_Emscripten::reportActivity() const {
  val onActivity = val::module_property("onAltoActivity");
  if (!onActivity.isUndefined()) {
    onActivity(ActivityJSON::of(_activity, _runner.isHalted()));
  }
}
