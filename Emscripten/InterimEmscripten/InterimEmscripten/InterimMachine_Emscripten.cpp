#include "InterimMachine_Emscripten.hpp"

#include "DeviceLightsObject_Emscripten.hpp"
#include "SpeedBarsObject_Emscripten.hpp"
#include "TypingObject_Emscripten.hpp"
#include "activity/ActivityJSON.hpp"
#include "files/InstalledPROMs.hpp"
#include "printing/PrintedPagePNG.hpp"
#include "printing/PrintedPagesPDF.hpp"
#include "session/SpeedText.hpp"

#include <emscripten/val.h>

using emscripten::typed_memory_view;
using emscripten::val;


static const std::string NO_FOLDER  = "";
static const std::string MEMFS_ROOT = "";

InterimMachine_Emscripten::InterimMachine_Emscripten(int index, const std::string& promFolder, const Run& run, MillisClock* clock) :
  _index(index),
  _run(run),
  _clock(clock),
  _proms(InstalledPROMs(MEMFS_ROOT, promFolder).of(run)),
  _runSession(run, &_proms, NO_FOLDER, this),
  _display(index, _runSession.session()->screen()),
  _speedBars(),
  _lights(),
  _sound(),
  _noises()
{
  _runSession.session()->connectAudioSink(&_sound);
  _runSession.session()->connectNoises(&_noises);
}

InterimMachine_Emscripten::InterimMachine_Emscripten(int index, const std::string& promFolder, const Run& run, const MachineSnapshot& snapshot, MillisClock* clock) :
  _index(index),
  _run(run),
  _clock(clock),
  _proms(InstalledPROMs(MEMFS_ROOT, promFolder).of(run)),
  _runSession(run, &_proms, snapshot, this),
  _display(index, _runSession.session()->screen()),
  _speedBars(),
  _lights(),
  _sound(),
  _noises()
{
  _runSession.session()->connectAudioSink(&_sound);
  _runSession.session()->connectNoises(&_noises);
}

RunSession* InterimMachine_Emscripten::runSession() {
  return &_runSession;
}

void InterimMachine_Emscripten::changePack(DiskUnit unit, const std::string& path) {
  _runSession.changePack(unit, path);
}

void InterimMachine_Emscripten::powerOff() {
  _runSession.session()->powerOff();
  _lights.turnOff();
  showLights();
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

void InterimMachine_Emscripten::sendSound() {
  if (_sound.isEmpty()) {
    return;
  }
  const std::vector<double>          cycles(_sound.cycles().begin(), _sound.cycles().end());
  const std::vector<unsigned short>& samples = _sound.samples();
  val::module_property("onAltoSound")(_index, val(typed_memory_view(cycles.size(), cycles.data())).call<val>("slice"),
                                      val(typed_memory_view(samples.size(), samples.data())).call<val>("slice"));
  _sound.clear();
}

void InterimMachine_Emscripten::sendNoises() {
  if (_noises.isEmpty()) {
    return;
  }
  const std::vector<double> cycles(_noises.cycles().begin(), _noises.cycles().end());
  std::vector<int>          kinds;
  for (const HardwareNoise noise : _noises.noises()) {
    kinds.push_back(static_cast<int>(noise));
  }
  const std::vector<int>& sizes = _noises.sizes();
  val::module_property("onAltoNoises")(_index, val(typed_memory_view(cycles.size(), cycles.data())).call<val>("slice"),
                                       val(typed_memory_view(kinds.size(), kinds.data())).call<val>("slice"),
                                       val(typed_memory_view(sizes.size(), sizes.data())).call<val>("slice"));
  _noises.clear();
}

long long InterimMachine_Emscripten::cycles() const {
  return _runSession.session()->cycles();
}

const DiskPackFile* InterimMachine_Emscripten::pack(DiskUnit unit) const {
  return _runSession.pack(unit);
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
    onSpeed(_index, SpeedText::withFrameTime(speed), speed.isBelowRealTime(), (double) speed.cycles(), speed.millis());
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
  if (_runSession.session()->typing().isAtWork()) {
    _lights.typed();
  }
  if (_runSession.session()->typing().isToShow()) {
    showTyping();
  }
  _lights.communicated(_runSession.session()->cableActivity());
  if (_lights.ran(activity)) {
    showLights();
  }
}

void InterimMachine_Emscripten::showTyping() const {
  val onTyping = val::module_property("onAltoTyping");
  if (!onTyping.isUndefined()) {
    onTyping(_index, TypingObject_Emscripten::of(_runSession.session()->typing()));
  }
}

void InterimMachine_Emscripten::showLights() const {
  val onLights = val::module_property("onAltoLights");
  if (!onLights.isUndefined()) {
    onLights(_index, DeviceLightsObject_Emscripten::of(_lights.lights()));
  }
}

void InterimMachine_Emscripten::showHalt(const std::string& reason, long long cycles) {
  val onHalted = val::module_property("onAltoHalted");
  if (!onHalted.isUndefined()) {
    onHalted(_index, reason, (double) cycles);
  }
}

void InterimMachine_Emscripten::pagePrinted(const PrintTray& tray) {
  _lights.printed();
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
