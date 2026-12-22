#include "MusicChecks.hpp"

#include "AltoKeyboard.hpp"
#include "App.hpp"
#include "KeyCodes.hpp"
#include "Room.hpp"


const std::vector<std::string> MusicChecks::MUSIC_TYPED = { "12/18 1200", "@hh", "resume hh.sv2", "hh p" };

MusicChecks::MusicChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources()),
  _runs(tests.build().app("runs"))
{
}

void MusicChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testAppPlaysTheMusicRunAsItsHelpSays(report); });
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

void MusicChecks::testAppPlaysTheMusicRunAsItsHelpSays(Report& report) const {
  if (!_resources.bootTheAltoI()) {
    report.log("SKIP app: the run music.json plays Smalltalk-72 music on the Alto I when typed what its help says (no Alto I PROMs or no music.dsk in " + _resources.folder() + "/restricted/contralto2)");
    return;
  }
  const App         app(_tests, "?run=runs/music.json");
  const std::string run = app.page().textContent("#altoRun");
  report.check("app: ?run=runs/music.json shows the Smalltalk-72 Music System on the Alto I with the 1K control RAM", run == _runs.named("music.json")["name"].asString() + ", Alto I, 1K control RAM", JSON(run).stringify());
  const std::vector<Step> steps = musicSteps();
  for (const Step& step : steps) {
    app.page().waitedForFunction("cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined", JSON(step.cycle), MUSIC_TIMEOUT_MILLIS);
    if (&step == &steps.front()) {
      app.page().click("#altoScreen");
    }
    typeTheStep(app.page(), step);
  }
  app.page().waitedForFunction("cycles => Number(document.getElementById('activityDAC').textContent) > 0 || Module.altoCycles() > cycles || window.interimHalt !== undefined", JSON(MUSIC_SILENCE_CYCLE), MUSIC_TIMEOUT_MILLIS);
  const JSON played = app.page().evaluate("() => ({ samples: Number(document.getElementById('activityDAC').textContent), cycles: Module.altoCycles(), halt: window.interimHalt === undefined ? null : window.interimHalt })");
  app.saveTheScreen(_tests.build().output("music-screen.png"));
  std::string typed;
  for (const std::string& text : MUSIC_TYPED) {
    typed += (typed.empty() ? "" : ", ") + text;
  }
  report.check("app: the run music.json plays: typed what its help says (" + typed + ", then LF), the Alto I sends samples to the DAC before cycle " + std::to_string(MUSIC_SILENCE_CYCLE) + ", with no halt",
               played["samples"].asNumber() > 0 && played["cycles"].asNumber() <= MUSIC_SILENCE_CYCLE + 1000000 && played["halt"].isNull(), played.stringify());
  app.checkNoPageErrors(report);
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
