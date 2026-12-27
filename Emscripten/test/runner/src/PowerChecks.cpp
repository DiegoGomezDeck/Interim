#include "PowerChecks.hpp"

#include "Route.hpp"

#include <cmath>


const std::string PowerChecks::THREE_POWERS                   = R"json({"name":"Three powers","machines":[
  {"label":"Alan","hostAddress":"101","drive0":"contralto2/Disks/xmsmall.dsk","commands":[{"label":"List the files","text":"?"}]},
  {"label":"Adele","hostAddress":"102","drive0":"contralto2/Disks/xmsmall.dsk","power":"button"},
  {"label":"Alone","drive0":"contralto2/Disks/xmsmall.dsk","power":"auto"}]})json";
const std::string PowerChecks::NO_PACKS                       = R"json({"name":"No packs","machines":[
  {"label":"Alan","drive0":null},{"label":"Adele","drive0":null,"power":"button"},{"label":"Alone","drive0":null,"power":"auto"}]})json";
const std::string PowerChecks::POWER_OF                       = R"js(machine => {
  const boxOf    = element => { const box = element.getBoundingClientRect(); return { x: box.x, y: box.y, width: box.width, height: box.height }; };
  const buttonOf = button => button === null || !button.checkVisibility({ visibilityProperty: true }) ? null : { text: button.textContent, name: button.getAttribute('aria-label') || button.textContent, enabled: !button.disabled, box: boxOf(button) };
  const canvas   = document.getElementById('altoScreen' + machine);
  const off      = document.getElementById('altoOff' + machine);
  const card     = document.getElementById('altoCard' + machine);
  const wasShown = !card.hidden;
  card.hidden    = false;
  const inCard   = buttonOf(card.querySelector('.power'));
  const name     = boxOf(card.querySelector('h2'));
  const close    = boxOf(card.querySelector('.close'));
  card.hidden    = !wasShown;
  const isOff    = off !== null && off.checkVisibility({ visibilityProperty: true });
  return {
    off:      isOff,
    card:     inCard,
    name:     name,
    close:    close,
    onScreen: isOff ? buttonOf(off.querySelector('button')) : null,
    black:    isOff && getComputedStyle(off).backgroundColor === 'rgb(0, 0, 0)',
    place:    isOff ? boxOf(off) : null,
    screen:   boxOf(canvas),
    splash:   canvas.classList.contains('splash'),
    speed:    card.querySelector('.speed').textContent,
    figure:   document.querySelector('#altoTitle' + machine + ' .figure').textContent,
    bars:     document.querySelectorAll('#altoTitle' + machine + ' .bars > *').length
  };
})js";
const std::string PowerChecks::RECORD_MESSAGES_TO_THE_WORKERS = R"js(() => {
  window.interimMessages = [];
  const NativeWorker = window.Worker;
  window.Worker = class extends NativeWorker {
    postMessage(message, ...transfer) {
      if (message && !['start', 'frame'].includes(message.kind)) {
        window.interimMessages.push(message.kind);
      }
      return super.postMessage(message, ...transfer);
    }
  };
})js";
const std::string PowerChecks::MESSAGES                       = "() => ({ messages: window.interimMessages, locks: window.interimPointerLockRequests, focused: Module.roomFocused(), keyboard: document.activeElement.id })";
const std::string PowerChecks::FORGET_THE_MESSAGES            = "() => { window.interimMessages = []; }";
const std::string PowerChecks::IS_OFF                         = R"js(([machine, isOff]) => {
  const off = document.getElementById('altoOff' + machine);
  return off !== null && off.checkVisibility({ visibilityProperty: true }) === isOff;
})js";
const std::string PowerChecks::QUESTION                       = R"js(() => {
  const question = document.getElementById('powerQuestion');
  return question === null ? null : {
    open:         question.open,
    title:        document.getElementById('powerTitle').textContent,
    warning:      document.getElementById('powerWarning').textContent,
    confirmation: document.getElementById('powerConfirmation').textContent,
    focused:      document.activeElement.id,
    messages:     window.interimMessages.filter(message => message === 'powerOff').length
  };
})js";
const std::string PowerChecks::TYPE_A_LINE                    = R"js(() => {
  const data = new DataTransfer();
  data.setData('text/plain', '?');
  document.getElementById('roomScreens').dispatchEvent(new ClipboardEvent('paste', { clipboardData: data, bubbles: true, cancelable: true }));
})js";
const std::string PowerChecks::ACTIVITY_OF                    = R"js(machine => {
  const activity = document.querySelector('#altoCard' + machine + ' .activity');
  return {
    state:    activity.querySelector('.state').textContent,
    lit:      activity.querySelectorAll('.lit').length,
    shares:   Array.from(activity.querySelectorAll('.share')).filter(share => share.textContent !== '0%').length,
    cycles:   Array.from(activity.querySelectorAll('.task .cycles, .ether')).filter(cycles => cycles.textContent !== '0').length,
    command:  !document.querySelector('#altoCard' + machine + ' button.type').disabled
  };
})js";

PowerChecks::PowerChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void PowerChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testCardHasThePowerButtonOnlyWhereTheRunHasOne(report); });
  checks.add([this](Report& report) { testAltoWithTheButtonWaitsOffForIt(report); });
  checks.add([this](Report& report) { testPowerButtonOnTheScreenOnlyPowersTheAltoOn(report); });
  checks.add([this](Report& report) { testPowerButtonOnTheScreenTakesTheKeyboard(report); });
  checks.add([this](Report& report) { testCardPowersItsAltoOffAndOnWhileTheOthersOnItsCableGoOn(report); });
  checks.add([this](Report& report) { testCardAsksBeforeItPowersItsAltoOff(report); });
  checks.add([this](Report& report) { testAltoThatIsOffTakesNoInput(report); });
  checks.add([this](Report& report) { testPowerTakesAwayTheHaltOfItsAlto(report); });
  checks.add([this](Report& report) { testAltoWithoutAButtonThatASnapshotLeftOffIsPoweredOnFromItsScreen(report); });
  checks.add([this](Report& report) { testPackChangedKeepsThePowerOfTheAltosOnTheCable(report); });
  checks.add([this](Report& report) { testPowerButtonFitsThePhones(report); });
}

std::unique_ptr<Room> PowerChecks::threePowers() const {
  auto room = std::make_unique<Room>(_tests, "?room=rooms/powers.json", App::Routes{ { "**/rooms/powers.json", Route::fulfill(200, "application/json", THREE_POWERS) } },
                                     App::InitScripts{ { RECORD_MESSAGES_TO_THE_WORKERS, JSON() }, { App::RECORD_POINTER_LOCK_REQUESTS, JSON() } });
  room->statusOnceSettled();
  return room;
}

std::unique_ptr<Room> PowerChecks::notStarted(const Device& device) const {
  auto room = std::make_unique<Room>(_tests, "?room=rooms/powers.json", App::withoutPROMs({ { "**/rooms/powers.json", Route::fulfill(200, "application/json", NO_PACKS) } }), App::InitScripts{}, device);
  room->statusOnceSettled();
  return room;
}

bool PowerChecks::skipsWithoutItsPacks(Report& report, const std::string& what) const {
  return App::skipsWithoutXMSMALL(report, _resources, what);
}

std::string PowerChecks::powerButtonInTheCardOf(int machine) {
  return "#altoCard" + std::to_string(machine) + " .power";
}

void PowerChecks::powerOffFromTheCardOf(const Room& room, int machine) {
  room.page().click(powerButtonInTheCardOf(machine));
  room.page().click("#powerConfirmation");
  isOffOnceTold(room, machine, true);
}

std::string PowerChecks::powerButtonOnTheScreenOf(int machine) {
  return "#altoOff" + std::to_string(machine) + " button";
}

JSON PowerChecks::powerOf(const Room& room, int machine) {
  return room.page().evaluate(POWER_OF, machine);
}

bool PowerChecks::isOffOnceTold(const Room& room, int machine, bool isOff) {
  return room.page().waitedForFunction(IS_OFF, JSON::array({ machine, isOff }), App::STATUS_TIMEOUT_MILLIS);
}

void PowerChecks::waitUntilTheyRun(const Room& room, const JSON& machines) {
  room.page().waitForFunction("([machines, cycles]) => machines.every(machine => Module.roomCycles(machine) > cycles)", JSON::array({ machines, RUNNING_CYCLES }), App::EXECUTIVE_TIMEOUT_MILLIS);
}

bool PowerChecks::isBlackWithItsButtonInTheMiddle(const JSON& power) {
  const JSON& place  = power["place"];
  const JSON& button = power["onScreen"]["box"];
  const auto  middle = [](const JSON& box, const std::string& from, const std::string& size) { return box[from].asNumber() + box[size].asNumber() / 2; };
  return power["black"] == JSON(true) && place == power["screen"] && std::abs(middle(place, "x", "width") - middle(button, "x", "width")) <= 1 && std::abs(middle(place, "y", "height") - middle(button, "y", "height")) <= 1 &&
         button["width"].asNumber() <= place["width"].asNumber();
}

void PowerChecks::testCardHasThePowerButtonOnlyWhereTheRunHasOne(Report& report) const {
  const auto  room = notStarted();
  const JSON  alan = powerOf(*room, BY_ITSELF);
  const JSON  adele = powerOf(*room, WITH_BUTTON);
  const JSON  alone = powerOf(*room, NO_BUTTON);
  const JSON& box   = alan["card"]["box"];
  report.check("room: the card of an Alto that starts by itself has Power off, that of one that waits for its button Power on, and that of one with power \"auto\" neither",
               alan["card"]["text"] == JSON("Power off") && adele["card"]["text"] == JSON("Power on") && alone["card"].isNull(), JSON::array({ alan, adele, alone }).stringify());
  report.check("room: the power button of a card is under its name, and Close at the left of the name, away from it",
               box["y"].asNumber() >= alan["name"]["y"].asNumber() + alan["name"]["height"].asNumber() && alan["close"]["x"].asNumber() + alan["close"]["width"].asNumber() <= alan["name"]["x"].asNumber() &&
                 box["y"].asNumber() >= alan["close"]["y"].asNumber() + alan["close"]["height"].asNumber() && box["x"].asNumber() > alan["close"]["x"].asNumber() + alan["close"]["width"].asNumber(), alan.stringify());
  report.check("room: no power button works while its Alto has not started", alan["card"]["enabled"] == JSON(false) && adele["card"]["enabled"] == JSON(false) && adele["onScreen"]["enabled"] == JSON(false), JSON::array({ alan, adele }).stringify());
  room->checkNoPageErrors(report);
}

void PowerChecks::testAltoWithTheButtonWaitsOffForIt(Report& report) const {
  const auto opened = notStarted();
  const JSON adele  = powerOf(*opened, WITH_BUTTON);
  report.check("room: an Alto that waits for its button is black from the opening, not the splash, with Power on in its middle, named with the Alto's name",
               isBlackWithItsButtonInTheMiddle(adele) && adele["onScreen"]["name"] == JSON("Power on Adele"), adele.stringify());
  if (skipsWithoutItsPacks(report, "an Alto that waits for its button runs nothing until it is pressed")) {
    return;
  }
  const auto room = threePowers();
  waitUntilTheyRun(*room, JSON::array({ BY_ITSELF, NO_BUTTON }));
  const JSON waiting = powerOf(*room, WITH_BUTTON);
  const JSON cycles  = room->cycles();
  room->saveThePage(_tests.build().output("room-power-off.png"));
  report.check("room: an Alto that waits for its button runs nothing while the others run", waiting["off"] == JSON(true) && cycles[WITH_BUTTON] == JSON(0), JSON::array({ waiting, cycles }).stringify());
  room->page().click(powerButtonOnTheScreenOf(WITH_BUTTON));
  waitUntilTheyRun(*room, JSON::array({ WITH_BUTTON }));
  const JSON running = powerOf(*room, WITH_BUTTON);
  report.check("room: Power on in the middle of the black screen starts its Alto, and its card says Power off", running["off"] == JSON(false) && running["card"]["text"] == JSON("Power off") && running["splash"] == JSON(false), running.stringify());
  room->checkNoPageErrors(report);
}

void PowerChecks::testPowerButtonOnTheScreenOnlyPowersTheAltoOn(Report& report) const {
  if (skipsWithoutItsPacks(report, "Power on in the middle of a black screen is no click for the Alto")) {
    return;
  }
  const auto room = threePowers();
  room->page().evaluate("() => { Module.focusRoom(1); moveTheRoom(); }");
  room->page().waitForTimeout(500);
  room->page().evaluate(FORGET_THE_MESSAGES);
  const JSON box = powerOf(*room, WITH_BUTTON)["onScreen"]["box"];
  room->clickTheMiddleOf(box);
  isOffOnceTold(*room, WITH_BUTTON, false);
  const JSON told = room->page().evaluate(MESSAGES);
  report.check("room: Power on in the middle of the focused Alto only powers it on: no mouse button nor pointer lock, and the keyboard goes to the Alto",
               told["messages"].stringify() == R"(["powerOn"])" && told["locks"].size() == 0 && told["focused"] == JSON(WITH_BUTTON) && told["keyboard"] == JSON("roomScreens"), told.stringify());
  room->checkNoPageErrors(report);
}

void PowerChecks::testPowerButtonOnTheScreenTakesTheKeyboard(Report& report) const {
  if (skipsWithoutItsPacks(report, "Power on in the middle of a black screen works from the keyboard")) {
    return;
  }
  const auto room = threePowers();
  room->page().evaluate("() => { Module.focusRoom(1); moveTheRoom(); }");
  room->page().focus(powerButtonOnTheScreenOf(WITH_BUTTON));
  room->page().evaluate(FORGET_THE_MESSAGES);
  room->page().keyDown("Space");
  room->page().keyUp("Space");
  const bool isOn = isOffOnceTold(*room, WITH_BUTTON, false);
  const JSON told = room->page().evaluate(MESSAGES);
  report.check("room: Space on Power on powers its Alto on, and is not typed on it", isOn && told["messages"].stringify() == R"(["powerOn"])", told.stringify());
  room->checkNoPageErrors(report);
}

void PowerChecks::testCardPowersItsAltoOffAndOnWhileTheOthersOnItsCableGoOn(Report& report) const {
  if (skipsWithoutItsPacks(report, "the card powers its Alto off and on while the others go on")) {
    return;
  }
  const auto room = threePowers();
  room->page().click(powerButtonOnTheScreenOf(WITH_BUTTON));
  waitUntilTheyRun(*room, JSON::array({ BY_ITSELF, WITH_BUTTON, NO_BUTTON }));
  room->page().waitedForFunction("() => document.querySelectorAll('#altoTitle0 .bar').length > 0", JSON(), App::SPEED_TIMEOUT_MILLIS);
  room->page().click("#altoTitle0 .name");
  room->saveThePage(_tests.build().output("room-power-card.png"));
  powerOffFromTheCardOf(*room, BY_ITSELF);
  const JSON off      = powerOf(*room, BY_ITSELF);
  const JSON activity = room->page().evaluate(ACTIVITY_OF, JSON(BY_ITSELF));
  App::waitForCycles(room->page(), WITH_BUTTON, RUNNING_CYCLES, App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON cycles = room->cycles();
  report.check("room: Power off in the card leaves its Alto black, at cycle 0, with Power on in its middle, and the other on its cable goes on",
               isBlackWithItsButtonInTheMiddle(off) && off["card"]["text"] == JSON("Power on") && cycles[BY_ITSELF] == JSON(0) && cycles[WITH_BUTTON].asNumber() > 2 * static_cast<double>(RUNNING_CYCLES), JSON::array({ off, cycles }).stringify());
  report.check("room: an Alto that is off says so in its card, shows no activity, and its command cannot be typed",
               off["speed"] == JSON("Off") && off["figure"] == JSON("") && off["bars"] == JSON(0) && activity.stringify() == R"({"state":"Off","lit":0,"shares":0,"cycles":0,"command":false})", JSON::array({ off, activity }).stringify());
  room->page().click(powerButtonInTheCardOf(BY_ITSELF));
  waitUntilTheyRun(*room, JSON::array({ BY_ITSELF }));
  const JSON on      = powerOf(*room, BY_ITSELF);
  const JSON running = room->page().evaluate(ACTIVITY_OF, JSON(BY_ITSELF));
  report.check("room: Power on in the card starts its Alto again, its activity running and its command to type", on["off"] == JSON(false) && on["card"]["text"] == JSON("Power off") && running["state"] == JSON("Running") && running["command"] == JSON(true), JSON::array({ on, running }).stringify());
  room->checkNoPageErrors(report);
}

void PowerChecks::testCardAsksBeforeItPowersItsAltoOff(Report& report) const {
  if (skipsWithoutItsPacks(report, "the card asks before it powers its Alto off")) {
    return;
  }
  const auto room = threePowers();
  waitUntilTheyRun(*room, JSON::array({ BY_ITSELF }));
  room->page().click("#altoTitle0 .name");
  room->page().evaluate(FORGET_THE_MESSAGES);
  room->page().click(powerButtonInTheCardOf(BY_ITSELF));
  const JSON asked = room->page().evaluate(QUESTION);
  room->saveThePage(_tests.build().output("room-power-question.png"));
  report.check("room: Power off in the card asks first, with the name of its Alto and what is lost, Cancel ready for the keyboard",
               asked.stringify() == R"({"open":true,"title":"Power off Alan?","warning":"Whatever it has in memory is lost. Its disks stay as they are.","confirmation":"Power off","focused":"powerCancel","messages":0})", asked.stringify());
  room->page().click("#powerCancel");
  const bool toTheAlto = room->page().waitedForFunction("() => document.activeElement.id === 'roomScreens'", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON cancelled  = room->page().evaluate(QUESTION);
  report.check("room: Cancel leaves the Alto on and gives it the keyboard", toTheAlto && cancelled["open"] == JSON(false) && cancelled["messages"] == JSON(0) && powerOf(*room, BY_ITSELF)["off"] == JSON(false), cancelled.stringify());
  powerOffFromTheCardOf(*room, BY_ITSELF);
  room->page().click(powerButtonInTheCardOf(BY_ITSELF));
  const bool isOn = isOffOnceTold(*room, BY_ITSELF, false);
  report.check("room: Power on in the card asks nothing", isOn && room->page().evaluate(QUESTION)["open"] == JSON(false), room->page().evaluate(QUESTION).stringify());
  room->checkNoPageErrors(report);
}

void PowerChecks::testAltoThatIsOffTakesNoInput(Report& report) const {
  if (skipsWithoutItsPacks(report, "an Alto that is off takes no input")) {
    return;
  }
  const auto room = threePowers();
  room->page().evaluate("() => { Module.focusRoom(1); moveTheRoom(); giveTheAltoTheKeyboard(); }");
  room->page().waitForTimeout(500);
  room->page().evaluate(FORGET_THE_MESSAGES);
  room->page().keyDown("KeyA");
  room->page().keyUp("KeyA");
  room->page().evaluate(TYPE_A_LINE);
  const JSON screen = powerOf(*room, WITH_BUTTON)["screen"];
  room->page().mouseClick(screen["x"].asNumber() + 10, screen["y"].asNumber() + 10);
  const JSON told = room->page().evaluate(MESSAGES);
  report.check("room: keys, a pasted line and clicks on the black of an Alto that is off do not reach it, and lock no pointer", told["messages"].size() == 0 && told["locks"].size() == 0, told.stringify());
  room->checkNoPageErrors(report);
}

void PowerChecks::testPowerTakesAwayTheHaltOfItsAlto(Report& report) const {
  if (skipsWithoutItsPacks(report, "powering an Alto off and on takes away the message of its halt")) {
    return;
  }
  const auto room = threePowers();
  room->page().evaluate("() => Module.onAltoHalted(0, 'no such function', 7)");
  const std::string halted = room->page().textContent("#roomStatus");
  room->page().click("#altoTitle0 .name");
  powerOffFromTheCardOf(*room, BY_ITSELF);
  room->page().click(powerButtonInTheCardOf(BY_ITSELF));
  isOffOnceTold(*room, BY_ITSELF, false);
  const std::string running = room->page().textContent("#roomStatus");
  report.check("room: powering a halted Alto off and on takes away the message of its halt", halted == "Alan halted at cycle 7: no such function" && running == "Running.", halted + " / " + running);
  room->page().evaluate("() => Module.onAltoHalted(2, 'no such function', 7)");
  powerOffFromTheCardOf(*room, BY_ITSELF);
  const std::string kept = room->page().textContent("#roomStatus");
  report.check("room: the power of an Alto leaves the message of the halt of another", kept == "Alone halted at cycle 7: no such function", kept);
  room->checkNoPageErrors(report);
}

void PowerChecks::testAltoWithoutAButtonThatASnapshotLeftOffIsPoweredOnFromItsScreen(Report& report) const {
  if (skipsWithoutItsPacks(report, "an Alto with power \"auto\" that a snapshot left off is powered on from its screen")) {
    return;
  }
  const auto room = threePowers();
  room->page().evaluate("() => askTheAlto(2, { kind: 'powerOff' })");
  isOffOnceTold(*room, NO_BUTTON, true);
  const JSON off = powerOf(*room, NO_BUTTON);
  report.check("room: an Alto with power \"auto\" that is off has Power on in the middle of its screen, though none in its card", isBlackWithItsButtonInTheMiddle(off) && off["card"].isNull(), off.stringify());
  room->page().click(powerButtonOnTheScreenOf(NO_BUTTON));
  waitUntilTheyRun(*room, JSON::array({ NO_BUTTON }));
  const JSON on = powerOf(*room, NO_BUTTON);
  report.check("room: that button powers it on", on["off"] == JSON(false), on.stringify());
  room->checkNoPageErrors(report);
}

void PowerChecks::testPackChangedKeepsThePowerOfTheAltosOnTheCable(Report& report) const {
  if (skipsWithoutItsPacks(report, "a pack from the computer keeps which Altos of the cable are off")) {
    return;
  }
  const auto room = threePowers();
  room->page().click(powerButtonOnTheScreenOf(WITH_BUTTON));
  waitUntilTheyRun(*room, JSON::array({ BY_ITSELF, WITH_BUTTON }));
  room->page().click("#altoTitle0 .name");
  powerOffFromTheCardOf(*room, BY_ITSELF);
  room->page().evaluate("() => { window.interimWorkers = workers.slice(); }");
  room->page().chooseFile("#altoCard0 .drive .choosePack", _resources.file(Resources::GAMES));
  room->page().waitForFunction("() => window.interimWorkers.some((worker, lane) => worker !== workers[lane]) && !document.querySelector('#altoCard0 .choosePack').disabled", JSON(), App::EXECUTIVE_TIMEOUT_MILLIS);
  waitUntilTheyRun(*room, JSON::array({ WITH_BUTTON }));
  const JSON alan   = powerOf(*room, BY_ITSELF);
  const JSON adele  = powerOf(*room, WITH_BUTTON);
  const JSON cycles = room->cycles();
  report.check("room: a pack from the computer starts the Altos of its cable again as their power was: the one that was off stays off, the one that was on goes on",
               alan["off"] == JSON(true) && cycles[BY_ITSELF] == JSON(0) && adele["off"] == JSON(false), JSON::array({ alan, adele, cycles }).stringify());
  room->page().click(powerButtonInTheCardOf(BY_ITSELF));
  waitUntilTheyRun(*room, JSON::array({ BY_ITSELF }));
  report.check("room: the Alto that was off powers on with the pack from the computer", powerOf(*room, BY_ITSELF)["off"] == JSON(false), room->cycles().stringify());
  room->checkNoPageErrors(report);
}

void PowerChecks::testPowerButtonFitsThePhones(Report& report) const {
  for (const Device& phone : Device::PHONES) {
    const auto room     = notStarted(phone);
    const JSON overview = powerOf(*room, WITH_BUTTON);
    room->page().evaluate("() => { Module.focusRoom(1); moveTheRoom(); }");
    room->page().waitForTimeout(500);
    const JSON  focused = powerOf(*room, WITH_BUTTON);
    const JSON& button  = focused["onScreen"]["box"];
    const JSON& inCard  = focused["card"]["box"];
    room->saveThePage(_tests.build().output("room-power-off-" + phone.name() + ".png"));
    report.check("room: on an " + phone.name() + " the black covers exactly the screen of an Alto that is off, in the overview and with the focus, with Power on in its middle",
                 isBlackWithItsButtonInTheMiddle(overview) && isBlackWithItsButtonInTheMiddle(focused), JSON::array({ overview, focused }).stringify());
    report.check("room: on an " + phone.name() + " both power buttons of the focused Alto are at least 44 px high", button["height"].asNumber() >= Device::TAP_TARGET_PIXELS && inCard["height"].asNumber() >= Device::TAP_TARGET_PIXELS, focused.stringify());
    room->checkNoPageErrors(report);
  }
}
