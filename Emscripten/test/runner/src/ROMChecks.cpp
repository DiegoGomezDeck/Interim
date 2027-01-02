#include "ROMChecks.hpp"

#include "Room.hpp"
#include "RoomWithOwnROMs.hpp"

#include <algorithm>


ROMChecks::ROMChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void ROMChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testRoomPageRunsEachAltoWithTheROMsItNames(report); });
  checks.add([this](Report& report) { testRoomPageGivesEachAltoOfACableItsOwnROMs(report); });
  checks.add([this](Report& report) { testRoomPageSaysWhichROMsItCannotFetch(report); });
  checks.add([this](Report& report) { testRoomPageHidesWherePacksAndPROMsComeFromWhenThereAreNone(report); });
  checks.add([this](Report& report) { testRoomPageOfOneDemoOpensItAndOffersNothingElse(report); });
}

void ROMChecks::testRoomPageRunsEachAltoWithTheROMsItNames(Report& report) const {
  const Room                     room(_tests, RoomWithOwnROMs::QUERY, RoomWithOwnROMs::served());
  const JSON                     status  = room.statusOnceSettled();
  const std::vector<std::string> fetched = RoomWithOwnROMs::romsFetchedBy(room.page());
  JSON                           shown   = JSON::object({ { "status", status } });
  shown.set("fetched", JSON::parse(BrowserTests::json(fetched)));
  report.check("room: a room whose Altos name ROMs of their own starts with nothing of restricted/ on the server, and fetches the images of each folder of roms/ once", status == JSON("Running.") && fetched == RoomWithOwnROMs::files(), shown.stringify());
  const bool run = room.page().waitedForFunction("() => [0, 1, 2].every(machine => Module.roomCycles(machine) > 0)", JSON(), App::STATUS_TIMEOUT_MILLIS);
  report.check("room: every Alto with ROMs of its own runs", run, room.cycles().stringify());
  room.checkNoPageErrors(report);
}

void ROMChecks::testRoomPageGivesEachAltoOfACableItsOwnROMs(Report& report) const {
  const Room room(_tests, RoomWithOwnROMs::QUERY, RoomWithOwnROMs::withATruncatedOtherROM());
  const JSON status = room.statusOnceSettled();
  report.check("room: two Altos of a cable, in one Worker, each has the ROMs it names: a truncated image of one is not hidden by the other's", !status.isNull() && status.asString().rfind("Not started: ", 0) == 0 && status.asString().find("PROM holds") != std::string::npos, status.stringify());
}

void ROMChecks::testRoomPageSaysWhichROMsItCannotFetch(Report& report) const {
  const Room room(_tests, RoomWithOwnROMs::QUERY, RoomWithOwnROMs::withoutTheOtherROMs());
  const JSON status = room.statusOnceSettled();
  report.check("room: says it cannot fetch the ROMs of roms/other/ when an Alto names them and they are not there", !status.isNull() && status.asString().rfind("Not started: cannot fetch the ROMs of roms/other/ (roms/other/", 0) == 0, status.stringify());
  room.checkNoPageErrors(report);
}

void ROMChecks::testRoomPageHidesWherePacksAndPROMsComeFromWhenThereAreNone(Report& report) const {
  const Room room(_tests, RoomWithOwnROMs::QUERY, RoomWithOwnROMs::served());
  room.statusOnceSettled();
  const JSON shown = room.page().evaluate("() => ({ info: document.getElementById('roomDescription').checkVisibility(), origins: document.getElementById('roomOrigins').checkVisibility() })");
  report.check("room: the panel says nothing of where packs and PROMs come from when the Altos have none of them", shown == JSON::object({ { "info", true }, { "origins", false } }), shown.stringify());
}

void ROMChecks::testRoomPageOfOneDemoOpensItAndOffersNothingElse(Report& report) const {
  const Room room(_tests, "", RoomWithOwnROMs::servedAsTheOnlyDemo(_tests.build()));
  const JSON status = room.statusOnceSettled();
  report.check("room: a page that names its only demo opens it, with no room in the address", status == JSON("Running."), status.stringify());
  const JSON shown = room.page().evaluate("() => ['roomLobby', 'roomSave', 'roomStory', 'roomUse', 'roomPause', 'roomDescription'].filter(id => { const part = document.getElementById(id); part.hidden = false; return part.checkVisibility(); })");
  report.check("room: a page of only one demo offers no Lobby, no snapshot to open there, no Encyclopedia and no help on the other demos", shown == JSON::parse(R"json(["roomPause", "roomDescription"])json"), shown.stringify());
  const std::vector<std::string> requests = room.page().requests();
  const bool asked = std::any_of(requests.begin(), requests.end(), [](const std::string& request) { return request.find("using-interim") != std::string::npos; });
  report.check("room: a page of only one demo does not fetch the help on the other demos", !asked, BrowserTests::json(requests));
  room.checkNoPageErrors(report);
}
