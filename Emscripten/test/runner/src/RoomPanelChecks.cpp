#include "RoomPanelChecks.hpp"

#include "App.hpp"
#include "PNGSize.hpp"
#include "Route.hpp"

#include <algorithm>


const std::string RoomPanelChecks::TWO_ALTOS                     = R"json({"name":"Two","description":"A letter","entry":"laurel","machines":[{"label":"101: Alan","drive0":null},{"label":"102: Adele","drive0":null}]})json";
const std::string RoomPanelChecks::ONE_ALTO                      = R"json({"name":"One","machines":[{"label":"101 Alto II XM","drive0":null}]})json";
const std::string RoomPanelChecks::COVERED_BY_THE_BUTTON         = R"js(() => {
  const button = document.getElementById('roomPanelToggle').getBoundingClientRect();
  const meets  = box => box.left < button.right && button.left < box.right && box.top < button.bottom && button.top < box.bottom;
  return Array.from(document.querySelectorAll('#roomScreens > canvas, .altoTitle')).filter(shown => meets(shown.getBoundingClientRect())).map(shown => shown.id);
})js";
const std::string RoomPanelChecks::PANEL                         = R"js(() => {
  const panel = document.getElementById('roomPanel');
  const shown = selector => Array.from(panel.querySelectorAll(selector)).filter(found => found.checkVisibility());
  return {
    masthead: document.querySelector('.masthead') !== null,
    name:     shown('h2').map(name => name.textContent),
    buttons:  shown('.tile').map(tile => tile.textContent.trim()),
    drawn:    shown('.tile').every(tile => tile.querySelector('svg.icon').getBoundingClientRect().width === 24),
    parts:    shown('.part > summary').map(summary => summary.textContent.trim()),
    open:     shown('.part[open] > summary').map(summary => summary.textContent.trim()),
    looks:    shown('.look .lookName > span:first-child').map(name => name.textContent)
  };
})js";
const std::string RoomPanelChecks::HELP_ONCE_SCROLLED            = R"js(() => {
  const parts = document.querySelector('#roomPanel > .parts');
  const help  = document.getElementById('roomHelp');
  help.scrollIntoView();
  const shown = help.getBoundingClientRect();
  const page  = parts.getBoundingClientRect();
  return Math.min(shown.bottom, page.bottom) - Math.max(shown.top, page.top) >= 44;
})js";
const std::string RoomPanelChecks::BUTTON                        = R"js(() => {
  const button = document.getElementById('roomPanelToggle');
  const box    = button.getBoundingClientRect();
  return { panel: document.getElementById('roomPanel').checkVisibility(), button: button.title, inTheCorner: button.checkVisibility() && box.width === 44 && box.height === 44 && box.right === window.innerWidth - 12 && box.bottom === document.getElementById('roomScreens').getBoundingClientRect().bottom - 12, keyboard: document.activeElement.id };
})js";
const std::string RoomPanelChecks::TOGGLE                        = R"js(() => {
  const button = document.getElementById('roomPanelToggle');
  const panel  = document.getElementById('roomPanel');
  const box    = button.getBoundingClientRect();
  return {
    panel:          panel.checkVisibility(),
    onTop:          button.contains(document.elementFromPoint(box.left + box.width / 2, box.top + box.height / 2)),
    lit:            getComputedStyle(button).backgroundColor === 'rgb(138, 180, 255)',
    underTheHeader: box.top >= panel.querySelector('header').getBoundingClientRect().bottom,
    right:          window.innerWidth - box.right
  };
})js";
const std::string RoomPanelChecks::END_OF_THE_PANEL              = R"js(isOpen => {
  const parts = document.querySelector('#roomPanel > .parts');
  const shown = Array.from(parts.children).filter(part => part.checkVisibility());
  shown.forEach(part => part.open = isOpen);
  parts.scrollTop = 100000;
  return shown.at(-1).getBoundingClientRect().bottom <= document.getElementById('roomPanelToggle').getBoundingClientRect().top;
})js";
const std::string RoomPanelChecks::SHOWN_CARDS                   = "() => Array.from(document.querySelectorAll('.altoCard')).filter(card => card.checkVisibility()).map(card => card.id)";
const std::string RoomPanelChecks::NOTICE                        = R"js(() => {
  const notice = document.getElementById('roomNotice');
  const lobby  = notice.querySelector('a');
  return { shown: notice.checkVisibility(), text: document.getElementById('roomStatus').textContent, lobby: lobby.checkVisibility() ? lobby.getAttribute('href') : null };
})js";
const std::string RoomPanelChecks::START_THE_CLOCK_OF_THE_NOTICE = R"js(() => {
  window.interimLater = [];
  window.setTimeout   = later => window.interimLater.push(later);
  notice.pass('Running.');
})js";
const std::string RoomPanelChecks::DRAW_ON_THE_SCREEN            = "() => { document.getElementById('altoScreen0').getContext('2d').fillRect(0, 0, 606, 808); enableTheAlto(0, true); }";
const std::string RoomPanelChecks::WHILE_IT_FOLDS                = R"js(async selector => {
  const part    = document.querySelector(selector);
  const last    = Array.from(part.parentElement.children).filter(one => one.checkVisibility()).at(-1);
  const body    = part.querySelector('.partBody');
  const height  = () => part.getBoundingClientRect().height;
  const ends    = [height()];
  const steps   = [];
  const bottoms = [last.getBoundingClientRect().bottom];
  part.querySelector('summary').click();
  const until = performance.now() + 500;
  while (performance.now() < until) {
    await new Promise(resolve => requestAnimationFrame(resolve));
    steps.push({ height: height(), shown: body.checkVisibility() });
    bottoms.push(last.getBoundingClientRect().bottom);
  }
  ends.push(height());
  const between = steps.filter(step => step.height > Math.min(...ends) + 1 && step.height < Math.max(...ends) - 1);
  return {
    grows:     ends[1] > ends[0] + 1,
    shrinks:   ends[1] < ends[0] - 1,
    between:   between.length > 0,
    inSight:   between.every(step => step.shown),
    open:      part.open && body.checkVisibility(),
    lastMoves: Math.max(...bottoms) - Math.min(...bottoms) > 1
  };
})js";

RoomPanelChecks::RoomPanelChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void RoomPanelChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testPanelHasTheNameTheButtonsAndTheParts(report); });
  checks.add([this](Report& report) { testInfoStartsFoldedOnASmallPage(report); });
  checks.add([this](Report& report) { testBackgroundAndBorderUnfoldAtTheEndOfTheAppearance(report); });
  checks.add([this](Report& report) { testHelpIsReachedUnderTheAppearanceOnAPhone(report); });
  checks.add([this](Report& report) { testHeaderStaysInSightInALowPanel(report); });
  checks.add([this](Report& report) { testButtonOpensThePanelAndItsCloseGivesItBack(report); });
  checks.add([this](Report& report) { testButtonStaysOverThePanelAndClosesIt(report); });
  checks.add([this](Report& report) { testEndOfThePanelRisesOverTheButton(report); });
  checks.add([this](Report& report) { testButtonGoesWithAnAltoAloneOverThePanel(report); });
  checks.add([this](Report& report) { testCardClosesWhenItsAltoLosesTheFocus(report); });
  checks.add([this](Report& report) { testCommandGoesToTheAltoOfItsCardWhicheverHasTheFocus(report); });
  checks.add([this](Report& report) { testAltosMakeRoomForTheButton(report); });
  checks.add([this](Report& report) { testPageWithNoRoomLeadsToTheLobby(report); });
  checks.add([this](Report& report) { testNoticeThatItRunsPassesAndAnErrorStays(report); });
  checks.add([this](Report& report) { testScreenshotOfTheCardHasThePointsOfTheAlto(report); });
  checks.add([this](Report& report) { testCardStaysUnderTheTitleOfItsAlto(report); });
  checks.add([this](Report& report) { testPartsFoldAndUnfoldStepByStep(report); });
  checks.add([this](Report& report) { testPartsFoldAtOnceWithReducedMotion(report); });
  checks.add([this](Report& report) { testPartTurnsBackFromWhereItIs(report); });
}

std::unique_ptr<Room> RoomPanelChecks::roomOfTwo(const Device& device) const {
  auto room = std::make_unique<Room>(_tests, "?room=rooms/paneled.json", App::withoutPROMs({ { "**/rooms/paneled.json", Route::fulfill(200, "application/json", TWO_ALTOS) } }), App::InitScripts{}, device);
  room->statusOnceSettled();
  return room;
}

void RoomPanelChecks::testPanelHasTheNameTheButtonsAndTheParts(Report& report) const {
  const auto room  = roomOfTwo();
  const JSON shown = room->page().evaluate(PANEL);
  report.check("room: with no bar above it, the panel has the name of the room, its buttons with an icon each, and its parts, with Appearance the first and open, its background and border folded",
               shown.stringify() == R"json({"masthead":false,"name":["Two"],"buttons":["Lobby","Overview","Pause","Snapshot","Its story"],"drawn":true,"parts":["Appearance","Info","Help","Using Interim"],"open":["Appearance","Info","Help"],"looks":["Altos"]})json", shown.stringify());
  room->checkNoPageErrors(report);
}

void RoomPanelChecks::testInfoStartsFoldedOnASmallPage(Report& report) const {
  for (const Device& device : { Device::IPHONE_15_PORTRAIT, Device::window(700, 900), Device::window(900, 500) }) {
    const auto room = roomOfTwo(device);
    room->page().click("#roomPanelToggle");
    const JSON open = room->page().evaluate(PANEL)["open"];
    report.check("room: on the " + device.name() + " the panel starts with Info folded, so the help is near", open == JSON::array({ "Appearance", "Help" }), open.stringify());
    room->checkNoPageErrors(report);
  }
}

void RoomPanelChecks::testBackgroundAndBorderUnfoldAtTheEndOfTheAppearance(Report& report) const {
  const auto room = roomOfTwo();
  room->page().click("#roomBackgroundAndBorder > summary");
  const JSON looks = room->page().evaluate(PANEL)["looks"];
  report.check("room: a touch on Background and border, the end of Appearance, unfolds both", looks == JSON::array({ "Altos", "Background", "Border" }), looks.stringify());
  room->checkNoPageErrors(report);
}

void RoomPanelChecks::testHelpIsReachedUnderTheAppearanceOnAPhone(Report& report) const {
  for (const Device& device : { Device::IPHONE_15_PORTRAIT, Device::window(874, 402) }) {
    const auto room = roomOfTwo(device);
    room->page().click("#roomPanelToggle");
    const JSON help = room->page().evaluate(HELP_ONCE_SCROLLED);
    report.check("room: on the " + device.name() + " the panel scrolls from Appearance to the help", help == JSON(true), help.stringify());
    room->checkNoPageErrors(report);
  }
}

void RoomPanelChecks::testHeaderStaysInSightInALowPanel(Report& report) const {
  const auto room = roomOfTwo(Device::window(874, 402));
  room->page().click("#roomPanelToggle");
  const JSON scrolled = room->page().evaluate(R"js(() => {
    const parts = document.querySelector('#roomPanel .parts');
    document.querySelectorAll('#roomPanel .part').forEach(part => part.open = true);
    parts.scrollTop = 10000;
    return { moved: parts.scrollTop > 0, close: document.getElementById('closeRoomPanel').getBoundingClientRect().top >= 0, panel: document.getElementById('roomPanel').scrollTop };
  })js");
  report.check("room: in a low panel, as a phone's in landscape, the parts scroll and the header, with its buttons, stays in sight", scrolled == JSON::object({ { "moved", true }, { "close", true }, { "panel", 0 } }), scrolled.stringify());
  room->checkNoPageErrors(report);
}

void RoomPanelChecks::testButtonOpensThePanelAndItsCloseGivesItBack(Report& report) const {
  for (const Device& device : { Device::window(834, 1194), Device::IPHONE_15_PORTRAIT }) {
    const auto room   = roomOfTwo(device);
    const JSON atOnce = room->page().evaluate(BUTTON);
    room->page().click("#roomPanelToggle");
    const JSON open = room->page().evaluate(BUTTON);
    room->page().click("#closeRoomPanel");
    const JSON closed = room->page().evaluate(BUTTON);
    report.check("room: on the " + device.name() + " a round button in the corner opens the panel, which takes the keyboard, and its close button gives the keyboard back",
                 atOnce["panel"] == JSON(false) && atOnce["inTheCorner"] == JSON(true) && open == JSON::object({ { "panel", true }, { "button", "Close the panel" }, { "inTheCorner", true }, { "keyboard", "closeRoomPanel" } }) &&
                   closed == JSON::object({ { "panel", false }, { "button", "Open the panel" }, { "inTheCorner", true }, { "keyboard", "roomScreens" } }),
                 JSON::array({ atOnce, open, closed }).stringify());
    room->checkNoPageErrors(report);
  }
}

void RoomPanelChecks::testButtonStaysOverThePanelAndClosesIt(Report& report) const {
  for (const Device& device : { Device::window(1400, 900), Device::window(834, 1194), Device::window(500, 700), Device::IPHONE_15_PORTRAIT, Device::window(874, 402) }) {
    const auto room = roomOfTwo(device);
    if (!room->page().evaluate(BUTTON)["panel"].asBoolean()) {
      room->page().click("#roomPanelToggle");
    }
    const JSON open = room->page().evaluate(TOGGLE);
    room->page().click("#roomPanelToggle");
    const JSON closed = room->page().evaluate(TOGGLE);
    report.check("room: on the " + device.name() + " the round button stays in its place over the open panel, lit, under its header, and closes it",
                 open == JSON::object({ { "panel", true }, { "onTop", true }, { "lit", true }, { "underTheHeader", true }, { "right", 12 } }) && closed == JSON::object({ { "panel", false }, { "onTop", true }, { "lit", false }, { "underTheHeader", true }, { "right", 12 } }),
                 JSON::array({ open, closed }).stringify());
    room->checkNoPageErrors(report);
  }
}

void RoomPanelChecks::testEndOfThePanelRisesOverTheButton(Report& report) const {
  for (const Device& device : { Device::window(1400, 900), Device::window(834, 1194), Device::window(500, 700), Device::IPHONE_15_PORTRAIT, Device::window(874, 402) }) {
    const auto room = roomOfTwo(device);
    if (!room->page().evaluate(BUTTON)["panel"].asBoolean()) {
      room->page().click("#roomPanelToggle");
    }
    const JSON folded = room->page().evaluate(END_OF_THE_PANEL, JSON(false));
    const JSON open   = room->page().evaluate(END_OF_THE_PANEL, JSON(true));
    room->page().evaluate("() => document.getElementById('roomButton').click()");
    const JSON hidden = room->page().evaluate("() => getComputedStyle(document.querySelector('#roomPanel > .parts')).paddingBottom");
    report.check("room: on the " + device.name() + " the end of the panel rises over the round button, its parts folded or open, and no space is kept for it once hidden", folded == JSON(true) && open == JSON(true) && hidden == JSON("8px"),
                 JSON::array({ folded, open, hidden }).stringify());
    room->checkNoPageErrors(report);
  }
}

void RoomPanelChecks::testButtonGoesWithAnAltoAloneOverThePanel(Report& report) const {
  const auto room = roomOfTwo(Device::window(1400, 900));
  room->page().click("#altoTitle0 .enlarge");
  room->page().click("#altoTitle0 .enlarge");
  const JSON alone = room->page().evaluate("() => document.getElementById('roomPanelToggle').checkVisibility()");
  room->page().click("#altoTitle0 .reduce");
  const JSON back = room->page().evaluate("() => document.getElementById('roomPanelToggle').checkVisibility()");
  report.check("room: an Alto alone, over the panel beside the room, covers the round button too, and gives it back", alone == JSON(false) && back == JSON(true), JSON::array({ alone, back }).stringify());
  room->checkNoPageErrors(report);
}

void RoomPanelChecks::testCardClosesWhenItsAltoLosesTheFocus(Report& report) const {
  const auto room  = roomOfTwo(Device::window(1400, 900));
  const auto after = [&room](const std::string& action) {
    room->page().evaluate("() => { " + action + "; moveTheRoom(); }");
    return room->page().evaluate(SHOWN_CARDS);
  };
  const JSON first       = JSON::array({ "altoCard0" });
  const JSON second      = JSON::array({ "altoCard1" });
  const JSON none        = JSON::array({});
  const JSON given       = after("toggleCard(0); Module.focusRoom(0)");
  const JSON toTheOther  = after("Module.focusRoom(1)");
  const JSON toTheRoom   = after("toggleCard(1); showTheOverview()");
  const JSON ofUnfocused = after("Module.focusRoom(0); moveTheRoom(); toggleCard(1)");
  const JSON stillThere  = after("Module.focusRoom(1)");
  report.check("room: the card of an Alto closes when its Alto loses the focus to another and with the Overview button, and stays when its Alto takes it",
               given == first && toTheOther == none && toTheRoom == none && ofUnfocused == second && stillThere == second, JSON::array({ given, toTheOther, toTheRoom, ofUnfocused, stillThere }).stringify());
  room->checkNoPageErrors(report);
}

void RoomPanelChecks::testCommandGoesToTheAltoOfItsCardWhicheverHasTheFocus(Report& report) const {
  const auto room   = roomOfTwo();
  const JSON pasted = room->page().evaluate(R"js(() => {
    const pasted = [];
    workerOf = [0, 1].map(machine => ({ postMessage: message => { if (message.kind === 'paste') { pasted.push([machine, message.text]); } } }));
    Module.focusRoom(1);
    moveTheRoom();
    toggleCard(0);
    cards[0].showTurn('Turn', '<button type="button" class="type" data-machine="0" data-typed="Bravo/e">Type</button>');
    cards[0].enable(true);
    document.querySelector('#altoCard0 button.type').click();
    return pasted;
  })js");
  report.check("room: a command of the card of an Alto goes to that Alto while another has the focus", pasted.stringify() == R"json([[0,"Bravo/e"]])json", pasted.stringify());
  room->checkNoPageErrors(report);
}

void RoomPanelChecks::testAltosMakeRoomForTheButton(Report& report) const {
  for (const Device& device : { Device::window(834, 1194), Device::window(1000, 700), Device::IPHONE_15_PORTRAIT }) {
    const Room room(_tests, "?room=rooms/alone.json", App::withoutPROMs({ { "**/rooms/alone.json", Route::fulfill(200, "application/json", ONE_ALTO) } }), App::InitScripts{}, device);
    room.statusOnceSettled();
    const JSON covered = room.page().evaluate(COVERED_BY_THE_BUTTON);
    room.page().click("#roomPanelToggle");
    const JSON places = room.screenBoxes();
    room.page().click("#closeRoomPanel");
    report.check("room: on the " + device.name() + " the button covers no Alto nor title, and the Altos stay where they are while the panel is open over them", covered == JSON::array({}) && places == room.screenBoxes(), covered.stringify());
    room.checkNoPageErrors(report);
  }
}

void RoomPanelChecks::testPageWithNoRoomLeadsToTheLobby(Report& report) const {
  for (const Device& device : { Room::WINDOW, Device::IPHONE_15_PORTRAIT }) {
    const Room room(_tests, "", {}, {}, device);
    room.statusOnceSettled();
    const JSON shown = room.page().evaluate(NOTICE);
    report.check("room: on the " + device.name() + " the page with no room says to go to the Lobby, and leads to it",
                 shown == JSON::object({ { "shown", true }, { "text", "No room: choose one in the Lobby, or open one there from your computer." }, { "lobby", "./" } }), shown.stringify());
    room.checkNoPageErrors(report);
  }
}

void RoomPanelChecks::testNoticeThatItRunsPassesAndAnErrorStays(Report& report) const {
  const auto room  = roomOfTwo();
  const JSON error = room->page().evaluate(NOTICE);
  room->page().evaluate(START_THE_CLOCK_OF_THE_NOTICE);
  const JSON runs = room->page().evaluate(NOTICE);
  room->page().evaluate("() => window.interimLater.forEach(later => later())");
  const JSON passed = room->page().evaluate(NOTICE);
  report.check("room: the notice of an error stays, and leads to the Lobby", error["shown"] == JSON(true) && error["text"].asString().rfind("Not started: ", 0) == 0 && error["lobby"] == JSON("./"), error.stringify());
  report.check("room: the notice that it runs leaves after a while, but its text stays to be read", runs["shown"] == JSON(true) && runs["lobby"].isNull() && passed["shown"] == JSON(false) && passed["text"] == JSON("Running."), JSON::array({ runs, passed }).stringify());
  room->checkNoPageErrors(report);
}

void RoomPanelChecks::testScreenshotOfTheCardHasThePointsOfTheAlto(Report& report) const {
  for (const Device& device : { Device::window(1280, 880, 2), Device::IPHONE_15_PORTRAIT }) {
    const auto room = roomOfTwo(device);
    room->page().evaluate(DRAW_ON_THE_SCREEN);
    room->page().click("#altoTitle0 .name");
    const Page::Download shot = room->page().download("#altoCard0 .screenshot");
    report.check("room: on the " + device.name() + " a screenshot saved from the card is a PNG of 606x808, whatever size the screen shows at", shot.name == "paneled-1.png" && PNGSize::of(shot.bytes) == "606x808",
                 JSON::object({ { "name", shot.name }, { "size", PNGSize::of(shot.bytes) } }).stringify());
    room->checkNoPageErrors(report);
  }
}

void RoomPanelChecks::testCardStaysUnderTheTitleOfItsAlto(Report& report) const {
  const auto room = roomOfTwo(Device::IPHONE_15_PORTRAIT);
  room->page().evaluate("() => enlarge(0)");
  room->page().click("#altoTitle0 .name");
  const JSON shown = room->page().evaluate("() => ({ title: Module.roomPlacement().machines[0].title, card: document.getElementById('altoCard0').getBoundingClientRect().toJSON(), room: document.getElementById('roomScreens').getBoundingClientRect().toJSON() })");
  report.check("room: on a phone the card of the Alto with the focus leaves its title in view, and stays in the room",
               shown["card"]["y"].asNumber() >= shown["title"]["y"].asNumber() + shown["title"]["height"].asNumber() && shown["card"]["bottom"].asNumber() <= shown["room"]["bottom"].asNumber() && shown["card"]["height"].asNumber() > 300, shown.stringify());
  room->checkNoPageErrors(report);
}

void RoomPanelChecks::testPartsFoldAndUnfoldStepByStep(Report& report) const {
  const auto room = roomOfTwo(Device::window(1400, 900));
  room->page().showMotion(true);
  room->page().evaluate("() => { toggleCard(0); moveTheRoom(); }");
  const JSON folds    = JSON::parse(R"json({"grows":false,"shrinks":true,"between":true,"inSight":true,"open":false})json");
  const JSON unfolds  = JSON::parse(R"json({"grows":true,"shrinks":false,"between":true,"inSight":true,"open":true})json");
  const auto isSeenTo = [](const JSON& shown, const JSON& expected) {
    return std::all_of(expected.keys().begin(), expected.keys().end(), [&shown, &expected](const std::string& key) { return shown[key] == expected[key]; });
  };
  for (const std::string part : { "#roomInfo", "#roomHelp", "#roomAppearance", "#altoCard0 .thisAlto", "#altoCard0 .activity" }) {
    const bool startsOpen = room->page().evaluate("selector => document.querySelector(selector).open", JSON(part)).asBoolean();
    const JSON first      = room->page().evaluate(WHILE_IT_FOLDS, JSON(part));
    const JSON second     = room->page().evaluate(WHILE_IT_FOLDS, JSON(part));
    report.check("room: the part " + part + " folds and unfolds step by step, its body in sight until it is covered", isSeenTo(startsOpen ? first : second, folds) && isSeenTo(startsOpen ? second : first, unfolds), JSON::array({ first, second }).stringify());
  }
  const JSON swapped = room->page().evaluate(WHILE_IT_FOLDS, JSON("#roomUse"));
  report.check("room: Using Interim unfolds while Help folds, and the parts under them stay still", isSeenTo(swapped, unfolds) && swapped["lastMoves"] == JSON(false) && room->page().evaluate("() => document.getElementById('roomHelp').open") == JSON(false), swapped.stringify());
  room->checkNoPageErrors(report);
}

void RoomPanelChecks::testPartsFoldAtOnceWithReducedMotion(Report& report) const {
  const auto room  = roomOfTwo(Device::window(1400, 900));
  const JSON shown = room->page().evaluate(WHILE_IT_FOLDS, JSON("#roomHelp"));
  report.check("room: with reduced motion asked of the browser, a part folds at once", shown["shrinks"] == JSON(true) && shown["between"] == JSON(false) && shown["open"] == JSON(false), shown.stringify());
  room->checkNoPageErrors(report);
}

void RoomPanelChecks::testPartTurnsBackFromWhereItIs(Report& report) const {
  const auto room = roomOfTwo(Device::window(1400, 900));
  room->page().showMotion(true);
  const JSON shown = room->page().evaluate(R"js(async () => {
    const part   = document.getElementById('roomAppearance');
    const title  = part.querySelector('summary');
    const height = () => part.getBoundingClientRect().height;
    part.open    = false;
    const folded = height();
    title.click();
    while (height() < folded + 40) {
      await new Promise(resolve => requestAnimationFrame(resolve));
    }
    const before = height();
    title.click();
    const after = height();
    await new Promise(resolve => setTimeout(resolve, 500));
    return { jump: Math.abs(after - before) > 1, backToFolded: height() === folded, open: part.open };
  })js");
  report.check("room: a part touched again while it unfolds folds from where it is", shown == JSON::parse(R"json({"jump":false,"backToFolded":true,"open":false})json"), shown.stringify());
  room->checkNoPageErrors(report);
}
