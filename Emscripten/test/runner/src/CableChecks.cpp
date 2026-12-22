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
  checks.add([this](Report& report) { testRoomPageMovesAFileOverTheRoomsCable(report); });
}

void CableChecks::focus(const Room& room, int machine) {
  room.clickTheMiddleOf(room.screenBoxes()[static_cast<size_t>(machine)]);
  room.page().waitForTimeout(App::ANSWER_MILLIS);
}

void CableChecks::paste(const Room& room, const std::string& text) {
  room.page().evaluate(PASTE, text);
}

void CableChecks::runOnFor(const Room& room, long long cycles) {
  const long long from = static_cast<long long>(room.cycles()[FIRST_STATION].asNumber());
  room.page().waitForFunction("([machine, until]) => Module.roomCycles(machine) >= until || window.interimHalts.length > 0", JSON::array({ FIRST_STATION, from + cycles }), CABLE_TIMEOUT_MILLIS);
}

std::string CableChecks::inkOf(const Room& room, int machine, const Line& line) {
  return room.page().evaluate(INK_OF_LINE, JSON::array({ Room::screenOf(machine), line.top, line.rows })).asString();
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
