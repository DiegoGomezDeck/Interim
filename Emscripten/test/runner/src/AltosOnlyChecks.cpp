#include "AltosOnlyChecks.hpp"

#include "App.hpp"
#include "Route.hpp"
#include "TouchScreen.hpp"


const std::string AltosOnlyChecks::TWO_ALTOS                    = R"json({"name":"Two","machines":[{"label":"101 Alto II XM","drive0":null},{"label":"102 Alto II XM","drive0":null}]})json";
const std::string AltosOnlyChecks::SHOWN                        = R"js(() => {
  const shown = selector => Array.from(document.querySelectorAll(selector)).filter(found => found.checkVisibility({ opacityProperty: true, visibilityProperty: true })).length;
  return { screens: shown('#roomScreens > canvas'), titles: shown('.altoTitle'), panel: shown('#roomPanel'), button: shown('#roomPanelToggle'), buttons: shown('button'), notice: shown('#roomNotice'), leaving: shown('#roomLeaving') };
})js";
const std::string AltosOnlyChecks::LISTEN_TO_WHAT_THE_ALTO_GETS = R"js(() => {
  window.interimSent          = [];
  window.sendToTheFocusedAlto = message => window.interimSent.push(message.kind);
})js";
const std::string AltosOnlyChecks::PRESS_THE_MOUSE_ON           = R"js(selector => {
  window.interimSent = [];
  document.querySelector(selector).dispatchEvent(new MouseEvent('mousedown', { bubbles: true, cancelable: true, button: 0, clientX: 3, clientY: 3 }));
})js";
const std::string AltosOnlyChecks::IS_ON                        = "() => document.getElementById('roomPage').classList.contains('altosOnly')";

AltosOnlyChecks::AltosOnlyChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void AltosOnlyChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testLeavesNothingOnThePageButTheAltos(report); });
  checks.add([this](Report& report) { testSaysHowToLeaveAndHidesThatToo(report); });
  checks.add([this](Report& report) { testGivesTheAltosTheRoomOfTheButton(report); });
  checks.add([this](Report& report) { testTheMouseHeldOnTheBackgroundLeavesItAndTheAltoGetsNothing(report); });
  checks.add([this](Report& report) { testTheMouseHeldOnAnAltoIsForTheAlto(report); });
  checks.add([this](Report& report) { testAFingerHeldAnywhereLeavesItAndAMovingOneDoesNot(report); });
  checks.add([this](Report& report) { testCommandReturnEntersAndLeavesIt(report); });
}

std::unique_ptr<Room> AltosOnlyChecks::roomOfTwo(const Device& device) const {
  auto room = std::make_unique<Room>(_tests, "?room=rooms/two.json", App::withoutPROMs({ { "**/rooms/two.json", Route::fulfill(200, "application/json", TWO_ALTOS) } }), App::InitScripts{}, device);
  room->statusOnceSettled();
  return room;
}

void AltosOnlyChecks::enter(const Room& room) const {
  if (!room.page().evaluate("() => document.getElementById('roomPanel').checkVisibility()").asBoolean()) {
    room.page().click("#roomPanelToggle");
  }
  room.page().click("#roomAppearance summary");
  room.page().click("#roomAltosOnly");
}

void AltosOnlyChecks::testLeavesNothingOnThePageButTheAltos(Report& report) const {
  for (const Device& device : { Room::WINDOW, Device::window(1280, 800), Device::IPHONE_15_PORTRAIT }) {
    const auto room = roomOfTwo(device);
    enter(*room);
    room->page().waitForTimeout(HOLD_MILLIS);
    const JSON shown = room->page().evaluate(SHOWN);
    report.check("room: on the " + device.name() + " Altos only, in Appearance, leaves nothing on the page but the Altos: no title, panel, button nor notice",
                 shown == JSON::object({ { "screens", 2 }, { "titles", 0 }, { "panel", 0 }, { "button", 0 }, { "buttons", 0 }, { "notice", 0 }, { "leaving", 0 } }), shown.stringify());
    room->checkNoPageErrors(report);
  }
}

void AltosOnlyChecks::testSaysHowToLeaveAndHidesThatToo(Report& report) const {
  const auto room = roomOfTwo();
  enter(*room);
  const JSON told = room->page().evaluate("() => ({ shown: document.getElementById('roomLeaving').checkVisibility(), text: document.getElementById('roomLeaving').textContent })");
  report.check("room: Altos only says for a moment how to leave it", told == JSON::object({ { "shown", true }, { "text", "To leave, hold still on the background for two seconds" } }), told.stringify());
  room->checkNoPageErrors(report);
}

void AltosOnlyChecks::testGivesTheAltosTheRoomOfTheButton(Report& report) const {
  const Room room(_tests, "?room=rooms/one.json", App::withoutPROMs({ { "**/rooms/one.json", Route::fulfill(200, "application/json", R"json({"name":"One","machines":[{"label":"101 Alto II XM","drive0":null}]})json") } }), App::InitScripts{}, Device::window(834, 1194));
  room.statusOnceSettled();
  const JSON before = room.screenBoxes();
  enter(room);
  room.page().waitForTimeout(MOVE_MILLIS);
  const JSON alone = room.screenBoxes();
  room.page().evaluate(PRESS_THE_MOUSE_ON, "#roomScreens");
  room.page().waitForTimeout(HOLD_MILLIS + MOVE_MILLIS);
  const JSON after = room.screenBoxes();
  report.check("room: in Altos only the Alto takes the room of the button too, and gives it back on leaving",
               alone[0]["width"].asNumber() > before[0]["width"].asNumber() && after == before, JSON::array({ before, alone, after }).stringify());
  room.checkNoPageErrors(report);
}

void AltosOnlyChecks::testTheMouseHeldOnTheBackgroundLeavesItAndTheAltoGetsNothing(Report& report) const {
  const auto room = roomOfTwo();
  enter(*room);
  room->page().evaluate(LISTEN_TO_WHAT_THE_ALTO_GETS);
  room->page().evaluate(PRESS_THE_MOUSE_ON, "#roomScreens");
  const JSON sent = room->page().evaluate("() => window.interimSent");
  room->page().waitForTimeout(HOLD_MILLIS);
  const JSON on = room->page().evaluate(IS_ON);
  report.check("room: a mouse button held on the background leaves Altos only after two seconds, and no Alto gets it", sent == JSON::array({}) && on == JSON(false), JSON::array({ sent, on }).stringify());
  const JSON shown = room->page().evaluate(SHOWN);
  report.check("room: leaving Altos only brings back the titles and the button, with the panel closed", shown["titles"] == JSON(2) && shown["button"] == JSON(1) && shown["panel"] == JSON(0), shown.stringify());
  room->checkNoPageErrors(report);
}

void AltosOnlyChecks::testTheMouseHeldOnAnAltoIsForTheAlto(Report& report) const {
  const auto room = roomOfTwo();
  enter(*room);
  room->page().evaluate(LISTEN_TO_WHAT_THE_ALTO_GETS);
  room->page().evaluate(PRESS_THE_MOUSE_ON, "#altoScreen0");
  const JSON sent = room->page().evaluate("() => window.interimSent");
  room->page().waitForTimeout(HOLD_MILLIS);
  const JSON on = room->page().evaluate(IS_ON);
  report.check("room: a mouse button held on an Alto goes to the Alto and does not leave Altos only", sent == JSON::array({ "mouseDown" }) && on == JSON(true), JSON::array({ sent, on }).stringify());
  room->checkNoPageErrors(report);
}

void AltosOnlyChecks::testAFingerHeldAnywhereLeavesItAndAMovingOneDoesNot(Report& report) const {
  const auto        room = roomOfTwo(Device::IPHONE_15_PORTRAIT);
  const TouchScreen touch(room->page());
  enter(*room);
  const TouchScreen::Finger finger = TouchScreen::middleOf(room->screenBoxes()[0], 1);
  touch.start({ finger });
  touch.move({ { finger.x + 30, finger.y, finger.id } });
  room->page().waitForTimeout(HOLD_MILLIS);
  const JSON moved = room->page().evaluate(IS_ON);
  touch.end();
  touch.start({ finger });
  room->page().waitForTimeout(HOLD_MILLIS);
  const JSON held = room->page().evaluate(IS_ON);
  touch.end();
  report.check("room: a finger held still two seconds, on an Alto too, leaves Altos only, and one that moves does not", moved == JSON(true) && held == JSON(false), JSON::array({ moved, held }).stringify());
  room->checkNoPageErrors(report);
}

void AltosOnlyChecks::testCommandReturnEntersAndLeavesIt(Report& report) const {
  const std::string press = "() => { document.body.dispatchEvent(new KeyboardEvent('keydown', { bubbles: true, cancelable: true, key: 'Enter', code: 'Enter', metaKey: true })); return document.getElementById('roomPage').classList.contains('altosOnly'); }";
  const auto        room  = roomOfTwo();
  const JSON        on    = room->page().evaluate(press);
  const JSON        off   = room->page().evaluate(press);
  report.check("room: Command with Return enters Altos only, and leaves it", on == JSON(true) && off == JSON(false), JSON::array({ on, off }).stringify());
  room->checkNoPageErrors(report);
}
