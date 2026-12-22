#include "SpeedChecks.hpp"

#include "App.hpp"
#include "JSON.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>


const std::vector<int> SpeedChecks::DISPLAY_REFRESH_RATES  = { 30, 60, 144, 240 };
const std::string      SpeedChecks::REFRESH_AT             = R"js((hertz) => {
  const refreshMillis = 1000 / hertz;
  window.requestAnimationFrame = callback => {
    const nowMillis = performance.now();
    setTimeout(() => callback(performance.now()), (Math.floor(nowMillis / refreshMillis) + 1) * refreshMillis - nowMillis);
  };
})js";
const std::string      SpeedChecks::CYCLES_PER_SECOND      = R"js(async millis => {
  const startCycles = Module.altoCycles();
  const startMillis = performance.now();
  await new Promise(resolve => setTimeout(resolve, millis));
  return (Module.altoCycles() - startCycles) * 1000 / (performance.now() - startMillis);
})js";
const std::string      SpeedChecks::SMALLTALKS_ROOM        = "?room=rooms/smalltalks.json";
const double           SpeedChecks::REAL_CYCLES_PER_SECOND = 29.4e6 / 5;

SpeedChecks::SpeedChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources()),
  _ratios(realTimeRatiosOf(tests.build().isDebug()))
{
}

SpeedChecks::RealTimeRatios SpeedChecks::realTimeRatiosOf(bool debug) {
  return debug ? RealTimeRatios{ 0, 1.05, "no faster than real time (a debug build cannot keep up)" } : RealTimeRatios{ 0.85, 1.05, "at real time" };
}

void SpeedChecks::addTo(CheckList& checks) const {
  for (const int hertz : DISPLAY_REFRESH_RATES) {
    checks.add([this, hertz](Report& report) { testAppRunsAtRealTime(report, hertz); });
  }
  checks.add([this](Report& report) { testAppShowsItsSpeedInRedBelowRealTime(report); });
  checks.add([this](Report& report) { testRoomPageRunsARunAtRealTime(report); });
  checks.add([this](Report& report) { testRoomPageRunsEveryAltoAtRealTime(report); });
  checks.add([this](Report& report) { testRoomPageRunsItsCableLaneAsOne(report); });
}

std::string SpeedChecks::ratiosRange() const {
  return JSON(_ratios.lowest).stringify() + ".." + JSON(_ratios.highest).stringify();
}

void SpeedChecks::testAppRunsAtRealTime(Report& report, int hertz) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "runs xmsmall.dsk " + _ratios.pace + " on a " + std::to_string(hertz) + " Hz display")) {
    return;
  }
  const App    app(_tests, App::XMSMALL_RUN, {}, App::recordingCompiledFunctions(hertz == BROWSER_REFRESH_RATE ? App::InitScripts() : App::InitScripts({ { REFRESH_AT, JSON(hertz) } })));
  app.page().waitForTimeout(REAL_TIME_WARM_UP_MILLIS);
  const double ratio = app.page().evaluate(CYCLES_PER_SECOND, JSON(REAL_TIME_MEASURE_MILLIS)).asNumber() / REAL_CYCLES_PER_SECOND;
  const JSON   halt  = app.halt();
  JSON         got   = JSON::object({ { "ratio", std::round(ratio * 1000) / 1000 } });
  if (!halt.isNull()) {
    got.set("halt", halt);
  }
  report.check("app: runs xmsmall.dsk " + _ratios.pace + " on a " + std::to_string(hertz) + " Hz display, " + ratiosRange() + "× an Alto's 5.88 M cycles/s, with no halt",
               ratio >= _ratios.lowest && ratio <= _ratios.highest && halt.isNull(), got.stringify());
  app.checkNoPageErrors(report);
}

void SpeedChecks::testAppShowsItsSpeedInRedBelowRealTime(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "shows its speed in red below real time")) {
    return;
  }
  const App app(_tests, App::XMSMALL_RUN, {}, App::recordingCompiledFunctions({ { REFRESH_AT, JSON(SLOW_DISPLAY_HERTZ) } }));
  app.page().waitedForFunction("pattern => new RegExp(pattern).test(document.getElementById('altoSpeed').textContent)", App::SPEED_TEXT, SLOW_SPEED_TIMEOUT_MILLIS);
  const JSON shown = app.shownSpeed();
  report.check("app: shows its speed in red when it runs below real time, as on a " + std::to_string(SLOW_DISPLAY_HERTZ) + " Hz display, where a frame runs at most 50 ms of cycles",
               !shown["ratio"].isNull() && shown["ratio"].asNumber() < 1 && shown["colour"] == JSON(App::LIGHT_RED), shown.stringify());
  app.saveThePage(_tests.build().output("speed-red.png"));
  app.checkNoPageErrors(report);
}

std::vector<double> SpeedChecks::speedsOf(const Room& room) {
  room.page().waitForTimeout(ROOM_WARM_UP_MILLIS);
  const auto beforeAt     = std::chrono::steady_clock::now();
  const JSON beforeCycles = room.cycles();
  room.page().waitForTimeout(ROOM_SPEED_MILLIS);
  const auto          afterAt     = std::chrono::steady_clock::now();
  const JSON          afterCycles = room.cycles();
  const double        seconds     = std::chrono::duration<double>(afterAt - beforeAt).count();
  std::vector<double> speeds;
  for (size_t machine = 0; machine < afterCycles.size(); machine++) {
    speeds.push_back(std::round((afterCycles[machine].asNumber() - beforeCycles[machine].asNumber()) / seconds / REAL_CYCLES_PER_SECOND * 100) / 100);
  }
  return speeds;
}

void SpeedChecks::testRoomPageRunsARunAtRealTime(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "runs xmsmall.dsk " + _ratios.pace + " in room.html")) {
    return;
  }
  const Room room(_tests, Room::XMSMALL_RUN);
  room.statusOnceSettled();
  const std::vector<double> speeds = speedsOf(room);
  report.check("room: the Alto of a run, in its Worker, runs xmsmall.dsk " + _ratios.pace + ", " + ratiosRange() + "× an Alto's 5.88 M cycles/s, as in alto.html",
               speeds.size() == 1 && speeds[0] >= _ratios.lowest && speeds[0] <= _ratios.highest, JSON::array(std::vector<JSON>(speeds.begin(), speeds.end())).stringify());
  room.checkNoPageErrors(report);
}

void SpeedChecks::testRoomPageRunsEveryAltoAtRealTime(Report& report) const {
  if (!Room::hasItsRuns(_tests.build(), "smalltalks.json")) {
    report.log("SKIP room: every Alto of the smalltalks room runs at real time (a pack or PROM of its runs is missing in " + _resources.folder() + "/restricted)");
    return;
  }
  const Room room(_tests, SMALLTALKS_ROOM);
  room.statusOnceSettled();
  const std::vector<double> speeds   = speedsOf(room);
  const bool                realTime = speeds.size() == 3 && std::all_of(speeds.begin(), speeds.end(), [this](double speed) { return speed >= _ratios.lowest && speed <= _ratios.highest; });
  report.check("room: each of the three Altos of the smalltalks room, each in its Worker, runs " + _ratios.pace + ", " + ratiosRange() + "× an Alto's 5.88 M cycles/s, as one Alto alone does", realTime, JSON::array(std::vector<JSON>(speeds.begin(), speeds.end())).stringify());
  room.checkNoPageErrors(report);
}

void SpeedChecks::testRoomPageRunsItsCableLaneAsOne(Report& report) const {
  if (!Room::hasItsRuns(_tests.build(), "two-stations.json")) {
    report.log("SKIP room: the speed of the two Altos on the cable of the two-stations room (no PROMs or diag.dsk in " + _resources.folder() + "/restricted)");
    return;
  }
  const Room room(_tests, Room::TWO_STATIONS_ROOM);
  room.statusOnceSettled();
  const std::vector<double> speeds = speedsOf(room);
  std::string               shown;
  for (const double speed : speeds) {
    shown += (shown.empty() ? "" : "× and ") + JSON(speed).stringify();
  }
  report.log("INFO room: the two Altos on the cable of the two-stations room, one Worker, turns of one cycle, run " + shown + "× real time");
  report.check("room: the two Altos on the cable of the two-stations room run as one lane, at one speed", speeds.size() == 2 && speeds[0] > 0 && JSON(speeds[0]) == JSON(speeds[1]), JSON::array(std::vector<JSON>(speeds.begin(), speeds.end())).stringify());
  room.checkNoPageErrors(report);
}
