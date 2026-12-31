#include "HardwareSoundChecks.hpp"

#include "App.hpp"
#include "Room.hpp"
#include "Route.hpp"


const std::string HardwareSoundChecks::ONE_ALTO = R"json({"name":"One","machines":[{"label":"Only","drive0":null}]})json";
const std::string HardwareSoundChecks::NOISES   = "() => [window.interimHardwareNoises[0] || 0, window.interimHardwareNoises[1] || 0]";

HardwareSoundChecks::HardwareSoundChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void HardwareSoundChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testSoundsUntilItsSwitchSaysOtherwise(report); });
  checks.add([this](Report& report) { testFansAndMotorsHaveTheirOwnSwitch(report); });
  checks.add([this](Report& report) { testHearsTheHardwareOfEveryAltoButNotInAPause(report); });
}

void HardwareSoundChecks::testSoundsUntilItsSwitchSaysOtherwise(Report& report) const {
  const std::string state = "() => [document.getElementById('roomHardwareSound').checked, Module.isHardwareSoundOn()]";
  const Room        room(_tests, "?room=rooms/one.json", App::withoutPROMs({ { "**/rooms/one.json", Route::fulfill(200, "application/json", ONE_ALTO) } }));
  room.statusOnceSettled();
  const JSON atFirst = room.page().evaluate(state);
  room.page().evaluate("() => document.getElementById('roomHardwareSound').click()");
  const JSON off = room.page().evaluate(state);
  room.page().evaluate("() => document.getElementById('roomHardwareSound').click()");
  const JSON again = room.page().evaluate(state);
  report.check("room: the hardware of the Altos sounds at first, until Sound of the hardware, in Appearance, says otherwise",
               atFirst == JSON::array({ true, true }) && off == JSON::array({ false, false }) && again == JSON::array({ true, true }), JSON::array({ atFirst, off, again }).stringify());
  room.checkNoPageErrors(report);
}

void HardwareSoundChecks::testFansAndMotorsHaveTheirOwnSwitch(Report& report) const {
  const std::string state = "() => [document.getElementById('roomFansAndMotors').checked, document.getElementById('roomFansAndMotors').disabled, Module.areFansAndMotorsOn(), Module.isHardwareSoundOn()]";
  const Room        room(_tests, "?room=rooms/one.json", App::withoutPROMs({ { "**/rooms/one.json", Route::fulfill(200, "application/json", ONE_ALTO) } }));
  room.statusOnceSettled();
  const JSON atFirst = room.page().evaluate(state);
  room.page().evaluate("() => document.getElementById('roomFansAndMotors').click()");
  const JSON off = room.page().evaluate(state);
  room.page().evaluate("() => document.getElementById('roomHardwareSound').click()");
  const JSON allOff = room.page().evaluate(state);
  room.page().evaluate("() => document.getElementById('roomHardwareSound').click()");
  room.page().evaluate("() => document.getElementById('roomFansAndMotors').click()");
  const JSON again = room.page().evaluate(state);
  report.check("room: Fans and motors silences them and leaves the rest of the hardware, and counts only while Sound of the hardware is on",
               atFirst == JSON::array({ true, false, true, true }) && off == JSON::array({ false, false, false, true }) && allOff == JSON::array({ false, true, false, false }) && again == atFirst,
               JSON::array({ atFirst, off, allOff, again }).stringify());
  room.checkNoPageErrors(report);
}

void HardwareSoundChecks::testHearsTheHardwareOfEveryAltoButNotInAPause(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the page hears the hardware of every Alto")) {
    return;
  }
  const Room room(_tests);
  room.statusOnceSettled();
  room.page().waitForTimeout(Room::RUNNING_MILLIS);
  const JSON running = room.page().evaluate(NOISES);
  room.page().evaluate("() => document.getElementById('roomPause').click()");
  room.page().waitForTimeout(PAUSED_MILLIS);
  const JSON paused = room.page().evaluate(NOISES);
  room.page().waitForTimeout(PAUSED_MILLIS);
  const JSON later = room.page().evaluate(NOISES);
  report.check("room: the page hears the hardware of every Alto of the room, sent by its Worker, and nothing more of it in a pause",
               running[0].asNumber() > 0 && running[1].asNumber() > 0 && later == paused, JSON::array({ running, paused, later }).stringify());
  room.checkNoPageErrors(report);
}
