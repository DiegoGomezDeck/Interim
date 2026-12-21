#include "Interim_Emscripten.hpp"

#include "activity/ActivityJSON.hpp"
#include "session/ControlRAMSize.hpp"
#include "session/SpeedText.hpp"
#include "session/SystemName.hpp"

#include <emscripten/emscripten.h>
#include <emscripten/val.h>

using emscripten::val;


static void Interim_Emscripten_step(void* userData) {
  ((Interim_Emscripten*) userData)->step();
}

Interim_Emscripten::Interim_Emscripten(const std::string& canvasID, const std::string& promFolder, const Run& run) :
  _proms(promFolder),
  _session(&_proms, &SystemName::named(run.systemName()), &ControlRAMSize::named(run.controlRAM()), run.hostAddress(), this),
  _display(canvasID, _session.screen()),
  _input(canvasID, _session.input()),
  _audioOutput(),
  _pack0(packAt(run.drive0())),
  _pack1(packAt(run.drive1())),
  _tridentPacks(run.tridents())
{
  _session.connectAudioSink(_audioOutput.sink());
  load(DiskUnit::DP0, _pack0.get());
  load(DiskUnit::DP1, _pack1.get());
  if (run.hasTridentBoard()) {
    connectTrident();
  }
}

Interim_Emscripten::~Interim_Emscripten() {
  emscripten_cancel_main_loop();
}

std::unique_ptr<DiskPackFile> Interim_Emscripten::packAt(const std::string& path) {
  return path.empty() ? nullptr : std::make_unique<DiskPackFile>(path);
}

void Interim_Emscripten::load(DiskUnit unit, DiskPackFile* pack) {
  if (pack != NULL) {
    _session.loadPack(unit, pack);
  }
}

void Interim_Emscripten::connectTrident() {
  _session.connectTrident();
  for (int drive = 0; drive < _tridentPacks.drives(); drive++) {
    if (_tridentPacks.pack(drive) != NULL) {
      _session.loadTridentPack(drive, _tridentPacks.pack(drive));
    }
  }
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

const DiskPackFile* Interim_Emscripten::pack(DiskUnit unit) const {
  return unit == DiskUnit::DP0 ? _pack0.get() : _pack1.get();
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
