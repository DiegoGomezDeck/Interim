#include "PressedButtonChecks.hpp"

#include "App.hpp"
#include "Route.hpp"
#include "TouchScreen.hpp"

#include <algorithm>


const std::string PressedButtonChecks::TWO_ALTOS                = R"json({"name":"Two","description":"A letter","entry":"laurel","machines":[
  {"label":"101: Alan","drive0":null,"power":"button","commands":[{"label":"Sign in","text":"Login"}]},
  {"label":"102: Adele","drive0":null}]})json";
const std::string PressedButtonChecks::RECORD_THE_PRESSED_LOOKS = R"js(() => {
  window.interimLooks = [];
  const began           = new Map();
  const { add, remove } = DOMTokenList.prototype;
  DOMTokenList.prototype.add = function(...names) {
    if (names.includes('pressed') && !began.has(this)) {
      began.set(this, performance.now());
    }
    add.apply(this, names);
  };
  DOMTokenList.prototype.remove = function(...names) {
    remove.apply(this, names);
    if (names.includes('pressed') && began.has(this)) {
      window.interimLooks.push({ classes: this.value, millis: performance.now() - began.get(this) });
      began.delete(this);
    }
  };
})js";
const std::string PressedButtonChecks::LOOKS_THAT_ENDED         = "() => window.interimLooks.length > 0 ? window.interimLooks : null";
const std::string PressedButtonChecks::HOLD_THE_TIMERS          = R"js(() => {
  const waiting = new Map();
  let   last    = 0;
  window.setTimeout           = change => { waiting.set(++last, change); return last; };
  window.clearTimeout         = timer => waiting.delete(timer);
  window.interimEndTheTimers = () => Array.from(waiting.values()).forEach(change => change());
  window.interimScrolls       = 0;
  document.addEventListener('pointercancel', () => { window.interimScrolls++; });
})js";
const std::string PressedButtonChecks::ENABLE_EVERY_BUTTON      = "() => document.querySelectorAll('button:disabled').forEach(button => { button.disabled = false; })";
const std::string PressedButtonChecks::BUTTONS_THAT_LOOK_THE_SAME_WHILE_HELD = R"js(() => {
  const BUTTONS = 'button, .button, .story, summary, .cards > li, .look label, .encyclopedia a.demo';
  const lookOf  = button => [null, '::before'].map(part => {
    const style = getComputedStyle(button, part);
    return [style.content, style.backgroundColor, style.boxShadow, style.color].join(' ');
  }).join(' ');
  const say     = (button, type) => button.dispatchEvent(new PointerEvent(type, { bubbles: true, pointerId: 1, pointerType: 'mouse', button: 0 }));
  const nameOf  = button => (button.id || button.className || button.tagName) + ': ' + (button.getAttribute('aria-label') || button.title || button.textContent).trim().substring(0, 20);
  const buttons = Array.from(document.querySelectorAll(BUTTONS));
  const same    = buttons.filter(button => {
    const idle = lookOf(button);
    say(button, 'pointerdown');
    const held = lookOf(button);
    say(button, 'pointerup');
    return held === idle;
  });
  return { buttons: buttons.length, same: same.map(nameOf) };
})js";
const std::string PressedButtonChecks::LOOKS_PRESSED            = "selector => document.querySelector(selector).classList.contains('pressed')";

PressedButtonChecks::PressedButtonChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void PressedButtonChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testEveryButtonOfTheLobbyLooksPressedWhileHeld(report); });
  checks.add([this](Report& report) { testEveryButtonOfARoomLooksPressedWhileHeld(report); });
  checks.add([this](Report& report) { testTheButtonsOfTheEncyclopediaLookPressedWhileHeld(report); });
  checks.add([this](Report& report) { testAQuickClickActsAtOnceAndLooksPressedLongEnoughToBeSeen(report); });
  checks.add([this](Report& report) { testAButtonPressedWithTheKeyboardLooksPressed(report); });
  checks.add([this](Report& report) { testAQuickTapOnAMouseButtonLooksHeldLongEnoughToBeSeen(report); });
  checks.add([this](Report& report) { testAFingerThatScrollsTheLobbyPressesNoCard(report); });
  checks.add([this](Report& report) { testADisabledButtonDoesNotLookPressed(report); });
}

std::unique_ptr<Page> PressedButtonChecks::openLobby(const Device& device) const {
  auto page = _tests.newPage(device);
  page->addInitScript(RECORD_THE_PRESSED_LOOKS);
  page->goTo("/app/");
  page->waitForFunction("() => document.querySelector('.cards .story') !== null");
  return page;
}

std::unique_ptr<Room> PressedButtonChecks::openRoom(const Device& device) const {
  auto room = std::make_unique<Room>(_tests, "?room=rooms/pressed.json", App::withoutPROMs({ { "**/rooms/pressed.json", Route::fulfill(200, "application/json", TWO_ALTOS) } }),
                                     App::InitScripts{ { RECORD_THE_PRESSED_LOOKS, JSON() } }, device);
  room->statusOnceSettled();
  return room;
}

JSON PressedButtonChecks::theLookThatEnded(const Page& page) {
  page.waitedForFunction(LOOKS_THAT_ENDED, JSON(), 2000);
  return page.evaluate("() => window.interimLooks");
}

bool PressedButtonChecks::lastedAsAQuickTap(const JSON& looks) {
  return looks.size() == 1 && looks[0]["millis"].asNumber() >= SHORTEST_LOOK_MILLIS && looks[0]["millis"].asNumber() <= LONGEST_LOOK_MILLIS;
}

void PressedButtonChecks::checkEveryButton(Report& report, const std::string& place, const Page& page) {
  const JSON shown = page.evaluate(BUTTONS_THAT_LOOK_THE_SAME_WHILE_HELD);
  report.check("app: every button of " + place + " looks pressed while it is held", shown["buttons"].asNumber() > 0 && shown["same"].size() == 0, shown.stringify());
}

void PressedButtonChecks::testEveryButtonOfTheLobbyLooksPressedWhileHeld(Report& report) const {
  checkEveryButton(report, "the lobby", *openLobby(Device::window(1280, 800)));
}

void PressedButtonChecks::testEveryButtonOfARoomLooksPressedWhileHeld(Report& report) const {
  const auto room = openRoom();
  room->page().evaluate(ENABLE_EVERY_BUTTON);
  checkEveryButton(report, "a room", room->page());
}

void PressedButtonChecks::testTheButtonsOfTheEncyclopediaLookPressedWhileHeld(Report& report) const {
  const auto page = _tests.newPage(Device::window(1280, 800));
  page->goTo("/app/encyclopedia.html?entry=pygmalion");
  page->waitForFunction("() => document.querySelector('.tryIt') !== null");
  checkEveryButton(report, "an entry of the Encyclopedia", *page);
}

void PressedButtonChecks::testAQuickClickActsAtOnceAndLooksPressedLongEnoughToBeSeen(Report& report) const {
  const auto page = openLobby(Device::window(1280, 800));
  page->evaluate(R"js(() => document.getElementById('openHelp').addEventListener('click', event => {
    window.interimAct = { shown: !document.getElementById('lobbyHelp').hidden, pressed: event.currentTarget.classList.contains('pressed') };
  }))js");
  page->click("#openHelp");
  const JSON act   = page->evaluate("() => window.interimAct");
  const JSON looks = theLookThatEnded(*page);
  report.check("app: a quick click acts at once, while its button looks pressed", act.stringify() == R"json({"shown":true,"pressed":true})json", act.stringify());
  report.check("app: the button of a quick click looks pressed for 200 ms, which a video shows, and then no more", lastedAsAQuickTap(looks), looks.stringify());
}

void PressedButtonChecks::testAButtonPressedWithTheKeyboardLooksPressed(Report& report) const {
  const auto page = openLobby(Device::window(1280, 800));
  page->evaluate("() => document.getElementById('openHelp').focus()");
  page->keyDown("Enter");
  page->keyUp("Enter");
  const JSON looks = theLookThatEnded(*page);
  report.check("app: a button pressed with the keyboard looks pressed as long as with a quick click", lastedAsAQuickTap(looks), looks.stringify());
}

void PressedButtonChecks::testAQuickTapOnAMouseButtonLooksHeldLongEnoughToBeSeen(Report& report) const {
  const auto        room = openRoom(Device::IPHONE_15_PORTRAIT);
  const TouchScreen touch(room->page());
  room->page().evaluate("() => enableMouseButtons(true)");
  touch.tap(TouchScreen::middleOf(room->page().boundingBox(".mouseButtons .red")));
  const JSON pressed = room->page().evaluate("() => getComputedStyle(document.querySelector('.mouseButtons .red')).backgroundColor");
  const JSON looks   = theLookThatEnded(room->page());
  report.check("room: a quick tap on RED fills it with its colour for as long as any other button", pressed == JSON("rgb(255, 69, 58)") && lastedAsAQuickTap(looks), JSON::object({ { "pressed", pressed }, { "looks", looks } }).stringify());
}

void PressedButtonChecks::testAFingerThatScrollsTheLobbyPressesNoCard(Report& report) const {
  const auto                page = openLobby(Device::IPHONE_15_PORTRAIT);
  const TouchScreen         touch(*page);
  const TouchScreen::Finger finger = TouchScreen::middleOf(page->boundingBox(".cards > li"));
  page->evaluate("() => { window.interimLooks = []; }");
  page->evaluate(HOLD_THE_TIMERS);
  touch.start({ finger });
  touch.move({ { finger.x, finger.y - 60, finger.id } });
  touch.end();
  page->waitForFunction("() => window.interimScrolls === 1");
  const JSON shown = page->evaluate("() => { window.interimEndTheTimers(); return { looks: window.interimLooks, pressed: document.querySelectorAll('.cards > li.pressed').length }; }");
  report.check("app: a finger that scrolls the lobby does not make the card under it look pressed", shown.stringify() == R"json({"looks":[],"pressed":0})json", shown.stringify());
}

void PressedButtonChecks::testADisabledButtonDoesNotLookPressed(Report& report) const {
  const auto room = openRoom();
  const JSON box = room->page().boundingBox("#roomSave");
  room->page().evaluate("() => { window.interimLooks = []; }");
  room->page().mouseClick(box["x"].asNumber() + box["width"].asNumber() / 2, box["y"].asNumber() + box["height"].asNumber() / 2);
  const JSON pressed = room->page().evaluate(LOOKS_PRESSED, "#roomSave");
  report.check("room: a disabled button does not look pressed", pressed == JSON(false), pressed.stringify());
}
