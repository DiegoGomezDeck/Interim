#include "Room.hpp"

#include "TestSite.hpp"

#include <algorithm>


const std::string Room::ROOM_PAGE          = "/app/room.html";
const Device      Room::WINDOW             = Device::window(1280, 800);
const std::string Room::MUSIC_XMSMALL_ROOM = "?room=rooms/music-xmsmall.json";
const std::string Room::TWO_STATIONS_ROOM  = "?room=rooms/two-stations.json";
const std::string Room::SCREEN_BOXES       = R"js(() => Array.from(document.querySelectorAll('#roomScreens canvas')).map(canvas => {
  const box = canvas.getBoundingClientRect();
  return { id: canvas.id, size: canvas.width + 'x' + canvas.height, x: Math.round(box.x), y: Math.round(box.y), width: Math.round(box.width), height: Math.round(box.height) };
}))js";
const std::string Room::CYCLES             = "() => Array.from(document.querySelectorAll('#roomScreens canvas')).map((canvas, machine) => Module.roomCycles(machine))";

Room::Room(const BrowserTests& tests, const std::string& query, const App::Routes& routes, const App::InitScripts& initScripts, const Device& device) :
  _page(tests.newPage(device))
{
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

std::string Room::screenOf(int machine) {
  return "altoScreen" + std::to_string(machine);
}

bool Room::hasItsRuns(const TestBuild& build, const std::string& file) {
  const Resources resources(build.resources());
  const JSON      room     = JSON::parse(TestSite::readFile(build.app("rooms/" + file)));
  const auto&     machines = room["machines"].items();
  return std::all_of(machines.begin(), machines.end(), [&build, &resources](const JSON& machine) {
    const JSON run = JSON::parse(TestSite::readFile(build.app("runs/" + machine["run"].asString() + ".json")));
    return resources.has("restricted/" + run["drive0"].asString());
  }) && resources.bootTheAltoI() && resources.bootXMSMALL();
}

bool Room::skipsWithoutItsResources(Report& report, const Resources& resources, const std::string& what) {
  if (resources.bootTheAltoI() && resources.bootXMSMALL()) {
    return false;
  }
  report.log("SKIP room: " + what + " (no Alto I or Alto II PROMs, music.dsk or xmsmall.dsk in " + resources.folder() + "/restricted)");
  return true;
}
