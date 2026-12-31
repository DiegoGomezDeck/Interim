#include "AppearanceSwitchChecks.hpp"

#include "App.hpp"
#include "Route.hpp"
#include "TouchScreen.hpp"


const std::string AppearanceSwitchChecks::TWO_ALTOS                    = R"json({"name":"Two","machines":[{"label":"101 Alto II XM","drive0":null},{"label":"102 Alto II XM","drive0":null}]})json";
const std::string AppearanceSwitchChecks::SHOWN                        = R"js(() => {
  const shown = selector => Array.from(document.querySelectorAll(selector)).filter(found => found.checkVisibility({ opacityProperty: true, visibilityProperty: true })).length;
  return { screens: shown('#roomScreens > canvas'), titles: shown('.altoTitle'), panel: shown('#roomPanel'), button: shown('#roomPanelToggle'), buttons: shown('button'), notice: shown('#roomNotice'), hint: shown('#roomHint') };
})js";
const std::string AppearanceSwitchChecks::LISTEN_TO_WHAT_THE_ALTO_GETS = R"js(() => {
  window.interimSent          = [];
  window.sendToTheFocusedAlto = message => window.interimSent.push(message.kind);
})js";
const std::string AppearanceSwitchChecks::PRESS_THE_MOUSE_ON           = R"js(selector => {
  window.interimSent = [];
  document.querySelector(selector).dispatchEvent(new MouseEvent('mousedown', { bubbles: true, cancelable: true, button: 0, clientX: 3, clientY: 3 }));
})js";
const std::string AppearanceSwitchChecks::IS_SHOWN                     = "() => document.getElementById('roomPanelToggle').checkVisibility() && document.getElementById('roomButton').checked";

AppearanceSwitchChecks::AppearanceSwitchChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void AppearanceSwitchChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testAllOffLeavesNothingOnThePageButTheAltos(report); });
  checks.add([this](Report& report) { testTheTitleBarsHideAloneAndTheirPlaceBringsOneUnderThePointer(report); });
  checks.add([this](Report& report) { testTheRoomButtonHidesAlone(report); });
  checks.add([this](Report& report) { testSaysHowToBringTheRoomButtonBackOnceThePanelIsClosed(report); });
  checks.add([this](Report& report) { testGivesTheAltosTheRoomOfTheRoomButton(report); });
  checks.add([this](Report& report) { testTheMouseHeldOnTheBackgroundBringsTheRoomButtonBackAndTheAltoGetsNothing(report); });
  checks.add([this](Report& report) { testTheMouseHeldOnAnAltoIsForTheAlto(report); });
  checks.add([this](Report& report) { testAFingerHeldAnywhereBringsTheRoomButtonBackAndAMovingOneDoesNot(report); });
  checks.add([this](Report& report) { testCommandReturnHidesTheRoomButtonAndBringsItBack(report); });
  checks.add([this](Report& report) { testAHaltIsToldWithTheRoomButtonHidden(report); });
  checks.add([this](Report& report) { testCommandReturnDoesNothingBehindAQuestionNorWhenHeld(report); });
  checks.add([this](Report& report) { testTheMouseHeldOnACardIsForTheCard(report); });
  checks.add([this](Report& report) { testTheSwitchesWaitForTheRoom(report); });
}

std::unique_ptr<Room> AppearanceSwitchChecks::roomOfTwo(const Device& device) const {
  auto room = std::make_unique<Room>(_tests, "?room=rooms/two.json", App::withoutPROMs({ { "**/rooms/two.json", Route::fulfill(200, "application/json", TWO_ALTOS) } }), App::InitScripts{}, device);
  room->statusOnceSettled();
  return room;
}

void AppearanceSwitchChecks::turnOff(const Room& room, const std::vector<std::string>& switches) const {
  if (!room.page().evaluate("() => document.getElementById('roomPanel').checkVisibility()").asBoolean()) {
    room.page().click("#roomPanelToggle");
  }
  room.page().evaluate("() => { document.getElementById('roomAppearance').open = true; }");
  for (const std::string& each : switches) {
    room.page().click(each);
  }
  room.page().click("#closeRoomPanel");
}

void AppearanceSwitchChecks::hideTheRoomButton(const Room& room) const {
  turnOff(room, { "#roomButton" });
}

void AppearanceSwitchChecks::testAllOffLeavesNothingOnThePageButTheAltos(Report& report) const {
  for (const Device& device : { Room::WINDOW, Device::window(1280, 800), Device::IPHONE_15_PORTRAIT }) {
    const auto room = roomOfTwo(device);
    turnOff(*room, { "#roomTitles", "#roomButton" });
    room->page().evaluate("() => notice.show('Running.')");
    room->page().waitForTimeout(HOLD_MILLIS);
    const JSON shown = room->page().evaluate(SHOWN);
    report.check("room: on the " + device.name() + " with Title bars and Room button off and the panel closed there is nothing on the page but the Altos",
                 shown == JSON::object({ { "screens", 2 }, { "titles", 0 }, { "panel", 0 }, { "button", 0 }, { "buttons", 0 }, { "notice", 0 }, { "hint", 0 } }), shown.stringify());
    room->checkNoPageErrors(report);
  }
}

void AppearanceSwitchChecks::testTheTitleBarsHideAloneAndTheirPlaceBringsOneUnderThePointer(Report& report) const {
  const auto room = roomOfTwo();
  turnOff(*room, {});
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON before = room->screenBoxes();
  turnOff(*room, { "#roomTitles" });
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON hidden = room->page().evaluate(SHOWN);
  report.check("room: Title bars off hides the titles of all the Altos and nothing else, and the screens move", hidden["titles"] == JSON(0) && hidden["button"] == JSON(1) && !(room->screenBoxes() == before), hidden.stringify());
  room->page().click("#altoTitle0 .label");
  const JSON under = room->page().evaluate(SHOWN);
  report.check("room: a hidden title shows while the pointer is over its place", under["titles"] == JSON(1), under.stringify());
  turnOff(*room, { "#roomTitles" });
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON again = room->page().evaluate(SHOWN);
  report.check("room: Title bars on again gives the titles back, with the screens in their places", again["titles"] == JSON(2) && room->screenBoxes() == before, again.stringify());
  room->checkNoPageErrors(report);
}

void AppearanceSwitchChecks::testTheRoomButtonHidesAlone(Report& report) const {
  const auto room = roomOfTwo();
  hideTheRoomButton(*room);
  const JSON shown = room->page().evaluate(SHOWN);
  report.check("room: Room button off hides the round button and leaves the titles", shown["button"] == JSON(0) && shown["titles"] == JSON(2), shown.stringify());
  room->checkNoPageErrors(report);
}

void AppearanceSwitchChecks::testSaysHowToBringTheRoomButtonBackOnceThePanelIsClosed(Report& report) const {
  const std::string hint = "() => ({ shown: document.getElementById('roomHint').checkVisibility(), text: document.getElementById('roomHint').textContent })";
  const auto        room = roomOfTwo();
  hideTheRoomButton(*room);
  const JSON told = room->page().evaluate(hint);
  report.check("room: once the panel is closed with the room button off, a line says for a moment how to bring it back", told == JSON::object({ { "shown", true }, { "text", "To bring the room button back, hold still on the background for two seconds" } }), told.stringify());
  room->checkNoPageErrors(report);
}

void AppearanceSwitchChecks::testGivesTheAltosTheRoomOfTheRoomButton(Report& report) const {
  const Room room(_tests, "?room=rooms/one.json", App::withoutPROMs({ { "**/rooms/one.json", Route::fulfill(200, "application/json", R"json({"name":"One","machines":[{"label":"101 Alto II XM","drive0":null}]})json") } }), App::InitScripts{}, Device::window(834, 1194));
  room.statusOnceSettled();
  const JSON before = room.screenBoxes();
  hideTheRoomButton(room);
  room.page().waitForTimeout(MOVE_MILLIS);
  const JSON alone = room.screenBoxes();
  room.page().evaluate(PRESS_THE_MOUSE_ON, "#roomScreens");
  room.page().waitForTimeout(HOLD_MILLIS + MOVE_MILLIS);
  const JSON after = room.screenBoxes();
  report.check("room: with the room button hidden the Alto takes its room too, and gives it back when the button comes back",
               alone[0]["width"].asNumber() > before[0]["width"].asNumber() && after == before, JSON::array({ before, alone, after }).stringify());
  room.checkNoPageErrors(report);
}

void AppearanceSwitchChecks::testTheMouseHeldOnTheBackgroundBringsTheRoomButtonBackAndTheAltoGetsNothing(Report& report) const {
  const auto room = roomOfTwo();
  hideTheRoomButton(*room);
  room->page().evaluate(LISTEN_TO_WHAT_THE_ALTO_GETS);
  room->page().evaluate(PRESS_THE_MOUSE_ON, "#roomScreens");
  const JSON sent = room->page().evaluate("() => window.interimSent");
  room->page().waitForTimeout(HOLD_MILLIS);
  const JSON back = room->page().evaluate(IS_SHOWN);
  report.check("room: a mouse button held on the background brings the room button back after two seconds, and no Alto gets it", sent == JSON::array({}) && back == JSON(true), JSON::array({ sent, back }).stringify());
  room->checkNoPageErrors(report);
}

void AppearanceSwitchChecks::testTheMouseHeldOnAnAltoIsForTheAlto(Report& report) const {
  const auto room = roomOfTwo();
  hideTheRoomButton(*room);
  room->page().evaluate(LISTEN_TO_WHAT_THE_ALTO_GETS);
  room->page().evaluate(PRESS_THE_MOUSE_ON, "#altoScreen0");
  const JSON sent = room->page().evaluate("() => window.interimSent");
  room->page().waitForTimeout(HOLD_MILLIS);
  const JSON back = room->page().evaluate(IS_SHOWN);
  report.check("room: a mouse button held on an Alto goes to the Alto and does not bring the room button back", sent == JSON::array({ "mouseDown" }) && back == JSON(false), JSON::array({ sent, back }).stringify());
  room->checkNoPageErrors(report);
}

void AppearanceSwitchChecks::testAFingerHeldAnywhereBringsTheRoomButtonBackAndAMovingOneDoesNot(Report& report) const {
  const auto        room = roomOfTwo(Device::IPHONE_15_PORTRAIT);
  const TouchScreen touch(room->page());
  hideTheRoomButton(*room);
  const TouchScreen::Finger finger = TouchScreen::middleOf(room->screenBoxes()[0], 1);
  touch.start({ finger });
  touch.move({ { finger.x + 30, finger.y, finger.id } });
  room->page().waitForTimeout(HOLD_MILLIS);
  const JSON moved = room->page().evaluate(IS_SHOWN);
  touch.end();
  touch.start({ finger });
  room->page().waitForTimeout(HOLD_MILLIS);
  const JSON held = room->page().evaluate(IS_SHOWN);
  touch.end();
  report.check("room: a finger held still two seconds, on an Alto too, brings the room button back, and one that moves does not", moved == JSON(false) && held == JSON(true), JSON::array({ moved, held }).stringify());
  room->checkNoPageErrors(report);
}

void AppearanceSwitchChecks::testCommandReturnHidesTheRoomButtonAndBringsItBack(Report& report) const {
  const std::string press = "() => { document.body.dispatchEvent(new KeyboardEvent('keydown', { bubbles: true, cancelable: true, key: 'Enter', code: 'Enter', metaKey: true })); return document.getElementById('roomButton').checked; }";
  const auto        room  = roomOfTwo();
  const JSON        off   = room->page().evaluate(press);
  const JSON        on    = room->page().evaluate(press);
  report.check("room: Command with Return hides the room button and brings it back", off == JSON(false) && on == JSON(true), JSON::array({ off, on }).stringify());
  room->checkNoPageErrors(report);
}

void AppearanceSwitchChecks::testAHaltIsToldWithTheRoomButtonHidden(Report& report) const {
  const std::string shown = "() => { const notice = document.getElementById('roomNotice'); return notice.checkVisibility() ? document.getElementById('roomStatus').textContent : ''; }";
  const auto        room  = roomOfTwo();
  hideTheRoomButton(*room);
  const JSON notStarted = room->page().evaluate(shown);
  room->page().evaluate("() => notice.show('Running.')");
  const JSON running = room->page().evaluate(shown);
  room->page().evaluate("() => Module.onAltoHalted(1, 'the microcode jumped to 0', 1234)");
  const JSON halted = room->page().evaluate(shown);
  report.check("room: with the room button hidden the page still says that a room did not start or that an Alto halted, and nothing else",
               notStarted.asString().find("Not started") == 0 && running == JSON("") && halted.asString().find("the microcode jumped to 0") != std::string::npos, JSON::array({ notStarted, running, halted }).stringify());
  room->checkNoPageErrors(report);
}

void AppearanceSwitchChecks::testCommandReturnDoesNothingBehindAQuestionNorWhenHeld(Report& report) const {
  const std::string press = "repeat => { document.activeElement.dispatchEvent(new KeyboardEvent('keydown', { bubbles: true, cancelable: true, key: 'Enter', code: 'Enter', metaKey: true, repeat: repeat })); return document.getElementById('roomButton').checked; }";
  const auto        room  = roomOfTwo();
  const JSON        off   = room->page().evaluate(press, JSON(false));
  const JSON        held  = room->page().evaluate(press, JSON(true));
  room->page().evaluate("() => document.getElementById('lobbyQuestion').showModal()");
  const JSON behind = room->page().evaluate(press, JSON(false));
  report.check("room: Command with Return held changes the room button once, and not behind an open question", off == JSON(false) && held == JSON(false) && behind == JSON(false), JSON::array({ off, held, behind }).stringify());
  room->checkNoPageErrors(report);
}

void AppearanceSwitchChecks::testTheMouseHeldOnACardIsForTheCard(Report& report) const {
  const std::string isTaken = "selector => !document.querySelector(selector).dispatchEvent(new MouseEvent('mousedown', { bubbles: true, cancelable: true, button: 0, clientX: 3, clientY: 3 }))";
  const auto        room    = roomOfTwo();
  hideTheRoomButton(*room);
  room->page().click("#altoTitle0 .label");
  const JSON card = room->page().evaluate(isTaken, "#altoCard0 h2");
  room->page().waitForTimeout(HOLD_MILLIS);
  const JSON back       = room->page().evaluate(IS_SHOWN);
  const JSON background = room->page().evaluate(isTaken, "#roomScreens");
  report.check("room: with the room button hidden the mouse held on a card is for its text, and only on the background brings the button back", card == JSON(false) && back == JSON(false) && background == JSON(true),
               JSON::array({ card, back, background }).stringify());
  room->checkNoPageErrors(report);
}

void AppearanceSwitchChecks::testTheSwitchesWaitForTheRoom(Report& report) const {
  const std::string disabled = "() => ['roomTitles', 'roomButton', 'roomHardwareSound', 'roomFansAndMotors'].map(id => document.getElementById(id).disabled)";
  const Room        none(_tests, "");
  none.statusOnceSettled();
  const JSON before = none.page().evaluate(disabled);
  const JSON after  = roomOfTwo()->page().evaluate(disabled);
  report.check("room: the switches of Appearance wait for the Altos of the room", before == JSON::array({ true, true, true, true }) && after == JSON::array({ false, false, false, false }), JSON::array({ before, after }).stringify());
  none.checkNoPageErrors(report);
}
