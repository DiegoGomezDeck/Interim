#include "SaveSnapshotChecks.hpp"

#include "App.hpp"
#include "Device.hpp"
#include "RoomWithOwnROMs.hpp"
#include "Route.hpp"


const std::string SaveSnapshotChecks::THREE_ALTOS    = R"json({"name":"Three","machines":[{"label":"Client","hostAddress":"101","drive0":"contralto2/Disks/xmsmall.dsk"},
  {"label":"Alone","drive0":"contralto2/Disks/xmsmall.dsk"},
  {"label":"Server","hostAddress":"102","drive0":"contralto2/Disks/xmsmall.dsk"}]})json";
const std::string SaveSnapshotChecks::SHOWN_QUESTION = R"js(() => {
  const question = document.getElementById('saveQuestion');
  const box      = question.getBoundingClientRect();
  return {
    shown:     question.checkVisibility(),
    inThePage: box.left >= 0 && box.top >= 0 && box.right <= window.innerWidth && box.bottom <= window.innerHeight,
    name:      document.getElementById('saveName').value,
    disks:     document.getElementById('saveDisks').checked,
    roms:      document.getElementById('saveROMs').checked,
    problem:   document.getElementById('saveProblem').textContent,
    keyboard:  document.activeElement.id
  };
})js";
const std::string SaveSnapshotChecks::WRITE_NOTES    = R"js(() => {
  document.getElementById('saveDescription').value = '<b>Three</b> Altos\nat rest ';
  document.getElementById('saveAuthor').value      = 'Ada';
})js";
const std::string SaveSnapshotChecks::OPENED_NOTES   = R"js(() => {
  const part = document.getElementById('roomSnapshot');
  return { shown: part.checkVisibility(), label: part.querySelector('h3').textContent, notes: part.querySelector('.snapshotNotes').innerText };
})js";
const std::string SaveSnapshotChecks::OFFERED_NOTES  = "() => Array.from(document.querySelectorAll('#roomChoice li')).map(start => { const notes = start.querySelector('.snapshotNotes'); return notes === null || !notes.checkVisibility() ? '' : notes.innerText; })";
const std::string SaveSnapshotChecks::CAN_DOWNLOAD   = "() => !document.getElementById('saveDownload').disabled";
const std::string SaveSnapshotChecks::OPENED         = "() => ({ status: document.getElementById('roomStatus').textContent, name: document.getElementById('roomName').textContent })";
const std::string SaveSnapshotChecks::IS_SETTLED     = "() => document.getElementById('roomStatus') !== null && /^(Running|Not started)/.test(document.getElementById('roomStatus').textContent)";

SaveSnapshotChecks::SaveSnapshotChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void SaveSnapshotChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testRoomPageDownloadsASnapshotThatOpensWithNothingOnTheServer(report); });
  checks.add([this](Report& report) { testRoomPageShowsTheNotesOfWhoeverSavedASnapshot(report); });
  checks.add([this](Report& report) { testRoomPageLeavesOutOfASnapshotTheDisksAndTheROMs(report); });
  checks.add([this](Report& report) { testSnapshotOfAltosWithROMsOfTheirOwnOpensWithThem(report); });
  checks.add([this](Report& report) { testRoomPageSaysWhyItSavesNoSnapshot(report); });
  checks.add([this](Report& report) { testRoomPageAsksWhatToSaveWholeOnAPhone(report); });
}

bool SaveSnapshotChecks::skipsWithoutXmsmall(Report& report, const std::string& what) const {
  if (_resources.bootXMSMALL() && _resources.has(Resources::GAMES)) {
    return false;
  }
  report.log("SKIP room: " + what + " (no PROMs, xmsmall.dsk or games.dsk in " + _resources.folder() + "/restricted/contralto2)");
  return true;
}

JSON SaveSnapshotChecks::question(const Room& room) {
  return room.page().evaluate(SHOWN_QUESTION);
}

bool SaveSnapshotChecks::isTaken(const Room& room) {
  return room.page().waitedForFunction(CAN_DOWNLOAD, JSON(), App::STATUS_TIMEOUT_MILLIS);
}

JSON SaveSnapshotChecks::openedFromTheLobby(const Page& page, const Page::Download& snapshot) {
  page.goTo("/app/index.html");
  page.chooseFile("#openRun", snapshot.file);
  page.waitedForFunction(IS_SETTLED, JSON(), App::EXECUTIVE_TIMEOUT_MILLIS);
  return page.evaluate(OPENED);
}

bool SaveSnapshotChecks::isRunningFrom(const Page& page, const JSON& cycles) {
  return page.waitedForFunction("saved => saved.every((cycles, machine) => Module.roomCycles(machine) > cycles)", cycles, App::CYCLES_TIMEOUT_MILLIS);
}

Room SaveSnapshotChecks::threeAltosRunning() const {
  Room room(_tests, "?room=rooms/three.json", { { "**/rooms/three.json", App::servedRun(JSON::parse(THREE_ALTOS)) } });
  room.statusOnceSettled();
  room.page().waitedForFunction("cycles => [0, 1, 2].every(machine => Module.roomCycles(machine) > cycles)", JSON(SAVED_CYCLES), App::EXECUTIVE_TIMEOUT_MILLIS);
  return room;
}

void SaveSnapshotChecks::testRoomPageDownloadsASnapshotThatOpensWithNothingOnTheServer(Report& report) const {
  if (skipsWithoutXmsmall(report, "the page downloads a snapshot of its room")) {
    return;
  }
  const Room room   = threeAltosRunning();
  const JSON cycles = room.cycles();
  room.page().click("#roomSave");
  const bool taken = isTaken(room);
  const JSON asked = question(room);
  room.saveThePage(_tests.build().output("room-save-snapshot.png"));
  report.check("room: Snapshot asks its name, the room's and the date, and what it carries, all of it unless the user says otherwise (screenshot room-save-snapshot.png)",
               taken && asked["shown"] == JSON(true) && asked["inThePage"] == JSON(true) && asked["disks"] == JSON(true) && asked["roms"] == JSON(true) && asked["problem"] == JSON("") &&
               room.page().evaluate("name => /^three-\\d{4}-\\d\\d-\\d\\d \\d\\d\\.\\d\\d$/.test(name)", asked["name"]).asBoolean(), asked.stringify());
  const Page::Download snapshot = room.page().download("#saveDownload");
  const bool           goesOn   = isRunningFrom(room.page(), room.cycles());
  report.check("room: Download gives the snapshot to the browser under the name asked, closes the question, and the Altos go on",
               snapshot.name == asked["name"].asString() + ".snapshot" && question(room)["shown"] == JSON(false) && goesOn, App::withCycles(snapshot.name, room.page()));
  room.checkNoPageErrors(report);
  const auto page = _tests.newPage();
  page->route("**/restricted/**", Route::notFound());
  page->route("**/rooms/three.json", Route::notFound());
  const JSON opened = openedFromTheLobby(*page, snapshot);
  const bool runs   = isRunningFrom(*page, cycles);
  report.check("lobby: a snapshot the web saved, of Altos on two lanes, starts every Alto where it was, with neither its room, nor its packs, nor any PROM on the server",
               opened.stringify() == R"({"status":"Running.","name":"Three"})" && runs, App::withCycles(opened.stringify(), *page));
}

void SaveSnapshotChecks::testRoomPageShowsTheNotesOfWhoeverSavedASnapshot(Report& report) const {
  if (skipsWithoutXmsmall(report, "a snapshot shows the notes of whoever saved it")) {
    return;
  }
  const std::string notes = "<b>Three</b> Altos\nat rest\nBy Ada";
  const Room        room  = threeAltosRunning();
  room.page().click("#roomSave");
  isTaken(room);
  room.page().evaluate(WRITE_NOTES);
  const Page::Download noted = room.page().download("#saveDownload");
  room.page().click("#roomSave");
  isTaken(room);
  const JSON           asked = room.page().evaluate("() => [document.getElementById('saveDescription').value, document.getElementById('saveAuthor').value]");
  const Page::Download plain = room.page().download("#saveDownload");
  report.check("room: Snapshot asks for no notes twice: a new question has them empty", asked == JSON::array({ "", "" }), asked.stringify());
  const auto page = _tests.newPage();
  openedFromTheLobby(*page, noted);
  const JSON opened = page->evaluate(OPENED_NOTES);
  report.check("lobby: a snapshot of the computer opens with its name and its notes, as they were typed, above the help",
               opened == JSON::object({ { "shown", true }, { "label", noted.name.substr(0, noted.name.rfind('.')) }, { "notes", notes } }), opened.stringify());
  const auto quiet = _tests.newPage();
  openedFromTheLobby(*quiet, plain);
  const JSON without = quiet->evaluate(OPENED_NOTES);
  report.check("lobby: a snapshot of the computer without notes shows nothing above the help", without["shown"] == JSON(false), without.stringify());
  JSON offering = JSON::parse(THREE_ALTOS);
  offering.set("snapshots", JSON::parse(R"json([{"label":"Noted","file":"snapshots/noted.snapshot","help":"Type `Ftp`"},{"label":"Plain","file":"snapshots/plain.snapshot"}])json"));
  const Room offered(_tests, "?room=rooms/three.json", { { "**/rooms/three.json", App::servedRun(offering) },
                                                         { "**/app/snapshots.json", Route::fulfill(200, "application/json", R"(["snapshots/noted.snapshot","snapshots/plain.snapshot"])") },
                                                         { "**/snapshots/noted.snapshot", Route::fulfill(200, "application/octet-stream", noted.bytes) },
                                                         { "**/snapshots/plain.snapshot", Route::fulfill(200, "application/octet-stream", plain.bytes) } });
  offered.page().waitedForFunction("() => Array.from(document.querySelectorAll('#roomChoice .startScreens canvas')).length === 6 && Array.from(document.querySelectorAll('#roomChoice .startScreens canvas')).every(canvas => canvas.getContext('2d').getImageData(0, 0, 1, 1).data[3] !== 0)", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON offers = offered.page().evaluate(OFFERED_NOTES);
  offered.saveThePage(_tests.build().output("room-snapshot-notes.png"));
  report.check("room: each snapshot offered shows its notes, and one without them nothing (screenshot room-snapshot-notes.png)", offers == JSON::array({ "", notes, "" }), offers.stringify());
  offered.page().click("#roomChoice li:nth-child(2) button");
  offered.page().waitedForFunction(IS_SETTLED, JSON(), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON chosen = offered.page().evaluate(OPENED_NOTES);
  report.check("room: the snapshot chosen shows its notes under its label and its help", chosen == JSON::object({ { "shown", true }, { "label", "Noted" }, { "notes", notes } }), chosen.stringify());
  room.checkNoPageErrors(report);
  offered.checkNoPageErrors(report);
}

void SaveSnapshotChecks::testRoomPageLeavesOutOfASnapshotTheDisksAndTheROMs(Report& report) const {
  if (skipsWithoutXmsmall(report, "a snapshot the page saves without its disks and its ROMs")) {
    return;
  }
  const Room room   = threeAltosRunning();
  const JSON cycles = room.cycles();
  room.page().click("#roomSave");
  isTaken(room);
  const Page::Download whole = room.page().download("#saveDownload");
  room.page().click("#roomSave");
  isTaken(room);
  room.page().click("#saveDisks");
  room.page().click("#saveROMs");
  const Page::Download light = room.page().download("#saveDownload");
  report.check("room: a snapshot saved without its disks and its ROMs is less than half of the whole one", light.bytes.size() * 2 < whole.bytes.size(), JSON::array({ static_cast<int>(light.bytes.size()), static_cast<int>(whole.bytes.size()) }).stringify());
  const auto page   = _tests.newPage();
  const JSON opened = openedFromTheLobby(*page, light);
  const bool runs   = isRunningFrom(*page, cycles);
  report.check("lobby: a snapshot saved without its disks and its ROMs starts where it was with those of the server",
               opened.stringify() == R"({"status":"Running.","name":"Three"})" && runs, App::withCycles(opened.stringify(), *page));
  const auto without = _tests.newPage();
  without->route("**/restricted/**", Route::notFound());
  const JSON refused = openedFromTheLobby(*without, light);
  report.check("lobby: a snapshot saved without its disks is not started where they are not, and the page says so", refused["status"].asString().rfind("Not started: cannot fetch", 0) == 0, refused.stringify());
  room.checkNoPageErrors(report);
}

void SaveSnapshotChecks::testSnapshotOfAltosWithROMsOfTheirOwnOpensWithThem(Report& report) const {
  const Room room(_tests, RoomWithOwnROMs::QUERY, RoomWithOwnROMs::served());
  room.statusOnceSettled();
  room.page().click("#roomSave");
  isTaken(room);
  const Page::Download whole = room.page().download("#saveDownload");
  room.page().click("#roomSave");
  isTaken(room);
  room.page().click("#saveROMs");
  const Page::Download light  = room.page().download("#saveDownload");
  const JSON           cycles = room.cycles();
  const auto           bare   = _tests.newPage();
  bare->route("**/roms/**", Route::notFound());
  const JSON opened = openedFromTheLobby(*bare, whole);
  const bool runs   = isRunningFrom(*bare, cycles);
  report.check("lobby: a snapshot of Altos with ROMs of their own carries them, and opens where the server has none of them",
               opened.stringify() == R"({"status":"Running.","name":"Own ROMs"})" && RoomWithOwnROMs::romsFetchedBy(*bare).empty() && runs, App::withCycles(opened.stringify(), *bare));
  const auto served = _tests.newPage();
  for (const auto& [glob, route] : RoomWithOwnROMs::servedROMs()) {
    served->route(glob, route);
  }
  const JSON                     filled  = openedFromTheLobby(*served, light);
  const std::vector<std::string> fetched = RoomWithOwnROMs::romsFetchedBy(*served);
  report.check("lobby: a snapshot of Altos with ROMs of their own saved without them takes those of the server, and none of Xerox",
               filled.stringify() == R"({"status":"Running.","name":"Own ROMs"})" && fetched == RoomWithOwnROMs::files(), BrowserTests::json(fetched));
  room.checkNoPageErrors(report);
}

void SaveSnapshotChecks::testRoomPageSaysWhyItSavesNoSnapshot(Report& report) const {
  if (skipsWithoutXmsmall(report, "the page says why it saves no snapshot")) {
    return;
  }
  const Room room(_tests, Room::XMSMALL_RUN);
  room.statusOnceSettled();
  room.page().click("#altoTitle0 .name");
  room.page().chooseFile("#altoCard0 .drive:nth-of-type(2) .choosePack", _resources.file(Resources::GAMES));
  room.page().waitedForFunction("() => !document.getElementById('roomSave').disabled && document.querySelectorAll('#altoCard0 .downloadPack')[1].disabled === false", JSON(), App::STATUS_TIMEOUT_MILLIS);
  room.page().click("#roomSave");
  isTaken(room);
  room.page().click("#saveDownload");
  room.page().waitedForFunction("() => document.getElementById('saveProblem').textContent.startsWith('Not saved')", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON asked = question(room);
  report.check("room: a snapshot its own room could not open, as a drive that is empty in it has a pack of the computer, is not saved, and the question says why",
               asked["shown"] == JSON(true) && asked["problem"].asString().find("has a Diablo 31 pack in drive 1, and the room's has no pack in drive 1") != std::string::npos, asked.stringify());
  room.page().click("#saveCancel");
  const bool toTheAlto = room.page().waitedForFunction("() => document.activeElement.id === 'roomScreens'", JSON(), App::STATUS_TIMEOUT_MILLIS);
  report.check("room: Cancel closes the question and gives the keyboard back to the focused Alto", toTheAlto && question(room)["shown"] == JSON(false), question(room).stringify());
  room.checkNoPageErrors(report);
}

void SaveSnapshotChecks::testRoomPageAsksWhatToSaveWholeOnAPhone(Report& report) const {
  if (skipsWithoutXmsmall(report, "the question of what to save on a phone")) {
    return;
  }
  for (const Device& device : Device::PHONES) {
    const Room phone(_tests, Room::XMSMALL_RUN, {}, {}, device);
    phone.statusOnceSettled();
    phone.page().click("#roomPanelToggle");
    phone.page().click("#roomSave");
    isTaken(phone);
    const JSON asked = question(phone);
    phone.page().evaluate("() => document.getElementById('saveDownload').scrollIntoView()");
    const JSON reached = phone.page().evaluate("() => { const box = document.getElementById('saveDownload').getBoundingClientRect(); return document.getElementById('saveDownload').contains(document.elementFromPoint(box.x + box.width / 2, box.y + box.height / 2)) && box.height >= 44; }");
    report.check("room: on a phone the question of what to save is whole in the page, and its Download can be reached with a finger", asked["shown"] == JSON(true) && asked["inThePage"] == JSON(true) && reached == JSON(true), asked.stringify());
    phone.checkNoPageErrors(report);
  }
}
