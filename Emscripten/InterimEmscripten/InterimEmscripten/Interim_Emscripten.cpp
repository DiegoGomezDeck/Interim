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

Interim_Emscripten::Interim_Emscripten(const std::string& canvasID, const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress) :
  _alto(proms, system, controlMemory, hostAddress),
  _screen(&_alto.frameBuffer()),
  _activity(_alto.machine()),
  _pacer(),
  _display(canvasID, &_screen),
  _pacedInput(_alto.devices()),
  _input(canvasID, &_pacedInput),
  _speedMeter(ONE_SECOND_MILLIS),
  _audioOutput()
{
  _activity.connectAudioSink(_alto.dac(), _audioOutput.sink());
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
  const double startMillis = nowMillis();
  const int    cycles      = _pacer.cyclesFor(startMillis);
  _alto.run(cycles);
  _pacedInput.elapse(cycles);
  showFrame();
  measureSpeed(startMillis);
  showActivity(_activity, _alto.isHalted());
  _activity.startFrame();
  if (_alto.isHalted()) {
    showHalt(_alto.haltReason(), _alto.cycles());
  }
}

long long Interim_Emscripten::cycles() const {
  return _alto.cycles();
}

void Interim_Emscripten::paste(const std::string& text) {
  _input.paste(text);
}

void Interim_Emscripten::measureSpeed(double startMillis) {
  if (_speedMeter.frameRan(_alto.cycles(), startMillis, nowMillis())) {
    showSpeed(_speedMeter.speed());
  }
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
