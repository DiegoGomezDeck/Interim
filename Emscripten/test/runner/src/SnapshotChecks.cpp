#include "SnapshotChecks.hpp"

#include "AltoKeyboard.hpp"
#include "CommittedFiles.hpp"
#include "Device.hpp"
#include "TemporaryFolder.hpp"

#include <fstream>
#include <iterator>


const std::string SnapshotChecks::TIME_SERVER_ROOM       = "?room=rooms/time-server.json";
const std::string SnapshotChecks::TIME_SERVER_FILE       = "snapshots/time-server.snapshot";
const std::string SnapshotChecks::GATEWAY_PACK           = "disks/diablo/good/gateway.dsk44";
const std::string SnapshotChecks::PYGMALION_ROOM         = "?room=runs/pygmalion.json";
const std::string SnapshotChecks::PYGMALION_FACTORIAL    = "snapshots/pygmalion-factorial-of-3.snapshot";
const std::string SnapshotChecks::PREPARED_ROOM          = "?room=rooms/prepared.json";
const std::string SnapshotChecks::PREPARED               = R"json({"name":"Prepared","help":"Type `Ftp` here.","machines":[{"label":"Here","drive0":null},{"label":"There","drive0":null}],
  "snapshots":[{"label":"Both ready","file":"snapshots/ready.snapshot","help":"Type `102#` <b>here</b>"},{"label":"Not saved","file":"snapshots/missing.snapshot"},{"label":"Half ready","file":"snapshots/half.snapshot"}]})json";
const std::string SnapshotChecks::SHOWN_CHOICE           = R"js(() => {
  const choice = document.getElementById('roomChoice');
  const desk   = document.getElementById('roomScreens').getBoundingClientRect();
  const box    = choice === null ? desk : choice.getBoundingClientRect();
  return {
    shown:   choice !== null && choice.checkVisibility(),
    inPlace: box.left >= desk.left && box.right <= desk.right && box.top >= desk.top && box.bottom <= desk.bottom,
    status:  document.getElementById('roomStatus').textContent,
    name:    document.getElementById('roomName').textContent,
    help:    document.getElementById('roomGuide').textContent,
    starts:  choice === null ? [] : Array.from(choice.querySelectorAll('li button')).map(button => ({
      label:   button.querySelector('.startLabel').textContent,
      help:    button.querySelector('.startHelp').textContent,
      codes:   Array.from(button.querySelectorAll('code')).map(code => code.textContent),
      enabled: !button.disabled,
      refusal: button.nextElementSibling !== null && button.nextElementSibling.matches('.startRefusal') ? button.nextElementSibling.textContent : ''
    }))
  };
})js";
const std::string SnapshotChecks::SHOWN_SCRATCH          = R"js(() => {
  const [scratch, first, second] = document.querySelectorAll('#roomChoice li');
  const icon                     = scratch.querySelector('svg');
  const title                    = first.querySelector('.startOr');
  const box                      = shown => shown.getBoundingClientRect();
  return {
    icon:   icon !== null && icon.checkVisibility() && box(icon).right <= box(scratch.querySelector('.startLabel')).left,
    accent: getComputedStyle(scratch.querySelector('.startLabel')).color !== getComputedStyle(first.querySelector('.startLabel')).color,
    title:  title === null ? '' : title.textContent,
    backed: title !== null && !/^(transparent|rgba\(.*, 0\))$/.test(getComputedStyle(title).backgroundColor),
    apart:  title !== null && box(title).top >= box(scratch).bottom && box(title).bottom <= box(first.querySelector('button')).top,
    once:   second.querySelector('.startOr') === null
  };
})js";
const std::string SnapshotChecks::IS_CHOOSING            = "() => document.getElementById('roomStatus').textContent.startsWith('Choose')";
const std::string SnapshotChecks::SECOND_START           = "#roomChoice li:nth-child(2) button";
const std::string SnapshotChecks::HAS_TWO_SCREENS        = "() => document.querySelectorAll('#roomChoice li:nth-child(2) canvas').length === 2";
const std::string SnapshotChecks::THIRD_START            = "#roomChoice li:nth-child(3) button";
const std::string SnapshotChecks::IS_REFUSED             = "start => document.querySelectorAll('#roomChoice li')[start].querySelector('.startRefusal') !== null";
const std::string SnapshotChecks::SHOWN_SNAPSHOT_HELP    = R"js(() => {
  const part = document.getElementById('roomSnapshot');
  if (part === null || !part.checkVisibility()) {
    return { shown: false };
  }
  return {
    shown:  true,
    label:  part.querySelector('h3').textContent,
    codes:  Array.from(part.querySelectorAll('code')).map(code => code.textContent),
    starts: part.querySelector('p').textContent.startsWith('The Gateway is in operation'),
    above:  part.getBoundingClientRect().bottom <= document.getElementById('roomGuide').getBoundingClientRect().top
  };
})js";
const std::string SnapshotChecks::STEPS_LEFT             = R"js(() => {
  const guide  = document.getElementById('roomGuide');
  const folded = guide.querySelector('details.skipped');
  return {
    first:   guide.querySelector('button.type').textContent,
    typed:   Array.from(guide.querySelectorAll('button.type')).filter(button => folded === null || !folded.contains(button)).map(button => button.textContent),
    folded:  folded === null ? '' : folded.querySelector('summary').textContent,
    open:    folded !== null && folded.open,
    buttons: folded === null ? 0 : folded.querySelectorAll('button.type').length
  };
})js";
const std::string SnapshotChecks::LAST_START_SCROLLED_TO = R"js(() => {
  const choice  = document.getElementById('roomChoice');
  const buttons = Array.from(choice.querySelectorAll('li button'));
  const last    = buttons[buttons.length - 1];
  last.scrollIntoView({ block: 'end' });
  const box  = last.getBoundingClientRect();
  const desk = document.getElementById('roomScreens').getBoundingClientRect();
  return {
    tall:        buttons.every(button => button.offsetHeight >= 44),
    overflows:   document.documentElement.scrollWidth > window.innerWidth || choice.scrollWidth > choice.clientWidth,
    lastReached: box.bottom <= desk.bottom + 1 && last.contains(document.elementFromPoint(box.left + box.width / 2, box.bottom - 8))
  };
})js";
const std::string SnapshotChecks::INK                    = R"js(([left, top, width, height]) =>
  Array.from(document.getElementById('altoScreen1').getContext('2d').getImageData(left, top, width, height).data).filter((value, index) => index % 4 === 0).map(value => value === 0 ? 1 : 0).join(''))js";
const std::string SnapshotChecks::SHOWN_SCREENS          = R"js(([net, digit]) => {
  const screens = Array.from(document.querySelectorAll('#roomChoice li:nth-child(2) canvas'));
  const ink     = (canvas, area) => Array.from(canvas.getContext('2d').getImageData(area[0], area[1], area[2], area[3]).data).filter((value, index) => index % 4 === 0).map(value => value === 0 ? 1 : 0).join('');
  return {
    names:   screens.map(canvas => canvas.title),
    shown:   screens.every(canvas => canvas.checkVisibility() && canvas.offsetWidth * 808 <= canvas.offsetHeight * 606 * 1.02),
    onNoNet: screens.length === 2 && ink(screens[1], net).includes('1') && ink(screens[1], digit).includes('1') && ink(screens[1], net) !== ink(screens[1], digit),
    differ:  screens.length === 2 && ink(screens[0], [0, 0, 606, 808]) !== ink(screens[1], [0, 0, 606, 808])
  };
})js";
const std::string SnapshotChecks::ARE_SCREENS_DRAWN      = R"js(() => Array.from(document.querySelectorAll('#roomChoice li:nth-child(2) canvas')).every(canvas => canvas.getContext('2d').getImageData(0, 0, 1, 1).data[3] !== 0))js";

const SnapshotChecks::Rectangle SnapshotChecks::NET                     = { 218, 92, 7, 14 };
const SnapshotChecks::Rectangle SnapshotChecks::FIRST_DIGIT_OF_THE_HOST = { 232, 92, 7, 14 };
const SnapshotChecks::Rectangle SnapshotChecks::DATE_LINE               = { 8, 271, 224, 12 };

SnapshotChecks::SnapshotChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void SnapshotChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testRoomPageOffersToStartFromScratchOrFromASnapshotOnTheServer(report); });
  checks.add([this](Report& report) { testRoomPageAsksNothingWithoutASnapshotOnTheServer(report); });
  checks.add([this](Report& report) { testRoomPageShowsTheScreenOfEveryAltoOfASnapshot(report); });
  checks.add([this](Report& report) { testRoomPageStartsFromScratchWhenTheUserChoosesIt(report); });
  checks.add([this](Report& report) { testRoomPageOpensTheSnapshotTheUserChooses(report); });
  checks.add([this](Report& report) { testRoomPageKeepsTheChoiceWhenASnapshotDoesNotOpen(report); });
  checks.add([this](Report& report) { testRoomPageRefusesTheSnapshotOfAnotherHardware(report); });
  checks.add([this](Report& report) { testRoomPageOpensASnapshotInTheRoomItCarries(report); });
  checks.add([this](Report& report) { testLobbyOpensASnapshotFromTheComputerWithNothingOfItsOnTheServer(report); });
  checks.add([this](Report& report) { testRoomPageTakesFromTheServerTheDisksASnapshotDoesNotCarry(report); });
  checks.add([this](Report& report) { testLobbySaysWhyASnapshotFromTheComputerDoesNotOpen(report); });
  checks.add([this](Report& report) { testRoomPageTakesOneChoiceAtATime(report); });
  checks.add([this](Report& report) { testRoomPanelShowsTheHelpOfTheSnapshotAboveTheRooms(report); });
  checks.add([this](Report& report) { testRoomPanelLeavesTheStepsASnapshotHasDone(report); });
  checks.add([this](Report& report) { testRoomPanelFoldsTheWholeHelpFromASnapshotOfTheUser(report); });
  checks.add([this](Report& report) { testRoomPageOffersTheStartsWholeOnAPhone(report); });
}

App::Routes SnapshotChecks::preparedRoom(const App::Routes& routes) {
  App::Routes all = App::withoutPROMs({ { "**/rooms/prepared.json", Route::fulfill(200, "application/json", PREPARED) } });
  all.insert(all.end(), routes.begin(), routes.end());
  return all;
}

std::shared_ptr<Route> SnapshotChecks::timeServerSaved() {
  return Route::fulfill(200, "application/json", "[\"" + TIME_SERVER_FILE + "\"]");
}

JSON SnapshotChecks::choiceOf(const Room& room) {
  room.page().waitedForFunction(IS_CHOOSING, JSON(), App::STATUS_TIMEOUT_MILLIS);
  return room.page().evaluate(SHOWN_CHOICE);
}

std::string SnapshotChecks::statusOnceNotFetching(const Room& room) {
  room.page().waitedForFunction("() => /^(Not started|Running)/.test(document.getElementById('roomStatus').textContent)", JSON(), App::STATUS_TIMEOUT_MILLIS);
  return room.page().textContent("#roomStatus");
}

bool SnapshotChecks::skipsWithoutTheTimeServerSnapshot(Report& report, const std::string& what) const {
  if (_resources.bootXMSMALL() && _resources.has("restricted/" + TIME_SERVER_FILE)) {
    return false;
  }
  report.log("SKIP room: " + what + " (no PROMs or " + TIME_SERVER_FILE + " in " + _resources.folder() + "/restricted)");
  return true;
}

std::string SnapshotChecks::bytesIn(const std::string& resource) const {
  std::ifstream file(_resources.file(resource), std::ios::binary);
  return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

SnapshotFile SnapshotChecks::timeServerCarrying(const JSON& room) const {
  SnapshotFile snapshot(bytesIn("restricted/" + TIME_SERVER_FILE));
  snapshot.carryRoom("rooms/time-server.json", room.stringify());
  return snapshot;
}

std::map<std::string, std::string> SnapshotChecks::proms() const {
  std::map<std::string, std::string> proms;
  for (const std::string& file : _resources.unitTestFiles()) {
    if (file.find("/ROM/") != std::string::npos) {
      proms[file.substr(file.rfind('/') + 1)] = bytesIn(file);
    }
  }
  return proms;
}

std::string SnapshotChecks::inkOf(const Room& room, const Rectangle& rectangle) {
  return room.page().evaluate(INK, JSON::array({ rectangle.left, rectangle.top, rectangle.width, rectangle.height })).asString();
}

JSON SnapshotChecks::fetchedOf(const Room& room) {
  JSON fetched = JSON::array({});
  for (const std::string& request : room.page().requests()) {
    if (request.find("/restricted/") != std::string::npos) {
      fetched.add(request);
    }
  }
  return fetched;
}

void SnapshotChecks::testRoomPageOffersToStartFromScratchOrFromASnapshotOnTheServer(Report& report) const {
  const Room room(_tests, PREPARED_ROOM, preparedRoom({ { "**/app/snapshots.json", Route::fulfill(200, "application/json", R"(["snapshots/half.snapshot","snapshots/ready.snapshot"])") } }));
  const JSON shown  = choiceOf(room);
  const JSON start  = JSON::object({ { "label", "Start from scratch" }, { "help", "Every Alto starts from its disks, and you type the commands of the help." }, { "codes", JSON::array({}) }, { "enabled", true }, { "refusal", "" } });
  const JSON ready  = JSON::object({ { "label", "Both ready" }, { "help", "Type 102# <b>here</b>" }, { "codes", JSON::array({ "102#" }) }, { "enabled", true }, { "refusal", "" } });
  const JSON half   = JSON::object({ { "label", "Half ready" }, { "help", "" }, { "codes", JSON::array({}) }, { "enabled", true }, { "refusal", "" } });
  report.check("room: a room with snapshots offers, where its Altos will be, to start from scratch or from each snapshot that snapshots.json lists as saved, in the room's order, with its label and its help",
               shown["shown"] == JSON(true) && shown["inPlace"] == JSON(true) && shown["starts"] == JSON::array({ start, ready, half }), shown.stringify());
  const JSON scratch = room.page().evaluate(SHOWN_SCRATCH);
  room.saveThePage(_tests.build().output("room-start-choice.png"));
  report.check("room: Start from scratch stands apart above the snapshots, with an icon and a color of its own, and they are under a title of theirs (screenshot room-start-choice.png)",
               scratch == JSON::object({ { "icon", true }, { "accent", true }, { "title", "Or start from a snapshot" }, { "backed", true }, { "apart", true }, { "once", true } }), scratch.stringify());
  report.check("room: the status says what is expected of the user, with the room's name and help already shown",
               shown["status"] == JSON("Choose where to start.") && shown["name"] == JSON("Prepared") && shown["help"] == JSON("Type Ftp here."), shown.stringify());
  const JSON fetched = fetchedOf(room);
  report.check("room: until the user chooses the page fetches the snapshots, for their screens, but no PROM and no pack",
               fetched.size() == 2 && fetched.stringify().find("snapshots/ready.snapshot") != std::string::npos && fetched.stringify().find("snapshots/half.snapshot") != std::string::npos, fetched.stringify());
  room.checkNoPageErrors(report);
}

void SnapshotChecks::testRoomPageAsksNothingWithoutASnapshotOnTheServer(Report& report) const {
  const Room unlisted(_tests, PREPARED_ROOM, preparedRoom({ { "**/app/snapshots.json", Route::notFound() } }));
  const Room none(_tests, PREPARED_ROOM, preparedRoom({ { "**/app/snapshots.json", Route::fulfill(200, "application/json", "[]") } }));
  for (const Room* room : { &unlisted, &none }) {
    const std::string status  = statusOnceNotFetching(*room);
    const JSON        shown   = room->page().evaluate(SHOWN_CHOICE);
    const std::string fetched = fetchedOf(*room).stringify();
    report.check("room: with no snapshot of the room on the server the page asks nothing and starts from scratch, and asks the server for no snapshot",
                 shown["shown"] == JSON(false) && status.rfind("Not started: cannot fetch the Alto II XM PROMs", 0) == 0 && fetched.find(".snapshot") == std::string::npos, shown.stringify() + fetched);
    room->checkNoPageErrors(report);
  }
  const Room        plain(_tests, "?room=rooms/plain.json", App::withoutPROMs({ { "**/rooms/plain.json", Route::fulfill(200, "application/json", R"json({"name":"Plain","machines":[{"label":"Here","drive0":null}]})json") } }));
  const std::string status   = statusOnceNotFetching(plain);
  const std::string requests = BrowserTests::json(plain.page().requests());
  report.check("room: a room that names no snapshots does not ask the server which it has", status.rfind("Not started: cannot fetch", 0) == 0 && requests.find("snapshots.json") == std::string::npos, requests);
}

void SnapshotChecks::testRoomPageShowsTheScreenOfEveryAltoOfASnapshot(Report& report) const {
  if (skipsWithoutTheTimeServerSnapshot(report, "the choice shows the screens of a snapshot")) {
    return;
  }
  const JSON machines = CommittedFiles(_tests.build().app("rooms")).named("time-server.json")["machines"];
  const JSON labels   = JSON::array({ machines[0]["label"], machines[1]["label"] });
  const Room room(_tests, TIME_SERVER_ROOM, { { "**/app/snapshots.json", timeServerSaved() } });
  choiceOf(room);
  room.page().waitedForFunction(ARE_SCREENS_DRAWN, JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON areas = JSON::array({ JSON::array({ NET.left, NET.top, NET.width, NET.height }), JSON::array({ FIRST_DIGIT_OF_THE_HOST.left, FIRST_DIGIT_OF_THE_HOST.top, FIRST_DIGIT_OF_THE_HOST.width, FIRST_DIGIT_OF_THE_HOST.height }) });
  const JSON shown = room.page().evaluate(SHOWN_SCREENS, areas);
  room.saveThePage(_tests.build().output("room-snapshot-screens.png"));
  report.check("room: each snapshot offered shows the screen every Alto had as it was saved, in the room's order and named by its label: station 101 still reads Alto 0#101# (screenshot room-snapshot-screens.png)",
               shown == JSON::object({ { "names", labels }, { "shown", true }, { "onNoNet", true }, { "differ", true } }), shown.stringify());
  room.checkNoPageErrors(report);
}

void SnapshotChecks::testRoomPageStartsFromScratchWhenTheUserChoosesIt(Report& report) const {
  if (!_resources.bootXMSMALL()) {
    report.log("SKIP room: a room with snapshots starts from scratch (no PROMs or xmsmall.dsk in " + _resources.folder() + "/restricted)");
    return;
  }
  const Room room(_tests, PREPARED_ROOM, { { "**/rooms/prepared.json", Route::fulfill(200, "application/json", PREPARED) }, { "**/app/snapshots.json", Route::fulfill(200, "application/json", R"(["snapshots/ready.snapshot"])") }, { "**/snapshots/ready.snapshot", Route::held() } });
  choiceOf(room);
  room.page().focus("#roomChoice li button");
  room.page().keyDown("Enter");
  room.page().keyUp("Enter");
  const std::string status  = statusOnceNotFetching(room);
  const bool        running = room.page().waitedForFunction("() => Module.roomCycles(0) > 0 && Module.roomCycles(1) > 0", JSON(), App::CYCLES_TIMEOUT_MILLIS);
  const JSON        shown   = room.page().evaluate(SHOWN_CHOICE);
  report.check("room: Start from scratch, chosen with the keyboard while a snapshot is still being fetched, starts every Alto of the room in the place of the choice",
               status == "Running. No pack in drive 0 of Here, There: nothing boots, so the screen stays blank." && running && shown["shown"] == JSON(false) && room.screenBoxes().size() == 2, App::withCycles(shown.stringify(), room.page()));
  room.page().site().release();
  room.checkNoPageErrors(report);
}

void SnapshotChecks::testRoomPageOpensTheSnapshotTheUserChooses(Report& report) const {
  if (skipsWithoutTheTimeServerSnapshot(report, "the time-server room starts from its snapshot")) {
    return;
  }
  const Room room(_tests, TIME_SERVER_ROOM, { { "**/app/snapshots.json", timeServerSaved() } });
  choiceOf(room);
  room.page().click(SECOND_START);
  const std::string status = statusOnceNotFetching(room);
  room.page().waitedForFunction("() => Module.roomCycles(0) > 0 && Module.roomCycles(1) > 0", JSON(), App::CYCLES_TIMEOUT_MILLIS);
  const JSON cycles = room.cycles();
  const JSON drawn  = room.page().evaluate("() => document.querySelectorAll('#roomScreens canvas:not(.splash)').length");
  report.check("room: the snapshot chosen starts every Alto of the room where it was saved, not at cycle 0, on the lane it runs in from scratch",
               status == "Running." && cycles[0].asNumber() > App::EXECUTIVE_CYCLE && cycles[1].asNumber() > App::EXECUTIVE_CYCLE && drawn == JSON(2) && room.page().workers().size() == 1,
               JSON::object({ { "status", status }, { "cycles", cycles }, { "drawn", drawn } }).stringify());
  const std::string fetched = fetchedOf(room).stringify();
  report.check("room: from a snapshot the page fetches the snapshot, once, and the PROMs, and no pack", fetched.find(TIME_SERVER_FILE) != std::string::npos && fetched.find(TIME_SERVER_FILE) == fetched.rfind(TIME_SERVER_FILE) && fetched.find("/ROM/AltoII/U55") != std::string::npos && fetched.find(".dsk") == std::string::npos, fetched);
  room.clickTheMiddleOf(room.screenBoxes()[1]);
  const bool onNoNet = inkOf(room, NET) != inkOf(room, FIRST_DIGIT_OF_THE_HOST);
  AltoKeyboard(room.page()).type({ "KeyS", "KeyE", "KeyT", "KeyT", "KeyI", "KeyM", "KeyE", "Enter" });
  room.page().waitForFunction("until => Module.roomCycles(1) >= until || window.interimHalts.length > 0", JSON(cycles[1].asNumber() + SET_TIME_CYCLES), SET_TIME_TIMEOUT_MILLIS);
  const bool onNetOne = inkOf(room, NET) == inkOf(room, FIRST_DIGIT_OF_THE_HOST);
  const bool answered = inkOf(room, DATE_LINE).find('1') != std::string::npos;
  const JSON halts    = room.page().evaluate("() => window.interimHalts");
  room.saveTheScreenOf(1, _tests.build().output("room-time-server-101.png"));
  room.saveThePage(_tests.build().output("room-time-server.png"));
  report.check("room: SetTime typed on station 101 of the snapshot gets the date from the Gateway over the cable, and the net of its header, Alto 0#101#, reads as the 1 of 101 (screenshot room-time-server-101.png)",
               onNoNet && onNetOne && answered && halts.size() == 0, JSON::object({ { "onNoNet", onNoNet }, { "onNetOne", onNetOne }, { "answered", answered }, { "halts", halts } }).stringify());
  const std::string speed = room.page().textContent("#altoCard1 .speed");
  report.check("room: the speed of an Alto of a snapshot is that of what it runs, not of the cycle it starts at", room.page().evaluate("([pattern, text]) => new RegExp(pattern).test(text) && parseFloat(text) < 7", JSON::array({ App::SPEED_TEXT, speed })).asBoolean(), speed);
  room.checkNoPageErrors(report);
}

void SnapshotChecks::testRoomPageKeepsTheChoiceWhenASnapshotDoesNotOpen(Report& report) const {
  const Room room(_tests, PREPARED_ROOM, preparedRoom({ { "**/app/snapshots.json", Route::fulfill(200, "application/json", R"(["snapshots/half.snapshot","snapshots/ready.snapshot"])") },
                                                        { "**/snapshots/ready.snapshot", Route::fulfill(200, "application/octet-stream", "Interim snapshot, but damaged") },
                                                        { "**/snapshots/half.snapshot", Route::notFound() } }));
  choiceOf(room);
  room.page().click(SECOND_START);
  room.page().waitedForFunction(IS_REFUSED, JSON(1), App::STATUS_TIMEOUT_MILLIS);
  const JSON damaged = room.page().evaluate(SHOWN_CHOICE);
  report.check("room: a damaged snapshot leaves the choice, disabled and with the reason under it, and the status says to choose another",
               damaged["shown"] == JSON(true) && damaged["status"] == JSON("That snapshot does not open. Choose another start.") && damaged["starts"][0]["enabled"] == JSON(true) && damaged["starts"][1]["enabled"] == JSON(false) &&
               damaged["starts"][1]["refusal"] == JSON("Not opened: the snapshot is damaged") && damaged["starts"][2]["enabled"] == JSON(true) && damaged["starts"][2]["refusal"] == JSON(""), damaged.stringify());
  room.page().click(THIRD_START);
  room.page().waitedForFunction(IS_REFUSED, JSON(2), App::STATUS_TIMEOUT_MILLIS);
  const JSON missing = room.page().evaluate(SHOWN_CHOICE);
  report.check("room: a snapshot that cannot be fetched says so under it, and the one refused before stays disabled",
               missing["starts"][2]["enabled"] == JSON(false) && missing["starts"][2]["refusal"] == JSON("Not opened: cannot fetch the snapshot restricted/snapshots/half.snapshot (restricted/snapshots/half.snapshot: 404)") && missing["starts"][1]["enabled"] == JSON(false) && missing["starts"][0]["enabled"] == JSON(true), missing.stringify());
  const std::string fetched = fetchedOf(room).stringify();
  report.check("room: a snapshot that does not open is known before any Worker starts and any PROM is fetched", room.page().workers().empty() && fetched.find("/ROM/") == std::string::npos, fetched);
  room.page().click("#roomChoice li button");
  const std::string status = statusOnceNotFetching(room);
  report.check("room: after a snapshot that did not open the user can start from scratch", status.rfind("Not started: cannot fetch the Alto II XM PROMs", 0) == 0, status);
  room.checkNoPageErrors(report);
}

void SnapshotChecks::testRoomPageRefusesTheSnapshotOfAnotherHardware(Report& report) const {
  if (skipsWithoutTheTimeServerSnapshot(report, "a room whose hardware changed refuses its snapshot")) {
    return;
  }
  const JSON changed = JSON::parse(R"json({"name":"Changed","machines":[{"label":"Gateway","controlRAM":"3K","hostAddress":"1","drive0":"gateway.dsk44"},{"label":"Station","controlRAM":"3K","hostAddress":"101","drive0":"diag.dsk"}],
    "snapshots":[{"label":"Ready","file":"snapshots/time-server.snapshot"}]})json");
  const Room room(_tests, "?room=rooms/changed.json", { { "**/rooms/changed.json", App::servedRun(changed) }, { "**/app/snapshots.json", timeServerSaved() } });
  choiceOf(room);
  room.page().click(SECOND_START);
  room.page().waitedForFunction(IS_REFUSED, JSON(1), App::STATUS_TIMEOUT_MILLIS);
  const JSON refused = room.page().evaluate(SHOWN_CHOICE);
  report.check("room: a snapshot of another hardware than the room's says how it differs under it, with no Worker started",
               refused["starts"][1]["refusal"] == JSON("Not opened: the Alto 101 of this snapshot has 1K of control RAM, and the room's has 3K of control RAM") && refused["starts"][1]["enabled"] == JSON(false) && room.page().workers().empty(), refused.stringify());
  room.checkNoPageErrors(report);
}

void SnapshotChecks::testRoomPageOpensASnapshotInTheRoomItCarries(Report& report) const {
  if (skipsWithoutTheTimeServerSnapshot(report, "a snapshot opens in the room it carries")) {
    return;
  }
  JSON carried = CommittedFiles(_tests.build().app("rooms")).named("time-server.json");
  carried.set("name", "Carried");
  const JSON today = JSON::parse(R"json({"name":"Today","machines":[{"label":"Alone","controlRAM":"3K","drive0":null}],"snapshots":[{"label":"Ready","file":"snapshots/time-server.snapshot"}]})json");
  const Room room(_tests, "?room=rooms/changed.json", { { "**/rooms/changed.json", App::servedRun(today) }, { "**/app/snapshots.json", timeServerSaved() },
                                                        { "**/" + TIME_SERVER_FILE, Route::fulfill(200, "application/octet-stream", timeServerCarrying(carried).bytes()) } });
  choiceOf(room);
  room.page().waitedForFunction(HAS_TWO_SCREENS, JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON offered = room.page().evaluate(SHOWN_CHOICE);
  const JSON names   = room.page().evaluate("() => Array.from(document.querySelectorAll('#roomChoice li:nth-child(2) canvas')).map(canvas => canvas.title)");
  report.check("room: a snapshot that carries a room of more Altos than today's shows the screens of all of them",
               offered["name"] == JSON("Today") && names == JSON::array({ "Alone", "Alto 2" }), names.stringify());
  room.page().click(SECOND_START);
  const std::string status = statusOnceNotFetching(room);
  const bool        runs   = room.page().waitedForFunction("() => Module.roomCycles(0) > 0 && Module.roomCycles(1) > 0", JSON(), App::CYCLES_TIMEOUT_MILLIS);
  const JSON        shown  = room.page().evaluate(SHOWN_CHOICE);
  report.check("room: a snapshot that carries its room opens in it, with its name and its Altos, though today's room has other hardware",
               status == "Running." && runs && shown["name"] == JSON("Carried") && room.screenBoxes().size() == 2, App::withCycles(status + shown.stringify(), room.page()));
  room.checkNoPageErrors(report);
}

JSON SnapshotChecks::openedFromTheLobby(const Page& page, const std::string& file) {
  page.chooseFile("#openRun", file);
  page.waitedForFunction("() => document.getElementById('roomStatus') !== null && /^(Running|Not started)/.test(document.getElementById('roomStatus').textContent)", JSON(), App::STATUS_TIMEOUT_MILLIS);
  return page.evaluate("() => ({ status: document.getElementById('roomStatus').textContent, name: document.getElementById('roomName').textContent, address: location.search, screens: document.querySelectorAll('#roomScreens > canvas').length })");
}

void SnapshotChecks::testLobbyOpensASnapshotFromTheComputerWithNothingOfItsOnTheServer(Report& report) const {
  if (skipsWithoutTheTimeServerSnapshot(report, "the lobby opens a snapshot of the computer")) {
    return;
  }
  JSON carried = CommittedFiles(_tests.build().app("rooms")).named("time-server.json");
  carried.set("name", "Mine");
  SnapshotFile image = timeServerCarrying(carried);
  image.carryPROMs(proms());
  const TemporaryFolder folder;
  const auto            page = _tests.newPage();
  page->route("**/ROM/**", Route::notFound());
  page->route("**/rooms/time-server.json", Route::notFound());
  page->route("**/*.dsk*", Route::notFound());
  page->goTo("/app/index.html");
  const JSON opened = openedFromTheLobby(*page, folder.write("my gateway.snapshot", image.bytes()));
  const bool runs   = page->waitedForFunction("() => Module.roomCycles(0) > 60000000 && Module.roomCycles(1) > 60000000", JSON(), App::CYCLES_TIMEOUT_MILLIS);
  report.check("lobby: Open… starts a snapshot of the computer where it was saved, in the room it carries, with neither the room, nor its packs, nor any PROM on the server",
               opened == JSON::object({ { "status", "Running." }, { "name", "Mine" }, { "address", "?snapshot=my+gateway.snapshot" }, { "screens", 2 } }) && runs, App::withCycles(opened.stringify(), *page));
  page->evaluate("() => { document.getElementById('roomStatus').textContent = ''; location.reload(); }");
  page->waitedForFunction("() => document.getElementById('roomStatus') !== null && document.getElementById('roomStatus').textContent === 'Running.'", JSON(), App::STATUS_TIMEOUT_MILLIS);
  report.check("room: a page with a snapshot of the computer, loaded again, starts from it again", page->textContent("#roomStatus") == "Running." && page->textContent("#roomName") == "Mine", page->textContent("#roomStatus"));
}

void SnapshotChecks::testRoomPageTakesFromTheServerTheDisksASnapshotDoesNotCarry(Report& report) const {
  if (skipsWithoutTheTimeServerSnapshot(report, "a snapshot without its disks opens with those of the server")) {
    return;
  }
  const std::string gateway = bytesIn("restricted/" + GATEWAY_PACK);
  SnapshotFile      light   = timeServerCarrying(CommittedFiles(_tests.build().app("rooms")).named("time-server.json"));
  light.keepOnlyChangesOf("Alto 1", "drive 0", gateway);
  const App::Routes served = { { "**/app/snapshots.json", timeServerSaved() }, { "**/" + TIME_SERVER_FILE, Route::fulfill(200, "application/octet-stream", light.bytes()) } };
  const Room        room(_tests, TIME_SERVER_ROOM, served);
  choiceOf(room);
  room.page().click(SECOND_START);
  const std::string status = statusOnceNotFetching(room);
  const bool        runs   = room.page().waitedForFunction("() => Module.roomCycles(0) > 60000000 && Module.roomCycles(1) > 60000000", JSON(), App::CYCLES_TIMEOUT_MILLIS);
  const std::string packs  = fetchedOf(room).stringify();
  report.check("room: a snapshot that has only what changed in a disk takes that disk from the server, and no other",
               status == "Running." && runs && packs.find(GATEWAY_PACK) != std::string::npos && packs.find("diag.dsk") == std::string::npos, App::withCycles(status + packs, room.page()));
  room.checkNoPageErrors(report);
  App::Routes changed = served;
  changed.push_back({ "**/" + GATEWAY_PACK, Route::fulfill(200, "application/octet-stream", "x" + gateway.substr(1)) });
  const Room other(_tests, TIME_SERVER_ROOM, changed);
  choiceOf(other);
  other.page().click(SECOND_START);
  report.check("room: a snapshot without a disk that is another on the server is not started, and the page says which",
               statusOnceNotFetching(other) == "Not started: the disk gateway.dsk44 here is not the one this snapshot was saved with", statusOnceNotFetching(other));
}

void SnapshotChecks::testLobbySaysWhyASnapshotFromTheComputerDoesNotOpen(Report& report) const {
  const TemporaryFolder folder;
  const auto            page = _tests.newPage();
  page->goTo("/app/index.html");
  const JSON damaged = openedFromTheLobby(*page, folder.write("mine.snapshot", "Interim snapshot, but damaged"));
  report.check("lobby: a damaged snapshot of the computer is not started, and the page says why", damaged["status"] == JSON("Not started: the snapshot is damaged"), damaged.stringify());
  const Room other(_tests, "?snapshot=other.snapshot");
  const JSON lost = other.statusOnceSettled();
  report.check("room: a browser without the snapshot its address names says to open it again", lost == JSON("Not started: other.snapshot is a file of your computer, and this browser does not have it: open it again from the Lobby."), lost.stringify());
  if (skipsWithoutTheTimeServerSnapshot(report, "a snapshot with no room says where to open it")) {
    return;
  }
  page->goTo("/app/index.html");
  const JSON roomless = openedFromTheLobby(*page, _resources.file("restricted/" + TIME_SERVER_FILE));
  report.check("lobby: a snapshot saved before it carried its room is not started, and the page says where to open it",
               roomless["status"] == JSON("Not started: this snapshot does not carry its room: open the room it was saved in and choose it there"), roomless.stringify());
}

void SnapshotChecks::testRoomPageTakesOneChoiceAtATime(Report& report) const {
  const Room room(_tests, PREPARED_ROOM, preparedRoom({ { "**/app/snapshots.json", Route::fulfill(200, "application/json", R"(["snapshots/ready.snapshot"])") }, { "**/snapshots/ready.snapshot", Route::held() } }));
  choiceOf(room);
  room.page().click(SECOND_START);
  const JSON fetching = room.page().evaluate(SHOWN_CHOICE);
  report.check("room: while the page fetches the snapshot chosen the status says so, and no start can be chosen",
               fetching["status"] == JSON("Fetching the snapshot ...") && fetching["starts"][0]["enabled"] == JSON(false) && fetching["starts"][1]["enabled"] == JSON(false), fetching.stringify());
  room.page().site().release();
}

void SnapshotChecks::testRoomPanelShowsTheHelpOfTheSnapshotAboveTheRooms(Report& report) const {
  if (skipsWithoutTheTimeServerSnapshot(report, "the panel shows the help of the snapshot a room starts from")) {
    return;
  }
  const JSON named = CommittedFiles(_tests.build().app("rooms")).named("time-server.json")["snapshots"][0];
  const Room room(_tests, TIME_SERVER_ROOM, { { "**/app/snapshots.json", timeServerSaved() } });
  choiceOf(room);
  const JSON before = room.page().evaluate(SHOWN_SNAPSHOT_HELP);
  report.check("room: until a snapshot is chosen the panel shows the help of the room alone", before["shown"] == JSON(false), before.stringify());
  room.page().click(SECOND_START);
  statusOnceNotFetching(room);
  const JSON shown = room.page().evaluate(SHOWN_SNAPSHOT_HELP);
  report.check("room: once a room starts from a snapshot its panel shows, above the help of the room, the label of the snapshot and its help, which says what is ready",
               shown == JSON::object({ { "shown", true }, { "label", named["label"] }, { "codes", JSON::array({}) }, { "starts", true }, { "above", true } }), shown.stringify());
  room.checkNoPageErrors(report);
}

bool SnapshotChecks::skipsWithoutTheFactorialOfPygmalion(Report& report, const std::string& what) const {
  if (_resources.has("restricted/" + PYGMALION_FACTORIAL)) {
    return false;
  }
  report.log("SKIP room: " + what + " (no " + PYGMALION_FACTORIAL + " in " + _resources.folder() + "/restricted)");
  return true;
}

void SnapshotChecks::testRoomPanelLeavesTheStepsASnapshotHasDone(Report& report) const {
  if (skipsWithoutTheFactorialOfPygmalion(report, "the panel leaves the steps a snapshot has done")) {
    return;
  }
  const Room room(_tests, PYGMALION_ROOM, { { "**/app/snapshots.json", Route::fulfill(200, "application/json", "[\"" + PYGMALION_FACTORIAL + "\"]") } });
  choiceOf(room);
  room.page().click(SECOND_START);
  statusOnceNotFetching(room);
  const JSON left = room.page().evaluate(STEPS_LEFT);
  report.check("room: from a snapshot of the demo its help starts at the first step left, and folds the steps already done, with nothing to press",
               left["first"] == JSON("Type Eval (6)`") && left["folded"] == JSON("The other steps of the demo") && left["open"] == JSON(false) && left["buttons"] == JSON(0) && left["typed"].stringify().find("init") == std::string::npos, left.stringify());
  const JSON offered = room.page().evaluate("() => document.querySelector('#altoCard0 .ownHelp').textContent");
  report.check("room: the card of an Alto of a snapshot does not tell how to start it from scratch", offered == JSON(""), offered.stringify());
  const std::string named = room.page().textContent("#altoTitle0 .snapshot");
  report.check("room: the title bar of an Alto names the snapshot it started from", named == "Factorial of 3", named);
  room.checkNoPageErrors(report);
}

void SnapshotChecks::testRoomPanelFoldsTheWholeHelpFromASnapshotOfTheUser(Report& report) const {
  if (skipsWithoutTheFactorialOfPygmalion(report, "the panel folds the help from scratch for a snapshot of the user")) {
    return;
  }
  const TemporaryFolder folder;
  const auto            page = _tests.newPage();
  page->goTo("/app/index.html");
  openedFromTheLobby(*page, folder.write("my icons.snapshot", bytesIn("restricted/" + PYGMALION_FACTORIAL)));
  const JSON left = page->evaluate(STEPS_LEFT);
  report.check("room: from a snapshot of the user, whose steps done nobody knows, the whole help is folded as how to do it from scratch",
               left["folded"] == JSON("How to do it from scratch") && left["open"] == JSON(false) && left["typed"] == JSON::array({}), left.stringify());
}

void SnapshotChecks::testRoomPageOffersTheStartsWholeOnAPhone(Report& report) const {
  const JSON named = CommittedFiles(_tests.build().app("rooms")).named("time-server.json")["snapshots"][0];
  JSON       three = JSON::parse(PREPARED);
  three.set("snapshots", JSON::array({ named, named, named }));
  for (const Device& phone : Device::PHONES) {
    const Room room(_tests, PREPARED_ROOM, preparedRoom({ { "**/rooms/prepared.json", App::servedRun(three) }, { "**/app/snapshots.json", timeServerSaved() } }), {}, phone);
    choiceOf(room);
    const JSON shown = room.page().evaluate(LAST_START_SCROLLED_TO);
    report.check("room: on an " + phone.name() + " the starts are buttons a finger can press, no wider than the page, and scroll to the last one",
                 shown["tall"] == JSON(true) && shown["overflows"] == JSON(false) && shown["lastReached"] == JSON(true), shown.stringify());
    room.checkNoPageErrors(report);
  }
}
