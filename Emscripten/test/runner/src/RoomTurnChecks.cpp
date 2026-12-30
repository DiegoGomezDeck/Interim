#include "RoomTurnChecks.hpp"

#include "App.hpp"
#include "Route.hpp"


const std::string RoomTurnChecks::TWO_ALTOS          = R"json({"name":"Two","description":"A letter","machines":[
  {"label":"101: Alan","drive0":null,"description":"Alan writes","help":"Type `Laurel`","commands":[{"label":"Sign in","text":"Login"},{"label":"List the files","text":"?"}]},
  {"label":"102: Adele","drive0":null}]})json";
const std::string RoomTurnChecks::ONE_ALTO           = R"json({"name":"One","description":"One Alto","drive0":null,"help":"Type `Ftp`","commands":[{"label":"Start","text":"Ftp"},{"label":"List the files","text":"?"}]})json";
const std::string RoomTurnChecks::HELP_OF_THE_ROOM   = R"html(<p>Two write.</p>
<ol>
  <li data-machine="0" data-turn="Sign in.">
    <h3>Sign in as Alan</h3>
    <p><code class="type">Login</code></p>
  </li>
  <li data-machine="0">
    <h3>Say who</h3>
    <p><code class="type">Alan</code></p>
  </li>
  <li data-machine="1" data-turn="Sign in too.">
    <h3>Sign in as Adele</h3>
    <p><code class="type">Adele</code></p>
  </li>
  <li data-machine="0" data-turn="Write.">
    <h3>Write the letter</h3>
    <p><code class="type">Laurel</code></p>
  </li>
</ol>
<h3>Now read it</h3>
)html";
const std::string RoomTurnChecks::HELP_OF_THE_RUN    = R"html(<ol>
  <li data-machine="0">
    <h3>Start</h3>
    <p><code class="type">Ftp</code></p>
  </li>
</ol>
)html";
const std::string RoomTurnChecks::TURNS_IN_THE_PANEL = R"js(() => {
  const guide = document.getElementById('roomGuide');
  return {
    turns:     Array.from(guide.querySelectorAll('.turns > li')).map(turn => [turn.querySelector('button.turn').textContent, turn.querySelector('span').textContent]),
    disabled:  guide.querySelectorAll('button.turn:disabled').length,
    typed:     Array.from(guide.querySelectorAll('button.type')).map(button => button.dataset.typed),
    current:   Array.from(guide.querySelectorAll('button.turn')).findIndex(button => button.getAttribute('aria-current') === 'step')
  };
})js";
const std::string RoomTurnChecks::OPEN_CARD          = R"js(() => {
  const card  = Array.from(document.querySelectorAll('.altoCard')).find(card => card.checkVisibility());
  const shown = selector => Array.from(card.querySelectorAll(selector)).filter(found => found.checkVisibility());
  return card === undefined ? null : {
    card:        card.id,
    parts:       shown('.part > summary .partName').map(name => name.textContent),
    typed:       shown('.steps button.type').map(button => button.dataset.typed),
    next:        shown('.steps button.next').map(button => button.textContent),
    description: shown('.description').map(description => description.textContent),
    focused:     Module.roomFocused(),
    keyboard:    document.activeElement.id
  };
})js";
const std::string RoomTurnChecks::TURN_BUTTONS       = R"js(name => {
  const buttons = Array.from(document.querySelectorAll('#roomGuide button.turn'));
  buttons[0].textContent = name;
  return buttons.map(button => { const box = button.getBoundingClientRect(); return { width: Math.round(box.width), height: Math.round(box.height) }; });
})js";
const std::string RoomTurnChecks::LONG_RUN           = R"json({"name":"Long","description":"One Alto","drive0":null,"commands":[{"label":"Read the memo","text":"Type Memo"}]})json";
const std::string RoomTurnChecks::HELP_OF_LONG_RUN   = R"html(<ol>
  <li data-machine="0">
    <h3>Scroll by the pixel</h3>
    <p><code class="type">ParagraphEditor understands: 'scrollUp: n [self scrollby: n asFloat/self lineheight]'</code></p>
  </li>
</ol>
)html";
const std::string RoomTurnChecks::TYPE_BUTTONS       = R"js(() => Array.from(document.querySelectorAll('#roomGuide button.type')).map(button => {
  const label = document.createRange();
  label.selectNodeContents(button.firstChild);
  const lines   = label.getClientRects();
  const word    = label.getBoundingClientRect();
  const command = button.querySelector('code').getBoundingClientRect();
  const box     = button.getBoundingClientRect();
  return {
    label:       button.firstChild.textContent.trim(),
    lines:       lines.length,
    apart:       command.left - word.right >= 8,
    divided:     getComputedStyle(button.querySelector('code')).borderLeftStyle === 'solid',
    wholeHeight: box.height - command.height <= 3,
    inside:      command.right <= box.right && box.right <= button.parentElement.getBoundingClientRect().right + 1
  };
}))js";

const std::string RoomTurnChecks::LOOKS_OF_THE_CARD  = R"js(() => {
  const lookOf = selector => {
    const button = document.querySelector('#altoCard0 .steps ' + selector);
    const look   = () => getComputedStyle(button);
    button.disabled = false;
    const idle   = { border: look().borderTopColor, background: look().backgroundColor, text: look().color };
    button.classList.add('pressed');
    const pressed = { tint: look().boxShadow, text: look().color };
    button.classList.remove('pressed');
    return { ...idle, pressed };
  };
  return { type: lookOf('button.type'), next: lookOf('button.next') };
})js";

RoomTurnChecks::RoomTurnChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void RoomTurnChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testPanelHasAButtonForEachTurnOfTheRoom(report); });
  checks.add([this](Report& report) { testButtonsOfTheTurnsAreAsWideAsTheLongestName(report); });
  checks.add([this](Report& report) { testTurnFocusesItsAltoAndOpensItsCardOnItsSteps(report); });
  checks.add([this](Report& report) { testTitleOpensTheCardOnTheNextTurnOfItsAlto(report); });
  checks.add([this](Report& report) { testCardHasTheHelpAndTheCommandsThatNoStepTypes(report); });
  checks.add([this](Report& report) { testCardOfTheOnlyAltoHasItsStepsAndCommandsAsThePanel(report); });
  checks.add([this](Report& report) { testTurnOnAPhoneClosesThePanelOverItsCard(report); });
  checks.add([this](Report& report) { testButtonThatTypesSetsTypeApartFromItsCommand(report); });
  checks.add([this](Report& report) { testNextLooksAsTheButtonsThatType(report); });
  checks.add([this](Report& report) { testButtonThatTypesFadesWholeWhileItIsDisabled(report); });
}

std::unique_ptr<Room> RoomTurnChecks::roomOfTwo(const Device& device) const {
  return roomOf("rooms/turns", TWO_ALTOS, HELP_OF_THE_ROOM, device);
}

std::unique_ptr<Room> RoomTurnChecks::roomOf(const std::string& name, const std::string& altos, const std::string& help, const Device& device) const {
  auto room = std::make_unique<Room>(_tests, "?room=" + name + ".json",
                                     App::withoutPROMs({ { "**/" + name + ".json", Route::fulfill(200, "application/json", altos) }, { "**/help/" + name + ".html", Route::fulfill(200, "text/html", help) } }), App::InitScripts{}, device);
  room->statusOnceSettled();
  room->page().waitedForFunction("() => document.querySelector('#roomGuide > ol') !== null", JSON(), App::STATUS_TIMEOUT_MILLIS);
  return room;
}

JSON RoomTurnChecks::cardAfterTheTurn(const Room& room, const std::string& button) {
  room.page().click(button);
  return room.page().evaluate(OPEN_CARD);
}

void RoomTurnChecks::testPanelHasAButtonForEachTurnOfTheRoom(Report& report) const {
  const auto room  = roomOfTwo();
  const JSON shown = room->page().evaluate(TURNS_IN_THE_PANEL);
  report.check("room: the panel of a room with several Altos has a button for each turn, with its Alto and what it does, and no command, as its steps are in the card of the Alto",
               shown.stringify() == R"json({"turns":[["101: Alan","Sign in."],["102: Adele","Sign in too."],["101: Alan","Write."]],"disabled":0,"typed":[],"current":-1})json", shown.stringify());
  room->checkNoPageErrors(report);
}

void RoomTurnChecks::testButtonsOfTheTurnsAreAsWideAsTheLongestName(Report& report) const {
  for (const Device& device : { Room::WINDOW, Device::IPHONE_15_PORTRAIT }) {
    const auto room = roomOfTwo(device);
    room->page().evaluate("() => openThePanel()");
    const JSON brief = room->page().evaluate(TURN_BUTTONS, JSON("101: Alan"));
    const JSON large = room->page().evaluate(TURN_BUTTONS, JSON("101 Alto II XM: FTP User"));
    bool       same  = brief[0]["width"] == JSON(122);
    for (const JSON& button : large.items()) {
      same = same && button["width"] == large[0]["width"] && button["height"].asNumber() <= 46;
    }
    report.check("room: the buttons of the turns are all as wide as the longest name asks, at least 122 px, so it takes two lines at most", same, JSON::object({ { "brief", brief }, { "large", large } }).stringify());
    room->checkNoPageErrors(report);
  }
}

void RoomTurnChecks::testTurnFocusesItsAltoAndOpensItsCardOnItsSteps(Report& report) const {
  const auto room  = roomOfTwo();
  const JSON first = cardAfterTheTurn(*room, "#roomGuide .turns > li:nth-child(1) button.turn");
  report.check("room: the button of a turn focuses its Alto, gives it the keyboard and opens its card on the steps of the turn",
               first["card"] == JSON("altoCard0") && first["parts"][0] == JSON("Turn 1 of 3") && first["typed"] == JSON::array({ "Login\r", "Alan\r" }) && first["next"] == JSON::array({ "Next: 102: Adele" }) && first["focused"] == JSON(0) && first["keyboard"] == JSON("roomScreens"),
               first.stringify());
  const JSON second = cardAfterTheTurn(*room, "#altoCard0 button.next");
  const JSON marked = room->page().evaluate(TURNS_IN_THE_PANEL)["current"];
  report.check("room: Next, in the card, goes to the Alto of the next turn, and the panel marks that turn",
               second["card"] == JSON("altoCard1") && second["parts"][0] == JSON("Turn 2 of 3") && second["typed"] == JSON::array({ "Adele\r" }) && second["focused"] == JSON(1) && marked == JSON(1), JSON::array({ second, marked }).stringify());
  const JSON last = cardAfterTheTurn(*room, "#altoCard1 button.next");
  report.check("room: the card of the last turn has no Next", last["card"] == JSON("altoCard0") && last["parts"][0] == JSON("Turn 3 of 3") && last["typed"] == JSON::array({ "Laurel\r" }) && last["next"].size() == 0, last.stringify());
  room->checkNoPageErrors(report);
}

void RoomTurnChecks::testTitleOpensTheCardOnTheNextTurnOfItsAlto(Report& report) const {
  const auto room = roomOfTwo();
  cardAfterTheTurn(*room, "#roomGuide .turns > li:nth-child(2) button.turn");
  const JSON next = cardAfterTheTurn(*room, "#altoTitle0 .name");
  report.check("room: the title of an Alto opens its card on its next turn, with the focus still on the other", next["card"] == JSON("altoCard0") && next["parts"][0] == JSON("Turn 3 of 3") && next["focused"] == JSON(1), next.stringify());
  room->checkNoPageErrors(report);
}

void RoomTurnChecks::testCardHasTheHelpAndTheCommandsThatNoStepTypes(Report& report) const {
  const auto room = roomOfTwo();
  const JSON card = cardAfterTheTurn(*room, "#altoTitle0 .name");
  const JSON help = room->page().evaluate("() => { const help = document.querySelector('#altoCard0 .help'); return { folded: !help.open, text: help.querySelector('.ownHelp').textContent, typed: Array.from(help.querySelectorAll('button.type')).map(button => button.dataset.typed) }; }");
  report.check("room: the card of an Alto of a room has its turn, its help, its hardware activity and the Alto, with its description",
               card["parts"] == JSON::array({ "Turn 1 of 3", "Help", "Hardware activity", "This Alto" }) && card["description"] == JSON::array({ "Alan writes" }), card.stringify());
  report.check("room: the help of a card, folded under the turn, has the commands of its Alto that no step types", help.stringify() == R"json({"folded":true,"text":"Type Laurel","typed":["?\r"]})json", help.stringify());
  const JSON other = cardAfterTheTurn(*room, "#altoTitle1 .name");
  report.check("room: the card of an Alto with no help nor more commands has no Help", other["parts"] == JSON::array({ "Turn 2 of 3", "Hardware activity", "This Alto" }), other.stringify());
  room->checkNoPageErrors(report);
}

void RoomTurnChecks::testCardOfTheOnlyAltoHasItsStepsAndCommandsAsThePanel(Report& report) const {
  const auto room  = roomOf("runs/one", ONE_ALTO, HELP_OF_THE_RUN, Room::WINDOW);
  const JSON panel = room->page().evaluate(TURNS_IN_THE_PANEL);
  const JSON card  = cardAfterTheTurn(*room, "#altoTitle0 .name");
  report.check("room: the panel of one Alto has the commands of its steps and, after them, those that no step types", panel["typed"] == JSON::array({ "Ftp\r", "?\r" }) && panel["turns"].size() == 0, panel.stringify());
  report.check("room: the card of the only Alto has its steps, the commands that they do not type and its description, as the card of any other",
               card["parts"] == JSON::array({ "Steps", "Help", "Hardware activity", "This Alto" }) && card["typed"] == JSON::array({ "Ftp\r" }) && card["description"] == JSON::array({ "One Alto" }), card.stringify());
  const JSON more = room->page().evaluate("() => Array.from(document.querySelectorAll('#altoCard0 .help button.type')).map(button => button.dataset.typed)");
  report.check("room: the help of the card of the only Alto offers only the commands that its steps do not type", more == JSON::array({ "?\r" }), more.stringify());
  room->checkNoPageErrors(report);
}

void RoomTurnChecks::testTurnOnAPhoneClosesThePanelOverItsCard(Report& report) const {
  const auto room = roomOfTwo(Device::IPHONE_15_PORTRAIT);
  room->page().click("#roomPanelToggle");
  const JSON card  = cardAfterTheTurn(*room, "#roomGuide .turns > li:nth-child(2) button.turn");
  const JSON panel = room->page().evaluate("() => document.getElementById('roomPanel').checkVisibility()");
  report.check("room: on a phone the button of a turn closes the panel, which would cover the card it opens", card["card"] == JSON("altoCard1") && panel == JSON(false), JSON::array({ card, panel }).stringify());
  room->checkNoPageErrors(report);
}

void RoomTurnChecks::testButtonThatTypesSetsTypeApartFromItsCommand(Report& report) const {
  const JSON apart = JSON::parse(R"json({"label":"Type","lines":1,"apart":true,"divided":true,"wholeHeight":true,"inside":true})json");
  for (const Device& device : { Room::WINDOW, Device::IPHONE_15_PORTRAIT }) {
    const auto room = roomOf("runs/long", LONG_RUN, HELP_OF_LONG_RUN, device);
    room->page().evaluate("() => { document.getElementById('roomPanel').hidden = false; }");
    const JSON buttons = room->page().evaluate(TYPE_BUTTONS);
    report.check("room: on the " + device.name() + " the buttons that type, in a step or under More commands, have Type whole in a label of its own, with a line between it and the command",
                 buttons == JSON::array({ apart, apart }), buttons.stringify());
    room->checkNoPageErrors(report);
  }
}

void RoomTurnChecks::testNextLooksAsTheButtonsThatType(Report& report) const {
  const auto room = roomOfTwo();
  cardAfterTheTurn(*room, "#roomGuide .turns > li:nth-child(1) button.turn");
  const JSON  looks  = room->page().evaluate(LOOKS_OF_THE_CARD);
  const JSON& type   = looks["type"];
  const JSON  accent = JSON("rgb(138, 180, 255)");
  report.check("room: in the card of an Alto Next looks as the buttons that type, idle and pressed, with the light blue in the border and the text and not in the background, and white text over the tint of a pressed one",
               looks["next"] == type && type["border"] == accent && type["text"] == accent && type["background"] != accent && type["pressed"]["text"] == JSON("rgb(255, 255, 255)"), looks.stringify());
  room->checkNoPageErrors(report);
}

void RoomTurnChecks::testButtonThatTypesFadesWholeWhileItIsDisabled(Report& report) const {
  const auto room = roomOf("runs/one", ONE_ALTO, HELP_OF_THE_RUN, Room::WINDOW);
  cardAfterTheTurn(*room, "#altoTitle0 .name");
  for (const char* place : { "#roomGuide", "#altoCard0 .steps" }) {
    const JSON shown = room->page().evaluate(R"js(place => {
      const button = document.querySelector(place + ' button.type');
      const looks  = [true, false].map(disabled => { button.disabled = disabled; return { opacity: getComputedStyle(button).opacity, colors: [button, button.querySelector('code')].map(part => getComputedStyle(part).color + getComputedStyle(part).borderLeftColor) }; });
      return { opacities: looks.map(look => look.opacity), sameColors: looks[0].colors.join() === looks[1].colors.join() };
    })js", JSON(place));
    report.check("room: a button that types, in " + std::string(place) + ", fades as one, Type and its command, while it is disabled", shown.stringify() == R"json({"opacities":["0.5","1"],"sameColors":true})json", shown.stringify());
  }
  room->checkNoPageErrors(report);
}
