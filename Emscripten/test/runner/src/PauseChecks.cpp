#include "PauseChecks.hpp"

#include "App.hpp"
#include "Route.hpp"

#include <cmath>


const std::string PauseChecks::TWO_ALTOS = R"json({"name":"Two Altos","entry":"smalltalk","machines":[
  {"label":"Alan","drive0":"contralto2/Disks/xmsmall.dsk"},{"label":"Adele","drive0":"contralto2/Disks/xmsmall.dsk"}]})json";
const std::string PauseChecks::NO_PACKS  = R"json({"name":"No packs","entry":"smalltalk","machines":[{"label":"Alan","drive0":null},{"label":"Adele","drive0":null}]})json";
const std::string PauseChecks::SHOWN     = R"js(() => {
  const sign    = document.getElementById('roomPaused');
  const isShown = sign.checkVisibility();
  const box     = sign.getBoundingClientRect();
  const tiles   = Array.from(document.querySelectorAll('.tiles .tile')).filter(tile => tile.checkVisibility());
  return {
    tile:     document.getElementById('roomPause').textContent,
    disabled: document.getElementById('roomPause').disabled,
    sign:     isShown ? sign.innerText.replace(/\s+/g, ' ').trim() : null,
    inPage:   isShown && box.left >= 0 && box.top >= 0 && box.right <= innerWidth && box.bottom <= innerHeight,
    resume:   document.getElementById('roomResume').getBoundingClientRect().height,
    tiles:    tiles.length,
    tooWide:  tiles.filter(tile => tile.scrollWidth > tile.clientWidth || tile.querySelector('span').getBoundingClientRect().width > tile.clientWidth).map(tile => tile.textContent),
    keyboard: document.activeElement.id,
    lock:     document.pointerLockElement !== null
  };
})js";
const std::string PauseChecks::INK       = R"js(machine => {
  const canvas = document.getElementById('altoScreen' + machine);
  return Array.from(canvas.getContext('2d').getImageData(0, 0, canvas.width, canvas.height).data).filter((level, index) => index % 4 === 0 && level === 0).length;
})js";

const std::string PauseChecks::PLACE     = R"js(() => {
  const sign  = document.getElementById('roomPaused');
  const panel = document.getElementById('roomPanel');
  const box   = sign.getBoundingClientRect();
  const free  = panel.checkVisibility() ? panel.getBoundingClientRect().left : innerWidth;
  return { shown: sign.checkVisibility(), centered: Math.abs(box.left + box.width / 2 - free / 2) < 1, whole: box.left >= 0 && box.right <= free, free: free };
})js";

PauseChecks::PauseChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void PauseChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testPauseStopsEveryAltoAndResumeGoesOn(report); });
  checks.add([this](Report& report) { testPausedRoomTakesNoInput(report); });
  checks.add([this](Report& report) { testPackChangedKeepsThePause(report); });
  checks.add([this](Report& report) { testSnapshotOfAPausedRoom(report); });
  checks.add([this](Report& report) { testPauseFitsThePhones(report); });
  checks.add([this](Report& report) { testPanelNeverCoversTheSign(report); });
}

std::unique_ptr<Room> PauseChecks::twoAltos() const {
  auto room = std::make_unique<Room>(_tests, "?room=rooms/pause.json", App::Routes{ { "**/rooms/pause.json", Route::fulfill(200, "application/json", TWO_ALTOS) } });
  room->statusOnceSettled();
  return room;
}

bool PauseChecks::skipsWithoutItsPacks(Report& report, const std::string& what) const {
  return App::skipsWithoutXMSMALL(report, _resources, what);
}

void PauseChecks::waitUntilBothRunPast(const Room& room, double cycles) {
  room.page().waitForFunction("cycles => [0, 1].every(machine => Module.roomCycles(machine) > cycles)", cycles, App::EXECUTIVE_TIMEOUT_MILLIS);
}

JSON PauseChecks::cyclesOnceStill(const Room& room) {
  room.page().waitForTimeout(500);
  return room.cycles();
}

bool PauseChecks::runsOnFrom(const Room& room, const JSON& before) {
  return room.page().waitedForFunction("before => before.every((cycles, machine) => Module.roomCycles(machine) > cycles)", before, App::STATUS_TIMEOUT_MILLIS);
}

void PauseChecks::testPauseStopsEveryAltoAndResumeGoesOn(Report& report) const {
  if (skipsWithoutItsPacks(report, "Pause stops every Alto of a room")) {
    return;
  }
  const auto room    = twoAltos();
  waitUntilBothRunPast(*room, 0);
  const JSON running = room->page().evaluate(SHOWN);
  room->page().click("#roomPause");
  const JSON before  = cyclesOnceStill(*room);
  const JSON paused  = room->page().evaluate(SHOWN);
  room->page().waitForTimeout(PAUSED_MILLIS);
  const JSON after   = room->cycles();
  room->saveThePage(_tests.build().output("room-paused.png"));
  report.check("room: Pause stops every Alto of the room: not one cycle runs until Resume", before.stringify() == after.stringify() && before[0].asNumber() > 0, JSON::array({ before, after }).stringify());
  report.check("room: a paused room says Paused over its Altos, with Resume, which has the keyboard, and its tile says Resume too",
               running["tile"] == JSON("Pause") && running["sign"].isNull() && paused["tile"] == JSON("Resume") && paused["sign"] == JSON("Paused Resume") && paused["keyboard"] == JSON("roomResume"), JSON::array({ running, paused }).stringify());
  room->page().click("#roomResume");
  const bool goesOn  = runsOnFrom(*room, before);
  const JSON resumed = room->page().evaluate(SHOWN);
  report.check("room: Resume over the Altos goes on, takes the sign away and gives the keyboard back to them", goesOn && resumed["tile"] == JSON("Pause") && resumed["sign"].isNull() && resumed["keyboard"] == JSON("roomScreens"), resumed.stringify());
  room->page().click("#roomPause");
  const JSON again   = cyclesOnceStill(*room);
  room->page().click("#roomPause");
  report.check("room: the tile of the panel resumes a paused room too", runsOnFrom(*room, again) && room->page().evaluate(SHOWN)["sign"].isNull(), again.stringify());
  room->checkNoPageErrors(report);
}

void PauseChecks::testPausedRoomTakesNoInput(Report& report) const {
  if (skipsWithoutItsPacks(report, "a paused room takes no input")) {
    return;
  }
  const auto room = twoAltos();
  room->page().evaluate("() => { focusTheAlto(0); giveTheAltoTheKeyboard(); }");
  waitUntilBothRunPast(*room, RUNNING_CYCLES);
  const JSON ink  = room->page().evaluate(INK, 0);
  room->page().evaluate("() => sendToTheFocusedAlto({ kind: 'keyDown', code: 'ShiftLeft', modifiers: { shiftKey: true, ctrlKey: false } })");
  room->page().click("#roomPause");
  room->page().evaluate(R"js(() => {
    const shift = { shiftKey: true, ctrlKey: false };
    sendToTheFocusedAlto({ kind: 'keyDown', code: 'Slash', modifiers: shift });
    sendToTheFocusedAlto({ kind: 'keyUp', code: 'Slash', modifiers: shift });
    document.getElementById('altoScreen0').click();
  })js");
  const JSON locked = room->page().evaluate(SHOWN);
  const JSON before = cyclesOnceStill(*room);
  room->page().click("#roomResume");
  waitUntilBothRunPast(*room, before[0].asNumber() + RUNNING_CYCLES / 2);
  const JSON after  = room->page().evaluate(INK, 0);
  report.check("room: a key typed while the room is paused never reaches its Alto, whose screen changes in its cursor at most", std::abs(after.asNumber() - ink.asNumber()) < CURSOR_INK, JSON::array({ ink, after }).stringify());
  report.check("room: a click on the screen of a paused Alto does not take the mouse, which has to reach Resume", locked["lock"] == JSON(false), locked.stringify());
  room->page().click("#roomPause");
  room->page().evaluate("() => typeOnTheFocusedAlto('?')");
  room->page().click("#roomResume");
  waitUntilBothRunPast(*room, before[0].asNumber() + 2 * RUNNING_CYCLES);
  const JSON typed  = room->page().evaluate(INK, 0);
  report.check("room: a command typed by a button while the room is paused is typed once it resumes", typed.asNumber() > after.asNumber() + CURSOR_INK, JSON::array({ after, typed }).stringify());
  room->checkNoPageErrors(report);
}

void PauseChecks::testPackChangedKeepsThePause(Report& report) const {
  if (skipsWithoutItsPacks(report, "a pack from the computer keeps the room paused")) {
    return;
  }
  const auto room = twoAltos();
  waitUntilBothRunPast(*room, 0);
  room->page().click("#roomPause");
  room->page().evaluate("() => { window.interimWorkers = workers.slice(); }");
  room->page().click("#altoTitle0 .name");
  room->page().chooseFile("#altoCard0 .drive .choosePack", _resources.file(Resources::GAMES));
  room->page().waitForFunction("() => window.interimWorkers.some((worker, lane) => worker !== workers[lane]) && !document.querySelector('#altoCard0 .choosePack').disabled", JSON(), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON before = cyclesOnceStill(*room);
  room->page().waitForTimeout(PAUSED_MILLIS);
  const JSON after  = room->cycles();
  report.check("room: an Alto that starts again with a pack from the computer waits, as the room is paused", before.stringify() == after.stringify(), JSON::array({ before, after }).stringify());
  room->page().click("#roomResume");
  report.check("room: Resume starts it with its new pack", runsOnFrom(*room, before), room->cycles().stringify());
  room->checkNoPageErrors(report);
}

void PauseChecks::testSnapshotOfAPausedRoom(Report& report) const {
  if (skipsWithoutItsPacks(report, "a snapshot of a paused room")) {
    return;
  }
  const auto room  = twoAltos();
  waitUntilBothRunPast(*room, 0);
  room->page().click("#roomPause");
  const JSON before = cyclesOnceStill(*room);
  const JSON lanes  = room->page().evaluate("() => takeTheSnapshot().then(taken => taken.map(bytes => bytes.length))");
  const JSON after  = cyclesOnceStill(*room);
  report.check("room: Snapshot saves a paused room, which stays paused where it was", lanes.size() == 2 && lanes[0].asNumber() > 0 && before.stringify() == after.stringify(), JSON::array({ lanes, before, after }).stringify());
  room->checkNoPageErrors(report);
}

void PauseChecks::testPauseFitsThePhones(Report& report) const {
  for (const Device& phone : Device::PHONES) {
    Room room(_tests, "?room=rooms/pause.json", App::withoutPROMs({ { "**/rooms/pause.json", Route::fulfill(200, "application/json", NO_PACKS) } }), App::InitScripts{}, phone);
    room.statusOnceSettled();
    room.page().evaluate("() => { openThePanel(); pausing.enable(true); }");
    room.page().click("#roomPause");
    const JSON tiles = room.page().evaluate(SHOWN);
    room.saveThePage(_tests.build().output("room-paused-panel-" + phone.name() + ".png"));
    room.page().evaluate("() => closeThePanel()");
    const JSON shown = room.page().evaluate(SHOWN);
    room.saveThePage(_tests.build().output("room-paused-" + phone.name() + ".png"));
    report.check("room: on an " + phone.name() + " the five tiles of the panel show their whole names, Resume in the place of Pause", tiles["tiles"] == JSON(5) && tiles["tooWide"].size() == 0, tiles.stringify());
    report.check("room: on an " + phone.name() + " Paused and its Resume, at least 44 px high, are whole over the Altos", shown["inPage"] == JSON(true) && shown["resume"].asNumber() >= Device::TAP_TARGET_PIXELS, shown.stringify());
  }
}

void PauseChecks::testPanelNeverCoversTheSign(Report& report) const {
  for (const Device& device : { Device::window(1024, 1366), Device::window(834, 1194), Device::window(1280, 800), Device::PHONES[0], Device::PHONES[1] }) {
    Room room(_tests, "?room=rooms/pause.json", App::withoutPROMs({ { "**/rooms/pause.json", Route::fulfill(200, "application/json", NO_PACKS) } }), App::InitScripts{}, device);
    room.statusOnceSettled();
    room.page().evaluate("() => { openThePanel(); pausing.enable(true); }");
    room.page().click("#roomPause");
    const JSON open    = room.page().evaluate(PLACE);
    room.saveThePage(_tests.build().output("room-paused-beside-panel-" + device.name() + ".png"));
    room.page().evaluate("() => closeThePanel()");
    const JSON closed  = room.page().evaluate(PLACE);
    const bool hasRoom = open["free"].asNumber() >= SIGN_PIXELS;
    report.check("room: on an " + device.name() + " Paused is in the middle of what the open panel leaves, or waits for the panel to close where it does not fit",
                 open["shown"] == JSON(hasRoom) && (!hasRoom || (open["centered"] == JSON(true) && open["whole"] == JSON(true))), open.stringify());
    report.check("room: on an " + device.name() + " Paused is in the middle once the panel closes", closed["shown"] == JSON(true) && closed["centered"] == JSON(true), closed.stringify());
  }
}
