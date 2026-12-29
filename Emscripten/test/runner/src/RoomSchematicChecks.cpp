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
  checks.add([this](Report& report) { testAltosOnlyDrawsThemWhileTheChoiceIsOn(report); });
  checks.add([this](Report& report) { testOffersNothingWhereThereIsNothingToDraw(report); });
}

std::unique_ptr<Room> RoomSchematicChecks::roomOf(const std::string& json, const Device& device) const {
  auto room = std::make_unique<Room>(_tests, "?room=rooms/wired.json", App::withoutPROMs({ { "**/rooms/wired.json", Route::fulfill(200, "application/json", json) } }), App::InitScripts{}, device);
  room->statusOnceSettled();
  return room;
}

void RoomSchematicChecks::openTheAppearance(const Room& room) const {
  if (!room.page().evaluate("() => document.getElementById('roomPanel').checkVisibility()").asBoolean()) {
    room.page().click("#roomPanelToggle");
  }
  room.page().evaluate("() => { document.getElementById('roomAppearance').open = true; }");
}

void RoomSchematicChecks::toggleTheWiring(const Room& room) const {
  openTheAppearance(room);
  room.page().click("#roomWiring");
  room.page().waitForTimeout(MOVE_MILLIS);
}

void RoomSchematicChecks::enterAltosOnly(const Room& room) const {
  openTheAppearance(room);
  room.page().click("#roomAltosOnly");
  room.page().waitForTimeout(MOVE_MILLIS);
}

static JSON nothingDrawn() {
  return JSON::object({ { "cable", 0 }, { "drops", 0 }, { "transceivers", 0 }, { "devices", JSON::array({}) } });
}

void RoomSchematicChecks::testDrawsTheCableAndTheDevicesOfEachAlto(Report& report) const {
  const std::string chosen = "() => document.getElementById('roomWiring').checked";
  for (const Device& device : { Device::window(1440, 900), Device::PHONES[1] }) {
    const auto room       = roomOf(WIRED, device);
    const bool hasSpace   = device.name() != Device::PHONES[1].name();
    const JSON atFirst    = JSON::array({ room->page().evaluate(chosen), room->page().evaluate(SHOWN) });
    toggleTheWiring(*room);
    const JSON onceChosen = JSON::array({ room->page().evaluate(chosen), room->page().evaluate(SHOWN) });
    const JSON drawn      = hasSpace ? atFirst : onceChosen;
    const JSON notDrawn   = hasSpace ? onceChosen : atFirst;
    report.check("room: on the " + device.name() + " the Ethernet and the devices of each Alto are " + (hasSpace ? "drawn at first, until" : "not drawn at first, as the Altos would be much smaller, until") + " Cable and devices, in Appearance, says otherwise",
                 drawn[0] == JSON(true) && drawn[1]["cable"].asNumber() >= 1 && drawn[1]["drops"] == JSON(2) && drawn[1]["transceivers"] == JSON(2) && drawn[1]["devices"] == JSON::array({ "Dover", "Trident T-300" }) && notDrawn == JSON::array({ false, nothingDrawn() }), JSON::array({ atFirst, onceChosen }).stringify());
    room->checkNoPageErrors(report);
  }
}

void RoomSchematicChecks::testDrawsThemOnlyInTheOverview(Report& report) const {
  const auto room = roomOf(WIRED, Device::window(1440, 900));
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
  for (const Device& device : { Device::window(1440, 900), Device::IPHONE_15_PORTRAIT }) {
    const auto room = roomOf(RUN, device);
    const JSON shown = room->page().evaluate(SHOWN);
    report.check("room: on the " + device.name() + " the devices of the only Alto of a run are drawn at first too", shown["cable"] == JSON(0) && shown["devices"] == JSON::array({ "Audio DAC", "HyType" }), shown.stringify());
    room->checkNoPageErrors(report);
  }
}

void RoomSchematicChecks::testAltosOnlyDrawsThemWhileTheChoiceIsOn(Report& report) const {
  const auto room = roomOf(WIRED, Device::window(1440, 900));
  enterAltosOnly(*room);
  const JSON on = room->page().evaluate(SHOWN);
  room->page().evaluate("() => { window.dispatchEvent(new KeyboardEvent('keydown', { key: 'Enter', metaKey: true })); }");
  room->page().waitForTimeout(MOVE_MILLIS);
  toggleTheWiring(*room);
  enterAltosOnly(*room);
  const JSON off = room->page().evaluate(SHOWN);
  report.check("room: Altos only draws the cable and the devices while Cable and devices is on", on["drops"] == JSON(2) && on["devices"] == JSON::array({ "Dover", "Trident T-300" }) && off == nothingDrawn(), JSON::array({ on, off }).stringify());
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
