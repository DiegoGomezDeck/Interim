#include "MusicChecks.hpp"

#include "AltoKeyboard.hpp"
#include "App.hpp"
#include "KeyCodes.hpp"
#include "Room.hpp"


MusicChecks::MusicChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void MusicChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testRoomPageHearsTheFocusedAltoOnly(report); });
}

std::vector<MusicChecks::Step> MusicChecks::musicSteps() {
  return {
    { 30000000, "", KeyCodes::typing("12/18 1200") },
    { 60000000, "Digit2", KeyCodes::typing("hh") },
    { 200000000, "", KeyCodes::typing("resume hh.sv2") },
    { 420000000, "", keysEndingInLF("hh p") }
  };
}

std::vector<std::string> MusicChecks::keysEndingInLF(const std::string& command) {
  std::vector<std::string> keys = KeyCodes::typing(command);
  keys.back() = "ArrowDown";
  return keys;
}

void MusicChecks::typeTheStep(const Page& page, const Step& step) {
  const AltoKeyboard keyboard(page);
  if (!step.shifted.empty()) {
    keyboard.typeShifted(step.shifted);
  }
  keyboard.type(step.keys);
}

void MusicChecks::testRoomPageHearsTheFocusedAltoOnly(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the page hears the focused Alto only")) {
    return;
  }
  const Room room(_tests);
  room.statusOnceSettled();
  const JSON boxes = room.screenBoxes();
  room.clickTheMiddleOf(boxes[0]);
  room.clickTheMiddleOf(boxes[0]);
  for (const Step& step : musicSteps()) {
    room.page().waitedForFunction("cycles => Module.roomCycles(0) > cycles || window.interimHalts.length > 0", JSON(step.cycle), MUSIC_TIMEOUT_MILLIS);
    typeTheStep(room.page(), step);
  }
  room.page().waitedForFunction("cycles => (window.interimSoundSamples[0] || 0) > 0 || Module.roomCycles(0) > cycles || window.interimHalts.length > 0", JSON(MUSIC_SILENCE_CYCLE), MUSIC_TIMEOUT_MILLIS);
  const JSON heard = room.page().evaluate("() => ({ samples: window.interimSoundSamples, cycles: Module.roomCycles(0), halts: window.interimHalts })");
  const JSON first = heard["samples"].has("0") ? heard["samples"]["0"] : JSON();
  report.check("room: the music Alto I focused plays what its help says, and the page hears its samples, sent by its Worker, and none of the other Alto's",
               !first.isNull() && first.asNumber() > 0 && !heard["samples"].has("1") && heard["halts"].size() == 0, heard.stringify());
  room.checkNoPageErrors(report);
}
