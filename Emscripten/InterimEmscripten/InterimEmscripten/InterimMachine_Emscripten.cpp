#include "InterimMachine_Emscripten.hpp"

#include "SpeedBarsObject_Emscripten.hpp"
#include "activity/ActivityJSON.hpp"
#include "printing/PrintedPagePNG.hpp"
#include "printing/PrintedPagesPDF.hpp"
#include "session/SpeedText.hpp"

#include <emscripten/val.h>

using emscripten::val;


static const std::string NO_FOLDER = "";

InterimMachine_Emscripten::InterimMachine_Emscripten(int index, const std::string& promFolder, const Run& run, MillisClock* clock) :
  _index(index),
  _run(run),
  _clock(clock),
  _proms(promFolder),
  _runSession(run, &_proms, NO_FOLDER, this),
  _display(index, _runSession.session()->screen()),
  _speedBars()
{
}

InterimMachine_Emscripten::InterimMachine_Emscripten(int index, const std::string& promFolder, const Run& run, const MachineSnapshot& snapshot, MillisClock* clock) :
  _index(index),
  _run(run),
  _clock(clock),
  _proms(promFolder),
  _runSession(run, &_proms, snapshot, this),
  _display(index, _runSession.session()->screen()),
  _speedBars()
{
}

void InterimMachine_Emscripten::powerOff() {
  _runSession.session()->powerOff();
  showPower();
}

void InterimMachine_Emscripten::powerOn() {
  _runSession.session()->powerOn();
  _speedBars = SpeedBars();
  showPower();
}

void InterimMachine_Emscripten::showPower() const {
  val onPower = val::module_property("onAltoPower");
  if (!onPower.isUndefined()) {
    onPower(_index, _runSession.session()->isOff());
  }
}

void InterimMachine_Emscripten::step() {
  _runSession.session()->step();
}

bool InterimMachine_Emscripten::isHalted() const {
  return _runSession.session()->isHalted();
}

bool InterimMachine_Emscripten::isOff() const {
  return _runSession.session()->isOff();
}

MachineSnapshot InterimMachine_Emscripten::snapshot() const {
  return _runSession.snapshot();
}

CycledMachine* InterimMachine_Emscripten::cycledMachine() {
  return _runSession.session();
}

AltoHardware* InterimMachine_Emscripten::machine() {
  return _runSession.session()->machine();
}

long long InterimMachine_Emscripten::cycles() const {
  return _runSession.session()->cycles();
}

const DiskPackFile* InterimMachine_Emscripten::pack(DiskUnit unit) const {
  return _runSession.pack(unit);
}

PacedInput* InterimMachine_Emscripten::input() {
  return _runSession.session()->input();
}

HostPointer* InterimMachine_Emscripten::pointer() {
  return _runSession.session()->pointer();
}

void InterimMachine_Emscripten::connectAudioSink(AudioSink* sink) {
  _runSession.session()->connectAudioSink(sink);
}

double InterimMachine_Emscripten::nowMillis() {
  return _clock->nowMillis();
}

void InterimMachine_Emscripten::showFrame() {
  _display.show();
}

void InterimMachine_Emscripten::showSpeed(const Speed& speed) {
  val onSpeed = val::module_property("onAltoSpeed");
  if (!onSpeed.isUndefined()) {
    onSpeed(_index, SpeedText::withFrameTime(speed), speed.isBelowRealTime());
  }
  _speedBars.add(speed);
  val onSpeedBars = val::module_property("onAltoSpeedBars");
  if (!onSpeedBars.isUndefined()) {
    onSpeedBars(_index, SpeedBarsObject_Emscripten::of(_speedBars, speed));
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
  showPrintedPage(tray, tray.pages() - 1);
}

void InterimMachine_Emscripten::showPrintedPages() const {
  const PrintTray& tray = _runSession.session()->printTray();
  for (int index = 0; index < tray.pages(); index++) {
    showPrintedPage(tray, index);
  }
}

void InterimMachine_Emscripten::showPrintedPage(const PrintTray& tray, int index) const {
  val onPagePrinted = val::module_property("onAltoPagePrinted");
  if (!onPagePrinted.isUndefined()) {
    const std::vector<unsigned char> png = PrintedPagePNG::encode(tray.page(index));
    onPagePrinted(_index, index + 1, val(emscripten::typed_memory_view(png.size(), png.data())).call<val>("slice"));
  }
}

std::vector<unsigned char> InterimMachine_Emscripten::printedPagesPDF() const {
  return PrintedPagesPDF::encode(_runSession.session()->printTray().sheetsPrintedBy(_run));
}
