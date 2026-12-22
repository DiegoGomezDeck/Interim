#include "TouchChecks.hpp"

#include "TouchScreen.hpp"

#include <algorithm>
#include <cmath>


const Device      TouchChecks::IPAD_LANDSCAPE      = Device("iPad landscape", 1180, 746, 2, true);
const std::string TouchChecks::TOUCH_HELP_LINES    = R"json(["Drag a finger on the screen, anywhere, to move the cursor, as on a trackpad.","Tap: RED","Buttons RED, YELLOW and BLUE: hold one while another finger drags, to select or to choose in a menu"])json";
const std::string TouchChecks::SHOWN_MOUSE_BUTTONS = R"js(() => Array.from(document.querySelectorAll('.mouseButtons button')).filter(button => button.checkVisibility()).map(button => {
  const box = button.getBoundingClientRect();
  return { title: button.textContent, x: box.x, y: box.y, width: box.width, height: box.height, disabled: button.disabled };
}))js";
const std::string TouchChecks::RECORD_MOUSE_BUTTONS_OF_THE_ALTO = R"js(() => {
  window.interimMouseButtons = [];
  Module.pressMouseButton    = button => window.interimMouseButtons.push(button + ' down');
  Module.releaseMouseButton  = button => window.interimMouseButtons.push(button + ' up');
})js";
const std::string TouchChecks::RECORD_TOUCHES_SENT_TO_THE_ALTOS = R"js(() => {
  window.interimTouches = [];
  const post = Worker.prototype.postMessage;
  Worker.prototype.postMessage = function(message, ...transfer) {
    if (message.kind.startsWith('touch') || message.kind.startsWith('mouse')) {
      window.interimTouches.push(message.kind + (message.button === undefined ? '' : ' ' + message.button));
    }
    return post.call(this, message, ...transfer);
  };
})js";
const std::string TouchChecks::INK_CORNER = R"js(([id, top, bottom]) => {
  const data = document.getElementById(id).getContext('2d').getImageData(0, top, 606, bottom - top).data;
  const ink  = [];
  for (let point = 0; point < data.length / 4; point++) {
    if (data[4 * point] === 0) {
      ink.push({ x: point % 606, y: top + Math.floor(point / 606) });
    }
  }
  return ink.length === 0 ? null : { left: Math.min(...ink.map(point => point.x)), top: Math.min(...ink.map(point => point.y)) };
})js";

TouchChecks::TouchChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void TouchChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testAppShowsATouchScreenHowAFingerIsTheMouse(report); });
  checks.add([this](Report& report) { testAppTakesAFingerAsATrackpad(report); });
  checks.add([this](Report& report) { testAppShowsTheMouseButtonsOnATouchScreen(report); });
  checks.add([this](Report& report) { testAppShowsNoMouseButtonsOnTheDesktop(report); });
  checks.add([this](Report& report) { testAppHoldsAMouseButtonWhileAnotherFingerDrags(report); });
  checks.add([this](Report& report) { testRoomPageTakesAFingerAsATrackpad(report); });
  checks.add([this](Report& report) { testRoomPageGoesAStopWithEachPinch(report); });
}

App TouchChecks::openAppWithoutPROMs(const Device& device) const {
  return App(_tests, App::XMSMALL_RUN, App::withoutPROMs(), {}, device);
}

JSON TouchChecks::shownMouseButtons(const Page& page) {
  return page.evaluate(SHOWN_MOUSE_BUTTONS);
}

bool TouchChecks::areInReach(const JSON& buttons, const JSON& screen, const Device& device) {
  const std::vector<JSON>& all    = buttons.items();
  const double             left   = screen["x"].asNumber();
  const double             top    = screen["y"].asNumber();
  const double             right  = left + screen["width"].asNumber();
  const double             bottom = top + screen["height"].asNumber();
  return all.size() == 3 && all[0]["title"] == JSON("RED") && all[1]["title"] == JSON("YELLOW") && all[2]["title"] == JSON("BLUE") &&
         std::all_of(all.begin(), all.end(), [&](const JSON& button) {
           const double x      = button["x"].asNumber();
           const double y      = button["y"].asNumber();
           const double width  = button["width"].asNumber();
           const double height = button["height"].asNumber();
           return std::min(width, height) >= Device::TAP_TARGET_PIXELS && x >= 0 && x + width <= device.width() && y + height - top <= device.height() && (y >= bottom || x >= right);
         });
}

bool TouchChecks::areInViewWithNoScrolling(const JSON& buttons, const Device& device) {
  const std::vector<JSON>& all = buttons.items();
  return std::all_of(all.begin(), all.end(), [&device](const JSON& button) { return button["y"].asNumber() + button["height"].asNumber() <= device.height(); });
}

bool TouchChecks::areAll(bool disabled, const JSON& buttons) {
  const std::vector<JSON>& all = buttons.items();
  return std::all_of(all.begin(), all.end(), [disabled](const JSON& button) { return button["disabled"].asBoolean() == disabled; });
}

JSON TouchChecks::inkCorner(const Page& page, const std::string& screen) {
  return page.evaluate(INK_CORNER, JSON::array({ screen, App::ABOVE_PROMPT.top, App::ABOVE_PROMPT.bottom }));
}

int TouchChecks::draggedTo(const JSON& screen, int stepPixels) {
  return static_cast<int>(std::lround((DRAG_STEPS - 1) * stepPixels * 606 / screen["width"].asNumber()));
}

int TouchChecks::dragStepAboveThePrompt(const JSON& screen) {
  const int placeAboveThePrompt = (App::ABOVE_PROMPT.top + App::ABOVE_PROMPT.bottom) / 2;
  return static_cast<int>(std::lround(placeAboveThePrompt * screen["width"].asNumber() / 606 / (DRAG_STEPS - 1)));
}

bool TouchChecks::isCursorAt(const JSON& ink, int place) {
  return !ink.isNull() && std::abs(ink["left"].asNumber() - place) <= DRAG_ERROR_POINTS && std::abs(ink["top"].asNumber() - place) <= DRAG_ERROR_POINTS;
}

void TouchChecks::waitForTheRoomLaidOutWithItsSpeed(const Room& room) {
  room.page().waitedForFunction("() => document.querySelector('#altoCard' + Module.roomFocused() + ' .speed').textContent !== ''", JSON(), App::SPEED_TIMEOUT_MILLIS);
  room.page().evaluate("() => new Promise(resolve => requestAnimationFrame(() => requestAnimationFrame(() => resolve(null))))");
}

void TouchChecks::testAppShowsATouchScreenHowAFingerIsTheMouse(Report& report) const {
  const App app = openAppWithoutPROMs(Device::IPHONE_15_PORTRAIT);
  app.statusOnceSettled();
  const JSON help = app.shownMouseHelp();
  report.check("app: on a touch screen the mouse help says how a finger is the mouse, and nothing of a mouse to capture", help.stringify() == TOUCH_HELP_LINES, help.stringify());
  app.checkNoPageErrors(report);
}

void TouchChecks::testAppShowsTheMouseButtonsOnATouchScreen(Report& report) const {
  std::vector<Device> devices = Device::PHONES;
  devices.push_back(IPAD_LANDSCAPE);
  for (const Device& device : devices) {
    const App app = openAppWithoutPROMs(device);
    app.statusOnceSettled();
    const bool isPortrait = device.height() > device.width();
    const JSON buttons    = shownMouseButtons(app.page());
    const JSON screen     = app.page().boundingBox("#altoScreen");
    report.check("app: on an " + device.name() + " window the buttons RED, YELLOW and BLUE show below or beside the Alto screen, at least " + std::to_string(Device::TAP_TARGET_PIXELS) + " px each way, all in one window with it" + (isPortrait ? ", in view with no scrolling" : ""),
                 areInReach(buttons, screen, device) && (!isPortrait || areInViewWithNoScrolling(buttons, device)), JSON::object({ { "buttons", buttons }, { "screen", screen } }).stringify());
    app.checkNoPageErrors(report);
  }
}

void TouchChecks::testAppShowsNoMouseButtonsOnTheDesktop(Report& report) const {
  const App app = openAppWithoutPROMs(Device::DESKTOP_WINDOW);
  app.statusOnceSettled();
  const JSON buttons = shownMouseButtons(app.page());
  report.check("app: a desktop with a mouse shows no mouse buttons on the page", buttons.size() == 0, buttons.stringify());
  app.checkNoPageErrors(report);
}

void TouchChecks::testAppHoldsAMouseButtonWhileAnotherFingerDrags(Report& report) const {
  const App app = openAppWithoutPROMs(Device::IPHONE_15_PORTRAIT);
  app.statusOnceSettled();
  app.page().evaluate(RECORD_MOUSE_BUTTONS_OF_THE_ALTO);
  const TouchScreen         touch(app.page());
  const JSON                buttons  = shownMouseButtons(app.page());
  const TouchScreen::Finger dragging = TouchScreen::middleOf(app.page().boundingBox("#altoScreen"), 2);
  const auto                recorded = [&app]() { return app.page().evaluate("() => window.interimMouseButtons.join(', ')"); };
  JSON                      held     = JSON::array({});
  for (const JSON& button : buttons.items()) {
    const TouchScreen::Finger holding = TouchScreen::middleOf(button, 1);
    touch.start({ holding });
    touch.start({ holding, dragging });
    touch.move({ holding, { dragging.x + 40, dragging.y, dragging.id } });
    touch.move({ holding });
    held.add(recorded());
    touch.end();
  }
  const JSON all = recorded();
  report.check("app: on a phone each of the buttons RED, YELLOW and BLUE holds its mouse button from the touch until the finger lifts, while another finger drags on the screen",
               held.stringify() == R"json(["0 down","0 down, 0 up, 1 down","0 down, 0 up, 1 down, 1 up, 2 down"])json" && all == JSON("0 down, 0 up, 1 down, 1 up, 2 down, 2 up"), JSON::object({ { "held", held }, { "all", all } }).stringify());
  app.checkNoPageErrors(report);
}

void TouchChecks::testAppTakesAFingerAsATrackpad(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "a finger dragged on the screen moves the Alto cursor")) {
    return;
  }
  const App app(_tests, App::XMSMALL_RUN, {}, {}, Device::IPHONE_15_PORTRAIT);
  app.page().evaluate(App::RECORD_POINTER_LOCK_REQUESTS);
  app.runsPastTheExecutive();
  const TouchScreen         touch(app.page());
  const JSON                screen = app.page().boundingBox("#altoScreen");
  const TouchScreen::Finger finger = { screen["x"].asNumber() + DRAG_START_PIXELS, screen["y"].asNumber() + DRAG_START_PIXELS };
  const JSON                before = inkCorner(app.page(), "altoScreen");
  touch.drag(finger, DRAG_STEP_PIXELS, DRAG_STEPS);
  app.page().waitForTimeout(CURSOR_MOVE_MILLIS);
  const JSON after = inkCorner(app.page(), "altoScreen");
  const int  place = draggedTo(screen, DRAG_STEP_PIXELS);
  report.check("app: on a phone a finger dragged over the Alto screen moves the cursor from where it was, not to the finger, as far over the screen as the finger goes",
               before.isNull() && isCursorAt(after, place), JSON::object({ { "before", before }, { "after", after }, { "place", place } }).stringify());
  app.page().evaluate("() => document.activeElement.blur()");
  touch.tap(finger);
  app.page().waitForTimeout(CURSOR_MOVE_MILLIS);
  const JSON cursor = inkCorner(app.page(), "altoScreen");
  const JSON locks  = app.page().evaluate("() => window.interimPointerLockRequests");
  const JSON page   = app.scrolledAndFocused();
  report.check("app: on a phone neither the drag scrolls the page nor the tap locks the pointer or moves the cursor, and the Alto takes the keyboard",
               isCursorAt(cursor, place) && locks.size() == 0 && page.stringify() == R"json({"scrollY":0,"focused":"altoScreen"})json", JSON::object({ { "cursor", cursor }, { "locks", locks }, { "page", page } }).stringify());
  app.checkNoPageErrors(report);
}

void TouchChecks::testRoomPageTakesAFingerAsATrackpad(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "a finger moves the cursor of the focused Alto")) {
    return;
  }
  const Device& phone = Device::IPHONE_15_PORTRAIT;
  const Room    room(_tests, Room::MUSIC_XMSMALL_ROOM, {}, { { App::RECORD_POINTER_LOCK_REQUESTS, JSON() }, { RECORD_TOUCHES_SENT_TO_THE_ALTOS, JSON() } }, phone);
  const Page&   page = room.page();
  room.statusOnceSettled();
  page.waitedForFunction("cycles => Module.roomCycles(1) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const TouchScreen touch(page);
  const JSON        overviewButtons = shownMouseButtons(page);
  touch.tap(TouchScreen::middleOf(room.screenBoxes()[1]));
  page.waitedForFunction("() => Module.roomFocused() === 1", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON focused = page.evaluate("() => ({ focused: Module.roomFocused(), touches: window.interimTouches.slice() })");
  report.check("room: on a phone the tap that focuses an Alto of the overview only focuses it: it does not click on the Alto", focused["focused"] == JSON(1) && focused["touches"].size() == 0, focused.stringify());
  waitForTheRoomLaidOutWithItsSpeed(room);
  const JSON buttons = shownMouseButtons(page);
  const JSON boxes   = room.screenBoxes();
  const JSON screen  = boxes[1];
  report.check("room: on a phone the buttons RED, YELLOW and BLUE show below the Altos, in view, disabled in the overview and enabled once an Alto is focused",
               areInReach(buttons, screen, phone) && areInViewWithNoScrolling(buttons, phone) && overviewButtons.size() == 3 && areAll(true, overviewButtons) && areAll(false, buttons), JSON::object({ { "overviewButtons", overviewButtons }, { "buttons", buttons } }).stringify());
  const int  step   = dragStepAboveThePrompt(screen);
  const JSON before = inkCorner(page, Room::screenOf(1));
  touch.drag(TouchScreen::middleOf(screen), step, DRAG_STEPS);
  touch.tap(TouchScreen::middleOf(screen));
  page.waitForTimeout(CURSOR_MOVE_MILLIS);
  const JSON after = inkCorner(page, Room::screenOf(1));
  const int  place = draggedTo(screen, step);
  report.check("room: on a phone a finger dragged over the focused Alto moves its cursor as far over the screen as the finger goes", before.isNull() && isCursorAt(after, place), JSON::object({ { "before", before }, { "after", after }, { "place", place } }).stringify());
  const JSON tapped = page.evaluate("() => ({ touches: window.interimTouches.slice(-2), locks: window.interimPointerLockRequests, keyboard: document.activeElement.id })");
  report.check("room: on a phone a tap on the focused Alto goes to it, which takes the keyboard, and does not lock the pointer", tapped.stringify() == R"json({"touches":["touchBegan","touchEnded"],"locks":[],"keyboard":"roomScreens"})json", tapped.stringify());
  for (const JSON& button : buttons.items()) {
    touch.tap(TouchScreen::middleOf(button));
  }
  const JSON pressed = page.evaluate("() => window.interimTouches.slice(-6)");
  report.check("room: on a phone the buttons RED, YELLOW and BLUE press and release those of the focused Alto",
               pressed.stringify() == R"json(["mouseDown 0","mouseUp 0","mouseDown 1","mouseUp 1","mouseDown 2","mouseUp 2"])json", pressed.stringify());
  touch.tap(TouchScreen::middleOf(boxes[0]));
  const bool moved = page.waitedForFunction("() => Module.roomFocused() === 0", JSON(), App::STATUS_TIMEOUT_MILLIS);
  report.check("room: on a phone a tap on the thumbnail of the other Alto moves the focus to it", moved, moved ? "true" : "false");
  room.checkNoPageErrors(report);
}

void TouchChecks::testRoomPageGoesAStopWithEachPinch(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "a pinch of two fingers goes one stop")) {
    return;
  }
  const Room        room(_tests, Room::MUSIC_XMSMALL_ROOM, {}, { { RECORD_TOUCHES_SENT_TO_THE_ALTOS, JSON() } }, Device::IPHONE_15_PORTRAIT);
  const TouchScreen touch(room.page());
  room.statusOnceSettled();
  const auto shown = [&room]() { return room.page().evaluate("() => ({ focused: Module.roomFocused(), alone: Module.roomPlacement().alone, touches: window.interimTouches.slice(), scale: visualViewport.scale, width: document.getElementById('altoScreen1').getBoundingClientRect().width })"); };
  const auto pinch = [&](int from, int to) {
    const TouchScreen::Finger middle = TouchScreen::middleOf(room.screenBoxes()[1]);
    const auto                apart  = [&middle](int distance) { return std::vector<TouchScreen::Finger>({ { middle.x - distance, middle.y, 1 }, { middle.x + distance, middle.y, 2 } }); };
    touch.start({ apart(from)[0] });
    touch.start(apart(from));
    touch.move(apart((from + to) / 2));
    touch.move(apart(to));
    touch.end();
    return shown();
  };
  const JSON focused = pinch(20, 60);
  const JSON filling = pinch(20, 60);
  const JSON alone   = pinch(20, 60);
  const JSON back    = pinch(60, 20);
  const JSON all     = JSON::array({ focused, filling, alone, back });
  report.check("room: on a phone two fingers that spread over an Alto of the overview focus it at whole pixels, spreading again fills the free space and then leaves it alone, and together bring the room back; the page does not zoom",
               focused["focused"] == JSON(1) && filling["width"].asNumber() > focused["width"].asNumber() && filling["alone"] == JSON(false) && alone["alone"] == JSON(true) && back["alone"] == JSON(false) && back["width"] == filling["width"] && back["scale"] == JSON(1), all.stringify());
  const auto& touches = back["touches"].items();
  report.check("room: the fingers of a pinch leave the Alto: what it saw begin is cancelled, and it sees no move nor end",
               std::none_of(touches.begin(), touches.end(), [](const JSON& kind) { return kind == JSON("touchMoved") || kind == JSON("touchEnded"); }), back["touches"].stringify());
  room.checkNoPageErrors(report);
}
