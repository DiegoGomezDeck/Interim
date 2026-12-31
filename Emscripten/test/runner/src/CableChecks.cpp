#include "CableChecks.hpp"

#include "App.hpp"
#include "JSON.hpp"

#include <algorithm>


const CableChecks::Line CableChecks::USER_TYPE_TEXT_LINE   = { 270, 12 };
const CableChecks::Line CableChecks::SERVER_TYPE_TEXT_LINE = { 144, 12 };
const std::string       CableChecks::PASTE                 = R"js(text => {
  const data = new DataTransfer();
  data.setData('text/plain', text);
  document.getElementById('roomScreens').dispatchEvent(new ClipboardEvent('paste', { clipboardData: data, bubbles: true, cancelable: true }));
})js";
const std::string       CableChecks::INK_OF_LINE           = R"js(([id, top, rows]) =>
  Array.from(document.getElementById(id).getContext('2d').getImageData(0, top, 606, rows).data).filter((value, index) => index % 4 === 0).map(value => value === 0 ? 1 : 0).join(''))js";

CableChecks::CableChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void CableChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testRoomPageRunsTheAltosOnItsCableInThreads(report); });
  checks.add([this](Report& report) { testRoomPageRunsItsCableWithoutThreads(report); });
  checks.add([this](Report& report) { testRoomPageMovesAFileOverTheRoomsCable(report); });
}

void CableChecks::focus(const Room& room, int machine) {
  if (room.page().evaluate("() => Module.roomFocused()") != JSON(machine)) {
    room.clickTheMiddleOf(room.screenBoxes()[static_cast<size_t>(machine)]);
  }
  App::waitForTheAnswerOf(room.page(), machine);
}

void CableChecks::paste(const Room& room, const std::string& text) {
  room.page().evaluate(PASTE, text);
}

void CableChecks::runOnFor(const Room& room, long long cycles) {
  App::waitForCycles(room.page(), FIRST_STATION, cycles, CABLE_TIMEOUT_MILLIS);
}

std::string CableChecks::inkOf(const Room& room, int machine, const Line& line) {
  return room.page().evaluate(INK_OF_LINE, JSON::array({ Room::screenOf(machine), line.top, line.rows })).asString();
}

bool CableChecks::runsItsCable(const Room& room, bool inThreads) {
  room.statusOnceSettled();
  const JSON                     before   = room.cycles();
  const bool                     inStep   = room.page().waitedForFunction("cycles => Module.roomCycles(0) > cycles && Module.roomCycles(0) === Module.roomCycles(1)", before[0], App::STATUS_TIMEOUT_MILLIS);
  const std::vector<std::string> requests = room.page().requests();
  const bool                     threaded = std::find(requests.begin(), requests.end(), "/app/InterimAppEmscriptenThreads.js") != requests.end();
  return inStep && threaded == inThreads;
}

void CableChecks::testRoomPageRunsTheAltosOnItsCableInThreads(Report& report) const {
  if (!Room::hasItsRuns(_tests.build(), "two-stations.json")) {
    report.log("SKIP room: the Altos on the cable of the two-stations room run each on a thread (no PROMs or diag.dsk in " + _tests.build().resources() + "/restricted)");
    return;
  }
  const Room room(_tests, Room::TWO_STATIONS_ROOM);
  report.check("room: a page isolated from other origins runs the Altos on the room's cable with the wasm that has threads, in step", runsItsCable(room, true), BrowserTests::json(room.page().requests()));
  room.checkNoPageErrors(report);
}

void CableChecks::testRoomPageRunsItsCableWithoutThreads(Report& report) const {
  if (!Room::hasItsRuns(_tests.build(), "two-stations.json")) {
    report.log("SKIP room: the Altos on the cable of the two-stations room run where the page has no threads (no PROMs or diag.dsk in " + _tests.build().resources() + "/restricted)");
    return;
  }
  const Room notIsolated(_tests, Room::TWO_STATIONS_ROOM, { { "**/room.html**", Route::withoutIsolation() } });
  report.check("room: a page that its server does not isolate from other origins runs the Altos on the room's cable in turns, with the wasm that has no threads", runsItsCable(notIsolated, false), BrowserTests::json(notIsolated.page().requests()));
  notIsolated.checkNoPageErrors(report);
  const Room noSharing(_tests, Room::TWO_STATIONS_ROOM, {}, { { "() => { delete window.SharedArrayBuffer; }", JSON() } });
  report.check("room: a browser that isolates the page but shares no memory, as WebKitGTK, runs the Altos on the room's cable in turns, with the wasm that has no threads", runsItsCable(noSharing, false), BrowserTests::json(noSharing.page().requests()));
  noSharing.checkNoPageErrors(report);
  const Room noMemory(_tests, Room::TWO_STATIONS_ROOM, { { "**/InterimAppEmscriptenThreads.js", Route::fulfill(200, "text/javascript", "throw new RangeError('no shared memory');") } });
  noMemory.statusOnceSettled();
  const bool runs = noMemory.page().waitedForFunction("() => Module.roomCycles(0) > 0", JSON(), App::STATUS_TIMEOUT_MILLIS);
  report.check("room: where the wasm with threads does not start, as in a browser short of shared memory, the Altos on the cable run in turns with the other", runs, noMemory.cycles().stringify());
  noMemory.checkNoPageErrors(report);
}

void CableChecks::testRoomPageMovesAFileOverTheRoomsCable(Report& report) const {
  if (!Room::hasItsRuns(_tests.build(), "two-stations.json")) {
    report.log("SKIP room: FTP moves DIAG.CM over the cable of the two-stations room (no PROMs or diag.dsk in " + _tests.build().resources() + "/restricted)");
    return;
  }
  const Room room(_tests, Room::TWO_STATIONS_ROOM);
  room.statusOnceSettled();
  room.page().waitForFunction("cycles => Module.roomCycles(0) > cycles || window.interimHalts.length > 0", JSON(EXECUTIVE_CYCLE), CABLE_TIMEOUT_MILLIS);
  focus(room, FIRST_STATION);
  paste(room, "Delete DIAG.CM\r");
  runOnFor(room, DELETED_CYCLES);
  paste(room, "Ftp\r");
  focus(room, SECOND_STATION);
  paste(room, "Ftp\r");
  runOnFor(room, FTP_CYCLES);
  focus(room, FIRST_STATION);
  paste(room, "102#\r");
  runOnFor(room, CONNECTED_CYCLES);
  paste(room, "Retrieve DIAG.CM\r");
  runOnFor(room, ASKED_CYCLES);
  paste(room, "\r");
  runOnFor(room, RETRIEVED_CYCLES);
  const std::string user   = inkOf(room, FIRST_STATION, USER_TYPE_TEXT_LINE);
  const std::string server = inkOf(room, SECOND_STATION, SERVER_TYPE_TEXT_LINE);
  room.saveTheScreenOf(FIRST_STATION, _tests.build().output("room-two-stations-101.png"));
  room.saveTheScreenOf(SECOND_STATION, _tests.build().output("room-two-stations-102.png"));
  room.saveThePage(_tests.build().output("room-two-stations.png"));
  const JSON halts   = room.page().evaluate("() => window.interimHalts");
  const JSON counted = JSON::object({ { "userInk", static_cast<size_t>(std::count(user.begin(), user.end(), '1')) }, { "serverInk", static_cast<size_t>(std::count(server.begin(), server.end(), '1')) }, { "same", user == server }, { "halts", halts } });
  report.check("room: on the two-stations room, with DIAG.CM deleted on station 101, Ftp on both, 102# and Retrieve DIAG.CM on 101, station 102 sends DIAG.CM over the room's cable: the line 101's FTP User counts it with is the line 102's FTP Server counts it with, ink for ink (Type Text...2659 bytes; screenshots room-two-stations-101.png, -102.png)",
               user.find('1') != std::string::npos && user == server && halts.size() == 0, counted.stringify());
  room.checkNoPageErrors(report);
}
