#include "Room.hpp"

#include "CommittedFiles.hpp"
#include "Route.hpp"
#include "TestSite.hpp"

#include <algorithm>


const std::string Room::ROOM_PAGE          = "/app/room.html";
const Device      Room::WINDOW             = Device::window(1280, 800);
const std::string Room::MUSIC_XMSMALL_ROOM = "?room=rooms/music-xmsmall.json";
const std::string Room::TWO_STATIONS_ROOM  = "?room=rooms/two-stations.json";
const std::string Room::XMSMALL_RUN        = "?room=runs/xmsmall.json";
const std::string Room::SCREEN_BOXES       = R"js(() => Array.from(document.querySelectorAll('#roomScreens canvas')).map(canvas => {
  const box = canvas.getBoundingClientRect();
  return { id: canvas.id, size: canvas.width + 'x' + canvas.height, x: Math.round(box.x), y: Math.round(box.y), width: Math.round(box.width), height: Math.round(box.height) };
}))js";
const std::string Room::CYCLES             = "() => Array.from(document.querySelectorAll('#roomScreens canvas')).map((canvas, machine) => Module.roomCycles(machine))";
const std::string Room::MUSIC_XMSMALL_FILE = "**/rooms/music-xmsmall.json";

Room::Room(const BrowserTests& tests, const std::string& query, const App::Routes& routes, const App::InitScripts& initScripts, const Device& device) :
  _page(tests.newPage(device))
{
  _page->route(MUSIC_XMSMALL_FILE, Route::fulfill(200, "application/json", musicAndXmsmall(tests.build()).stringify()));
  for (const auto& [glob, route] : routes) {
    _page->route(glob, route);
  }
  for (const auto& [script, argument] : initScripts) {
    _page->addInitScript(script, argument);
  }
  _page->goTo(ROOM_PAGE + query);
  _page->waitedForFunction("() => window.interimReady === true", JSON(), App::STATUS_TIMEOUT_MILLIS);
}

Page& Room::page() const {
  return *_page;
}

JSON Room::statusOnceSettled() const {
  _page->waitedForFunction("() => document.getElementById('roomStatus') !== null && !document.getElementById('roomStatus').textContent.startsWith('Fetching') && !document.getElementById('roomStatus').textContent.startsWith('Loading')", JSON(), App::STATUS_TIMEOUT_MILLIS);
  return _page->evaluate("() => document.getElementById('roomStatus') === null ? null : document.getElementById('roomStatus').textContent");
}

JSON Room::screenBoxes() const {
  return _page->evaluate(SCREEN_BOXES);
}

JSON Room::cycles() const {
  return _page->evaluate(CYCLES);
}

bool Room::runsAtOnePaceAfter(const JSON& cycles) const {
  return _page->waitedForFunction("cycles => Module.roomCycles(0) > cycles && Math.abs(Module.roomCycles(0) - Module.roomCycles(1)) < Module.roomCycles(0) / 1000", cycles[0], App::STATUS_TIMEOUT_MILLIS);
}

void Room::openSetup() const {
  if (_page->evaluate("() => !document.getElementById('roomSetup').hidden").asBoolean()) {
    return;
  }
  if (_page->evaluate("() => document.getElementById('roomPanel').hidden").asBoolean()) {
    _page->click("#roomPanelToggle");
  }
  _page->click("#roomSetupTile");
}

void Room::closeSetup() const {
  _page->click("#setupGo");
}

void Room::clickTheMiddleOf(const JSON& box) const {
  _page->mouseClick(box["x"].asNumber() + box["width"].asNumber() / 2, box["y"].asNumber() + box["height"].asNumber() / 2);
}

void Room::saveTheScreenOf(int machine, const std::string& file) const {
  App::write(file, _page->screenshotOf("#" + screenOf(machine)));
}

void Room::saveThePage(const std::string& file) const {
  App::write(file, _page->fullPageScreenshot());
}

void Room::checkNoPageErrors(Report& report) const {
  report.check("room: no page errors", _page->errors().empty(), BrowserTests::json(_page->errors()));
}

JSON Room::musicAndXmsmall(const TestBuild& build) {
  const CommittedFiles runs(build.app("runs"));
  JSON                 room = JSON::object({ { "name", "Alto I Music and Alto II Smalltalk-76 (music-xmsmall)" } });
  room.set("machines", JSON::array({ labelled("Alto I: Smalltalk-72 Music System", runs.named("music.json")), labelled("Alto II XM: Smalltalk-76", runs.named("xmsmall.json")) }));
  return room;
}

JSON Room::labelled(const std::string& label, JSON run) {
  run.set("label", label);
  return run;
}

std::string Room::screenOf(int machine) {
  return "altoScreen" + std::to_string(machine);
}

bool Room::hasItsRuns(const TestBuild& build, const std::string& file) {
  const Resources resources(build.resources());
  const JSON      room     = JSON::parse(TestSite::readFile(build.app("rooms/" + file)));
  const auto&     machines = room["machines"].items();
  return std::all_of(machines.begin(), machines.end(), [&resources](const JSON& machine) {
    return resources.has("restricted/" + machine["drive0"].asString());
  }) && resources.bootTheAltoI() && resources.bootXMSMALL();
}

bool Room::skipsWithoutItsResources(Report& report, const Resources& resources, const std::string& what) {
  if (resources.bootTheAltoI() && resources.bootXMSMALL()) {
    return false;
  }
  report.log("SKIP room: " + what + " (no Alto I or Alto II PROMs, music.dsk or xmsmall.dsk in " + resources.folder() + "/restricted)");
  return true;
}
