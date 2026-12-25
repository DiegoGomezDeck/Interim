#include "RoomFileChecks.hpp"

#include "App.hpp"
#include "PNGSize.hpp"
#include "Room.hpp"
#include "TemporaryFolder.hpp"

#include <algorithm>
#include <cmath>


const std::string RoomFileChecks::OPENED       = R"js(() => ({
  status:  document.getElementById('roomStatus').textContent,
  name:    document.getElementById('roomName').textContent,
  screens: document.querySelectorAll('#roomScreens canvas').length,
  opened:  new URLSearchParams(location.search).get('opened')
}))js";
const std::string RoomFileChecks::PHONE_LAYOUT = R"js(tapTarget => {
  const inside   = (box, around) => box.left >= around.left - 1 && box.top >= around.top - 1 && box.right <= around.right + 1 && box.bottom <= around.bottom + 1;
  const boxOf    = selector => document.querySelector(selector).getBoundingClientRect();
  const page     = { left: 0, top: 0, right: innerWidth, bottom: innerHeight };
  const controls = Array.from(document.querySelectorAll('.masthead button, .masthead .button, .altoCard button, .altoCard summary')).filter(control => control.checkVisibility());
  const masthead = Array.from(document.querySelectorAll('.masthead > *')).filter(part => part.checkVisibility() && part.getBoundingClientRect().width > 0).map(part => part.getBoundingClientRect());
  const screen   = boxOf('#altoScreen0');
  return {
    screenInThePage: inside(screen, page),
    cardInTheRoom:   inside(boxOf('#altoCard0'), boxOf('#roomScreens')),
    cardOverflows:   document.getElementById('altoCard0').scrollWidth > document.getElementById('altoCard0').clientWidth,
    oneLine:         masthead.every(box => box.top < masthead[0].bottom && box.bottom > masthead[0].top && inside(box, page)),
    nameWidth:       boxOf('#roomName').width,
    wholeName:       document.getElementById('roomName').scrollWidth,
    small:           controls.filter(control => control.getBoundingClientRect().height < tapTarget).map(control => control.textContent),
    sideways:        document.documentElement.scrollWidth > innerWidth
  };
})js";

RoomFileChecks::RoomFileChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void RoomFileChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testCardTakesAScreenshotOfItsAlto(report); });
  checks.add([this](Report& report) { testRoomPageOpensARunAndARoomFromTheComputer(report); });
  checks.add([this](Report& report) { testRoomPageSaysWhyItDoesNotStartAFileFromTheComputer(report); });
  checks.add([this](Report& report) { testRoomPageSaysWhichAltosHaveNoPackToBoot(report); });
  checks.add([this](Report& report) { testRoomPageFitsARunInAPhone(report); });
}

void RoomFileChecks::openFromTheComputer(const Page& page, const std::string& file) {
  page.evaluate("() => { window.interimBeforeOpening = true; }");
  page.chooseFile("#roomOpen", file);
  page.waitedForFunction("() => window.interimBeforeOpening === undefined && document.getElementById('roomStatus') !== null && /^(Running|Not started)/.test(document.getElementById('roomStatus').textContent)", JSON(), App::STATUS_TIMEOUT_MILLIS);
}

void RoomFileChecks::testCardTakesAScreenshotOfItsAlto(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the card of an Alto takes a screenshot of it")) {
    return;
  }
  const Room room(_tests);
  room.statusOnceSettled();
  room.page().waitedForFunction("cycles => Module.roomCycles(1) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  room.page().click("#altoTitle1 .name");
  const Page::Download shot = room.page().download("#altoCard1 .screenshot");
  report.check("room: Screenshot, in the card of an Alto, gives its screen as a PNG of 606x808 named after the room and the Alto",
               shot.name == "music-xmsmall-2.png" && PNGSize::of(shot.bytes) == "606x808", JSON::object({ { "name", shot.name }, { "size", PNGSize::of(shot.bytes) } }).stringify());
  room.checkNoPageErrors(report);
}

void RoomFileChecks::testRoomPageOpensARunAndARoomFromTheComputer(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "Open… starts a run and a room from the computer")) {
    return;
  }
  const Room            room(_tests, Room::XMSMALL_RUN);
  const TemporaryFolder folder;
  room.statusOnceSettled();
  openFromTheComputer(room.page(), _tests.build().app("runs/games.json"));
  const JSON run = room.page().evaluate(OPENED);
  report.check("room: the button Open a snapshot, room or run from my computer… starts the run of a JSON file of the computer, with its packs from the server",
               run == JSON::object({ { "status", "Running." }, { "name", "Games (games)" }, { "screens", 1 }, { "opened", "games.json" } }), run.stringify());
  room.page().click("#altoTitle0 .name");
  const Page::Download shot = room.page().download("#altoCard0 .screenshot");
  report.check("room: the screenshot of a run from the computer is named after its file", shot.name == "games.png", shot.name);
  openFromTheComputer(room.page(), folder.write("music-xmsmall.json", Room::musicAndXmsmall(_tests.build()).stringify()));
  const JSON opened = room.page().evaluate(OPENED);
  report.check("room: the button Open a snapshot, room or run from my computer… starts the room of a JSON file of the computer too", opened["status"] == JSON("Running.") && opened["screens"] == JSON(2) && opened["opened"] == JSON("music-xmsmall.json"), opened.stringify());
  room.checkNoPageErrors(report);
}

void RoomFileChecks::testRoomPageSaysWhyItDoesNotStartAFileFromTheComputer(Report& report) const {
  const Room            room(_tests, "");
  const TemporaryFolder folder;
  room.statusOnceSettled();
  openFromTheComputer(room.page(), folder.write("mine.json", R"json({"drive0": null, "controlRAM": "2K"})json"));
  const JSON refused = room.page().textContent("#roomStatus");
  report.check("room: the page says what RunJSON refuses in a file of the computer, in its words", refused == JSON("Not started: the run mine.json says controlRAM \"2K\": it is \"1K\" or \"3K\""), refused.stringify());
  const Room other(_tests, "?opened=mine.json");
  const JSON lost = other.statusOnceSettled();
  report.check("room: a tab without the file of the computer its address names says to open it again", lost == JSON("Not started: mine.json is a file of your computer, and this tab does not have it: open it again from Info."), lost.stringify());
  room.checkNoPageErrors(report);
}

void RoomFileChecks::testRoomPageSaysWhichAltosHaveNoPackToBoot(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the status says which Altos have no pack to boot")) {
    return;
  }
  const JSON empty = JSON::parse(R"json({"machines":[{"label":"Full","drive0":"contralto2/Disks/xmsmall.dsk"},{"label":"Empty","drive0":null}]})json");
  const Room room(_tests, "?room=rooms/empty.json", { { "**/rooms/empty.json", App::servedRun(empty) } });
  const JSON status = room.statusOnceSettled();
  report.check("room: the status says which Altos have no pack in drive 0, so their screens stay blank", status == JSON("Running. No pack in drive 0 of Empty: nothing boots, so the screen stays blank."), status.stringify());
  room.checkNoPageErrors(report);
}

bool RoomFileChecks::keepsTheNameInView(const JSON& layout) {
  const double wholeName = layout["wholeName"].asNumber();
  return wholeName > 0 && std::ceil(layout["nameWidth"].asNumber()) >= std::min<double>(NAME_PIXELS, wholeName);
}

void RoomFileChecks::testRoomPageFitsARunInAPhone(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "a run fits in a phone")) {
    return;
  }
  for (const Device& phone : Device::PHONES) {
    const Room room(_tests, Room::XMSMALL_RUN, {}, {}, phone);
    room.statusOnceSettled();
    room.page().click("#altoTitle0 .name");
    const JSON layout = room.page().evaluate(PHONE_LAYOUT, Device::TAP_TARGET_PIXELS);
    report.check("room: on an " + phone.name() + " window the whole screen of a run shows, its card fits in the room, the masthead is one line that keeps the name in view, every control is at least " + std::to_string(Device::TAP_TARGET_PIXELS) + " px tall, and nothing scrolls sideways",
                 layout["screenInThePage"] == JSON(true) && layout["cardInTheRoom"] == JSON(true) && layout["cardOverflows"] == JSON(false) && layout["oneLine"] == JSON(true) && keepsTheNameInView(layout) && layout["small"].size() == 0 && layout["sideways"] == JSON(false),
                 layout.stringify());
    room.saveThePage(_tests.build().output("room-" + std::to_string(static_cast<int>(phone.viewport()["width"].asNumber())) + ".png"));
    room.checkNoPageErrors(report);
  }
}
