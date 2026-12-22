#include "InterimMachine_Emscripten.hpp"

#include "activity/ActivityJSON.hpp"
#include "printing/PrintedPagePNG.hpp"
#include "printing/PrintedPagesPDF.hpp"
#include "session/ControlRAMSize.hpp"
#include "session/SpeedText.hpp"
#include "session/SystemName.hpp"

#include <emscripten/emscripten.h>
#include <emscripten/val.h>

using emscripten::val;


InterimMachine_Emscripten::InterimMachine_Emscripten(int index, const MachineDisplays* displays, const std::string& promFolder, const Run& run) :
  _index(index),
  _proms(promFolder),
  _session(&_proms, &SystemName::named(run.systemName()), &ControlRAMSize::named(run.controlRAM()), run.hostAddress(), this),
  _display(displays->displayOf(index, _session.screen())),
  _pack0(packAt(run.drive0())),
  _pack1(packAt(run.drive1())),
  _tridentPacks(run.tridents())
{
  load(DiskUnit::DP0, _pack0.get());
  load(DiskUnit::DP1, _pack1.get());
  if (run.hasTridentBoard()) {
    connectTrident();
  }
  if (run.printsOnDover()) {
    _session.connectDover();
  }
}

std::unique_ptr<DiskPackFile> InterimMachine_Emscripten::packAt(const std::string& path) {
  return path.empty() ? nullptr : std::make_unique<DiskPackFile>(path);
}

void InterimMachine_Emscripten::load(DiskUnit unit, DiskPackFile* pack) {
  if (pack != NULL) {
    _session.loadPack(unit, pack);
  }
}

void InterimMachine_Emscripten::connectTrident() {
  _session.connectTrident();
  for (int drive = 0; drive < _tridentPacks.drives(); drive++) {
    if (_tridentPacks.pack(drive) != NULL) {
      _session.loadTridentPack(drive, _tridentPacks.pack(drive));
    }
  }
}

void InterimMachine_Emscripten::step() {
  _session.step();
}

bool InterimMachine_Emscripten::isHalted() const {
  return _session.isHalted();
}

CycledMachine* InterimMachine_Emscripten::cycledMachine() {
  return &_session;
}

AltoHardware* InterimMachine_Emscripten::machine() {
  return _session.machine();
}

long long InterimMachine_Emscripten::cycles() const {
  return _session.cycles();
}

const DiskPackFile* InterimMachine_Emscripten::pack(DiskUnit unit) const {
  return unit == DiskUnit::DP0 ? _pack0.get() : _pack1.get();
}

PacedInput* InterimMachine_Emscripten::input() {
  return _session.input();
}

HostPointer* InterimMachine_Emscripten::pointer() {
  return _session.pointer();
}

void InterimMachine_Emscripten::connectAudioSink(AudioSink* sink) {
  _session.connectAudioSink(sink);
}

double InterimMachine_Emscripten::nowMillis() {
  return emscripten_get_now();
}

void InterimMachine_Emscripten::showFrame() {
  _display->show();
}

void InterimMachine_Emscripten::showSpeed(const Speed& speed) {
  val onSpeed = val::module_property("onAltoSpeed");
  if (!onSpeed.isUndefined()) {
    onSpeed(_index, SpeedText::withFrameTime(speed), speed.isBelowRealTime());
  }
}

void InterimMachine_Emscripten::showActivity(const AltoHardwareActivity& activity, bool halted) {
  val onActivity = val::module_property("onAltoActivity");
  if (!onActivity.isUndefined()) {
    onActivity(_index, ActivityJSON::of(activity, halted));
  }
}

void InterimMachine_Emscripten::showHalt(const std::string& reason, long long cycles) {
  val onHalted = val::module_property("onAltoHalted");
  if (!onHalted.isUndefined()) {
    onHalted(_index, reason, (double) cycles);
  }
}

void InterimMachine_Emscripten::pagePrinted(const PrintTray& tray) {
  val onPagePrinted = val::module_property("onAltoPagePrinted");
  if (!onPagePrinted.isUndefined()) {
    const std::vector<unsigned char> png = PrintedPagePNG::encode(tray.page(tray.pages() - 1));
    onPagePrinted(_index, tray.pages(), val(emscripten::typed_memory_view(png.size(), png.data())).call<val>("slice"));
  }
}

std::vector<unsigned char> InterimMachine_Emscripten::printedPagesPDF() const {
  return PrintedPagesPDF::encode(_session.printTray().sheets());
}
