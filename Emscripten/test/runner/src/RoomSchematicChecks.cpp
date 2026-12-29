#include "RoomSchematicChecks.hpp"

#include "App.hpp"
#include "Route.hpp"


const std::string RoomSchematicChecks::WIRED   = R"json({"name":"Wired","machines":[{"label":"Client","drive0":null,"hostAddress":"101"},{"label":"Server","drive0":null,"hostAddress":"3","printer":"dover","trident0":"blank T-300"}]})json";
const std::string RoomSchematicChecks::UNWIRED = R"json({"name":"Unwired","machines":[{"label":"One","drive0":null},{"label":"Two","drive0":null}]})json";
const std::string RoomSchematicChecks::RUN     = R"json({"name":"Run","drive0":null,"playsAudioDAC":true,"utilityPort":"hytype"})json";
const std::string RoomSchematicChecks::SHOWN   = R"js(() => {
  const shown = selector => Array.from(document.querySelectorAll('#roomSchematic ' + selector)).filter(found => found.checkVisibility()).length;
  return { cable: shown('.cable'), drops: shown('.drop'), transceivers: shown('.transceiver'), devices: Array.from(document.querySelectorAll('#roomSchematic .device')).filter(found => found.checkVisibility()).map(found => found.getAttribute('aria-label')) };
})js";

RoomSchematicChecks::RoomSchematicChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void RoomSchematicChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testDrawsTheCableAndTheDevicesOfEachAlto(report); });
  checks.add([this](Report& report) { testDrawsThemOnlyInTheOverview(report); });
  checks.add([this](Report& report) { testDrawsTheDevicesOfTheOnlyAltoOfARun(report); });
  checks.add([this](Report& report) { testAltosOnlyHidesThem(report); });
  checks.add([this](Report& report) { testOffersNothingWhereThereIsNothingToDraw(report); });
}

std::unique_ptr<Room> RoomSchematicChecks::roomOf(const std::string& json, const Device& device) const {
  auto room = std::make_unique<Room>(_tests, "?room=rooms/wired.json", App::withoutPROMs({ { "**/rooms/wired.json", Route::fulfill(200, "application/json", json) } }), App::InitScripts{}, device);
  room->statusOnceSettled();
  return room;
}

void RoomSchematicChecks::toggleTheWiring(const Room& room) const {
  if (!room.page().evaluate("() => document.getElementById('roomPanel').checkVisibility()").asBoolean()) {
    room.page().click("#roomPanelToggle");
  }
  room.page().evaluate("() => { document.getElementById('roomAppearance').open = true; }");
  room.page().click("#roomWiring");
  room.page().waitForTimeout(MOVE_MILLIS);
}

static JSON nothingDrawn() {
  return JSON::object({ { "cable", 0 }, { "drops", 0 }, { "transceivers", 0 }, { "devices", JSON::array({}) } });
}

void RoomSchematicChecks::testDrawsTheCableAndTheDevicesOfEachAlto(Report& report) const {
  for (const Device& device : { Room::WINDOW, Device::window(1280, 800), Device::IPHONE_15_PORTRAIT }) {
    const auto room   = roomOf(WIRED, device);
    const JSON before = room->page().evaluate(SHOWN);
    toggleTheWiring(*room);
    const JSON shown  = room->page().evaluate(SHOWN);
    report.check("room: on the " + device.name() + " Cable and devices, in Appearance, draws the Ethernet and the devices of each Alto, and until then nothing",
                 before == nothingDrawn() && shown["cable"].asNumber() >= 1 && shown["drops"] == JSON(2) && shown["transceivers"] == JSON(2) && shown["devices"] == JSON::array({ "Dover", "Trident T-300" }), JSON::array({ before, shown }).stringify());
    toggleTheWiring(*room);
    const JSON after = room->page().evaluate(SHOWN);
    report.check("room: on the " + device.name() + " the same choice takes them away", after == nothingDrawn(), after.stringify());
    room->checkNoPageErrors(report);
  }
}

void RoomSchematicChecks::testDrawsThemOnlyInTheOverview(Report& report) const {
  const auto room = roomOf(WIRED, Device::window(1280, 800));
  toggleTheWiring(*room);
  room->page().click("#altoScreen0");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON focused = room->page().evaluate(SHOWN);
  room->page().click("#roomOverview");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON overview = room->page().evaluate(SHOWN);
  report.check("room: the cable and the devices go while an Alto is focused and come back in the overview", focused == nothingDrawn() && overview["drops"] == JSON(2), JSON::array({ focused, overview }).stringify());
  room->checkNoPageErrors(report);
}

void RoomSchematicChecks::testDrawsTheDevicesOfTheOnlyAltoOfARun(Report& report) const {
  for (const Device& device : { Device::window(1280, 800), Device::IPHONE_15_PORTRAIT }) {
    const auto room = roomOf(RUN, device);
    toggleTheWiring(*room);
    const JSON shown = room->page().evaluate(SHOWN);
    report.check("room: on the " + device.name() + " Cable and devices draws the devices of the only Alto of a run too", shown["cable"] == JSON(0) && shown["devices"] == JSON::array({ "Audio DAC", "HyType" }), shown.stringify());
    room->checkNoPageErrors(report);
  }
}

void RoomSchematicChecks::testAltosOnlyHidesThem(Report& report) const {
  const auto room = roomOf(WIRED, Device::window(1280, 800));
  toggleTheWiring(*room);
  room->page().click("#roomAltosOnly");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON shown = room->page().evaluate(SHOWN);
  report.check("room: Altos only leaves out the cable and the devices", shown == nothingDrawn(), shown.stringify());
  room->checkNoPageErrors(report);
}

void RoomSchematicChecks::testOffersNothingWhereThereIsNothingToDraw(Report& report) const {
  const std::string offered = "() => !document.getElementById('roomWiringChoice').hidden";
  const auto        wired   = roomOf(WIRED, Room::WINDOW);
  const auto        unwired = roomOf(UNWIRED, Room::WINDOW);
  const JSON        both    = JSON::array({ wired->page().evaluate(offered), unwired->page().evaluate(offered) });
  report.check("room: Cable and devices is offered only in a room with a cable or a device", both == JSON::array({ true, false }), both.stringify());
  wired->checkNoPageErrors(report);
  unwired->checkNoPageErrors(report);
}
