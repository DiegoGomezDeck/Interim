#include "SmalltalkChecks.hpp"

#include "KeyCodes.hpp"


const std::string                               SmalltalkChecks::MASTSTLK_COMMAND   = "altost80 altost80feb8.im";
const std::vector<SmalltalkChecks::Smalltalk80> SmalltalkChecks::SMALLTALK_80_RUNS  = {
  { "st80-asprstlk.json", "asprstlk.dsk", "fillram;d80load alto.im", 400000000, "st80-asprstlk-screen.png" },
  { "st80-st80src.json", "st80src.dsk", "fillram;alto80load alto.im", 400000000, "st80-st80src-screen.png" },
  { "st80-st80src.json", "st80src.dsk", "fillram;alto80load snapshot.im", 400000000, "st80-st80src-snapshot-screen.png" }
};
const App::Rows                                 SmalltalkChecks::BELOW_SMALLTALK_80 = { 600, 808 };
const std::string                               SmalltalkChecks::SMALLTALK_80_STATE = R"js(rows => {
  const data = document.getElementById('altoScreen').getContext('2d').getImageData(0, rows.top, 606, rows.bottom - rows.top).data;
  let black = 0;
  for (let i = 0; i < data.length; i += 4) {
    black += data[i] === 0 ? 1 : 0;
  }
  return { smalltalk80: black >= 0.99 * data.length / 4, cycles: Module.altoCycles(), halt: window.interimHalt === undefined ? null : window.interimHalt };
})js";

SmalltalkChecks::SmalltalkChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void SmalltalkChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testAppRunsSmalltalk80WithThe3KControlRAM(report); });
  for (const Smalltalk80& smalltalk80 : SMALLTALK_80_RUNS) {
    checks.add([this, &smalltalk80](Report& report) { testAppRunsSmalltalk80OfTheRun(report, smalltalk80); });
  }
}

JSON SmalltalkChecks::loadSmalltalk80(const App& app, const std::string& command, long long cycle) {
  app.page().waitedForFunction("cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  app.page().click("#altoScreen");
  app.typeOnTheAlto(KeyCodes::typing(command));
  app.page().waitedForFunction("cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined", JSON(cycle), ST80_TIMEOUT_MILLIS);
  return app.page().evaluate(SMALLTALK_80_STATE, JSON::object({ { "top", BELOW_SMALLTALK_80.top }, { "bottom", BELOW_SMALLTALK_80.bottom } }));
}

void SmalltalkChecks::testAppRunsSmalltalk80WithThe3KControlRAM(Report& report) const {
  const std::string maststlk = _resources.file(Resources::MASTSTLK);
  if (!_resources.bootXMSMALL() || !_resources.has(Resources::MASTSTLK)) {
    report.log("SKIP app: the run st80-maststlk.json, with the 3K control RAM, loads Smalltalk-80, also after a reset; with 1K it does not (no PROMs or no " + maststlk + ")");
    return;
  }
  {
    const App         app(_tests, "?run=runs/st80-maststlk.json");
    app.page().waitedForFunction("() => document.getElementById('altoRun').textContent !== 'none'", JSON(), App::STATUS_TIMEOUT_MILLIS);
    const std::string run = app.page().textContent("#altoRun");
    report.check("app: ?run=runs/st80-maststlk.json shows Smalltalk-80 (maststlk) with the 3K control RAM", run == "Smalltalk-80 (maststlk), Alto II XM, 3K control RAM", JSON(run).stringify());
    app.page().waitedForFunction("cycles => Module.altoCycles() > cycles", JSON(App::RESET_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
    app.chooseFromMyComputer(0, maststlk);
    app.waitForTheStatusIncluding("from your computer");
    const JSON loaded = loadSmalltalk80(app, MASTSTLK_COMMAND, ST80_CYCLE);
    app.saveTheScreen(_tests.build().output("smalltalk-80-screen.png"));
    report.check("app: after a reset with maststlk.dsk from the computer, the 3K control RAM of the run runs Smalltalk-80 at cycle " + std::to_string(ST80_CYCLE) + " with \"altost80 altost80feb8.im\" typed at the Executive: its screen ends in black from row " + std::to_string(BELOW_SMALLTALK_80.top) + ", with no halt",
                 loaded["smalltalk80"].asBoolean() && loaded["halt"].isNull(), loaded.stringify());
    app.checkNoPageErrors(report);
  }
  const JSON oneK = JSON::parse(R"json({"name":"Smalltalk-80 (maststlk) with 1K","controlRAM":"1K","drive0":"disks/diablo/good/maststlk.dsk","drive1":null})json");
  const App  withOneK(_tests, "?run=runs/st80-1k.json", { { "**/runs/st80-1k.json", App::servedRun(oneK) } });
  const JSON failed = loadSmalltalk80(withOneK, MASTSTLK_COMMAND, ST80_CYCLE);
  withOneK.saveTheScreen(_tests.build().output("smalltalk-80-1k-screen.png"));
  report.check("app: the same pack in a run with the 1K control RAM does not run Smalltalk-80 at cycle " + std::to_string(ST80_CYCLE) + ": the run's control RAM reaches the Alto", !failed["smalltalk80"].asBoolean(), failed.stringify());
  withOneK.checkNoPageErrors(report);
}

void SmalltalkChecks::testAppRunsSmalltalk80OfTheRun(Report& report, const Smalltalk80& smalltalk80) const {
  const std::string relative = "restricted/disks/diablo/good/" + smalltalk80.pack;
  if (!_resources.bootXMSMALL() || !_resources.has(relative)) {
    report.log("SKIP app: the run " + smalltalk80.file + ", with the 3K control RAM, runs Smalltalk-80 (no PROMs or no " + _resources.file(relative) + ")");
    return;
  }
  const App  app(_tests, "?run=runs/" + smalltalk80.file);
  const JSON loaded = loadSmalltalk80(app, smalltalk80.command, smalltalk80.cycle);
  app.saveTheScreen(_tests.build().output(smalltalk80.screenshot));
  report.check("app: the run " + smalltalk80.file + ", with the 3K control RAM, runs Smalltalk-80 at cycle " + std::to_string(smalltalk80.cycle) + " with \"" + smalltalk80.command + "\" typed at the Executive: its screen ends in black from row " + std::to_string(BELOW_SMALLTALK_80.top) + ", with no halt",
               loaded["smalltalk80"].asBoolean() && loaded["halt"].isNull(), loaded.stringify());
  app.checkNoPageErrors(report);
}
