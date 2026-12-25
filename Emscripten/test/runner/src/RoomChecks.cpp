#include "RoomChecks.hpp"

#include "AltoKeyboard.hpp"
#include "Route.hpp"
#include "TestSite.hpp"

#include <algorithm>
#include <cmath>


static std::string keyEvent(const std::string& type, const std::string& code, bool shiftKey) {
  return "() => document.getElementById('roomScreens').dispatchEvent(new KeyboardEvent('" + type + "', { code: '" + code + "', shiftKey: " + (shiftKey ? "true" : "false") + ", bubbles: true, cancelable: true }))";
}

static std::string keyStroke(const std::string& code, bool shiftKey) {
  return "() => { (" + keyEvent("keydown", code, shiftKey) + ")(); (" + keyEvent("keyup", code, shiftKey) + ")(); }";
}

const std::string RoomChecks::RECORD_MOUSE_UPS_AFTER_THE_PAGE    = R"js(() => {
  window.interimMouseUps = 0;
  window.addEventListener('mouseup', () => { window.interimMouseUps += 1; }, true);
})js";
const std::string RoomChecks::PRESS_AND_RELEASE_IN_THE_MIDDLE_OF = R"js(id => {
  const canvas = document.getElementById(id);
  const box    = canvas.getBoundingClientRect();
  const where  = { bubbles: true, cancelable: true, button: 0, clientX: box.x + box.width / 2, clientY: box.y + box.height / 2 };
  canvas.dispatchEvent(new MouseEvent('mousedown', where));
  canvas.dispatchEvent(new MouseEvent('mouseup', where));
  canvas.dispatchEvent(new MouseEvent('click', where));
  return { focused: Module.roomFocused(), locks: window.interimPointerLockRequests.slice(), mouseUps: window.interimMouseUps };
})js";
const std::string RoomChecks::SHIFT_DOWN                         = keyEvent("keydown", "ShiftLeft", true);
const std::string RoomChecks::SHIFT_DOWN_AND_LEAVE               = "() => { (" + SHIFT_DOWN + ")(); window.dispatchEvent(new FocusEvent('blur')); }";
const std::string RoomChecks::SLASH_WITH_SHIFT                   = keyStroke("Slash", true);
const std::string RoomChecks::SLASH_WITHOUT_SHIFT                = keyStroke("Slash", false);
const std::string RoomChecks::BLACK_POINTS_OF                    = R"js(([id, top, bottom]) => {
  const data = document.getElementById(id).getContext('2d').getImageData(0, top, 606, bottom - top).data;
  let black = 0;
  for (let i = 0; i < data.length; i += 4) {
    black += data[i] === 0 ? 1 : 0;
  }
  return black;
})js";
const std::string RoomChecks::NO_DRIVE_ROOM                      = R"json({"name":"Nowhere","machines":[{"label":"Here","drive0":null},{"label":"Nowhere"}]})json";
const std::string RoomChecks::HELPED_ROOM                        = R"json({"name":"Nowhere","help":"Type `Ftp` here.","machines":[{"label":"Here","drive0":null},{"label":"There","drive0":null}]})json";
const std::string RoomChecks::TITLES_AND_SCREENS                 = R"js(() => {
  const placed = element => {
    const box = element.getBoundingClientRect();
    return { x: box.x, y: box.y, width: box.width, height: box.height, shown: element.checkVisibility({ visibilityProperty: true }) };
  };
  const titled = title => Object.assign(placed(title), { text: title.querySelector('.label').textContent, turned: title.classList.contains('turned'), colour: getComputedStyle(title).backgroundColor });
  return { titles:  Array.from(document.querySelectorAll('#roomScreens .altoTitle')).map(titled),
           screens: Array.from(document.querySelectorAll('#roomScreens canvas')).map(canvas => Object.assign(placed(canvas), { border: getComputedStyle(canvas).boxShadow })) };
})js";
const std::string RoomChecks::SHOWN_ROOM_PANEL                   = R"js(() => {
  const panel = document.getElementById('roomPanel');
  const guide = document.getElementById('roomGuide');
  const texts = (element, selector) => Array.from(element.querySelectorAll(selector)).map(found => found.textContent);
  return {
    shown:       panel.checkVisibility(),
    parts:       texts(panel, '.helpPanel > details > summary'),
    name:        document.getElementById('roomPanelName').textContent,
    description: document.getElementById('roomPanelDescription').textContent,
    steps:       Array.from(guide.querySelectorAll(':scope > ol > li > h3')).map(heading => heading.lastChild.textContent.trim()),
    machines:    texts(guide, ':scope > ol > li > h3 > .machine'),
    typed:       Array.from(guide.querySelectorAll(':scope > ol button.type')).map(button => button.dataset.typed),
    disabled:    guide.querySelectorAll('button.type:disabled').length,
    help:        guide.textContent,
    codes:       texts(guide, 'code')
  };
})js";
const std::string RoomChecks::HELP_SCROLLED_TO_ITS_END           = R"js(() => {
  const panel   = document.getElementById('roomPanel').getBoundingClientRect();
  const visible = element => { const box = element.getBoundingClientRect(); return box.height > 0 && box.top >= panel.top - 1 && box.bottom <= panel.bottom + 1; };
  document.querySelector('#roomGuide > ol > li:last-child').scrollIntoView({ block: 'end' });
  return { info: visible(document.getElementById('roomPanelName')), help: visible(document.querySelector('#roomPanel > details:nth-child(2) > summary')),
           lastStep: visible(document.querySelector('#roomGuide > ol > li:last-child > :last-child')), pageScroll: window.scrollY };
})js";
const std::string RoomChecks::PANEL_PLACE                        = R"js(() => {
  const panel  = document.getElementById('roomPanel').getBoundingClientRect();
  const desk   = document.getElementById('roomDesk').getBoundingClientRect();
  const colour = getComputedStyle(document.getElementById('roomPanel')).backgroundColor;
  return {
    shown:       document.getElementById('roomPanel').checkVisibility(),
    beside:      panel.left >= desk.right - 1,
    atTheRight:  Math.abs(panel.right - document.documentElement.clientWidth) <= 1,
    overTheRoom: panel.left < desk.right && panel.right <= desk.right + 1,
    translucent: /rgba\(.*, 0\.\d+\)/.test(colour),
    overflows:   document.documentElement.scrollWidth > document.documentElement.clientWidth
  };
})js";
const std::string RoomChecks::OPEN_CARDS                         = R"js(() => Array.from(document.querySelectorAll('.altoCard')).filter(card => card.checkVisibility()).map(card => {
  const box  = card.getBoundingClientRect();
  const desk = document.getElementById('roomScreens').getBoundingClientRect();
  const help = card.querySelector('.help p');
  return {
    card:        card.id,
    name:        card.querySelector('h2').textContent,
    machine:     card.querySelector('.machine').textContent,
    description: card.querySelector('.description').textContent,
    help:        help === null ? '' : help.textContent,
    helpCodes:   help === null ? [] : Array.from(help.querySelectorAll('code')).map(code => code.textContent),
    commands:    Array.from(card.querySelectorAll('.commands option')).map(option => option.textContent),
    disabled:    card.querySelectorAll('.commands :disabled').length,
    inTheRoom:   box.left >= desk.left && box.top >= desk.top && box.right <= desk.right && box.bottom <= desk.bottom,
    translucent: /rgba\(.*, 0\.\d+\)/.test(getComputedStyle(card).backgroundColor)
  };
}))js";
const std::string RoomChecks::WIDTHS_WHILE_THE_FOCUS_GOES_TO     = R"js(async machine => {
  const screen = document.getElementById('altoScreen' + machine);
  const widths = [screen.getBoundingClientRect().width];
  const box    = screen.getBoundingClientRect();
  screen.dispatchEvent(new MouseEvent('mousedown', { bubbles: true, cancelable: true, button: 0, clientX: box.x + box.width / 2, clientY: box.y + box.height / 2 }));
  const until = performance.now() + 600;
  while (performance.now() < until) {
    await new Promise(resolve => requestAnimationFrame(resolve));
    widths.push(screen.getBoundingClientRect().width);
  }
  return widths;
})js";
const std::string RoomChecks::COMMAND_TOPS_AS_THE_SPEED_SHOWS    = R"js(() => {
  const topAt = text => {
    Module.onAltoSpeed(1, text, false);
    return document.querySelector('#altoCard1 button.type').getBoundingClientRect().top;
  };
  return [topAt(''), topAt('15.9 Mcycles/s · 1.00× real time · 17.1 ms/frame')];
})js";
const std::string RoomChecks::COMMAND_CHOSEN_IN_THE_CARD         = R"js(() => {
  const card = document.getElementById('altoCard1');
  const box  = selector => card.querySelector(selector).getBoundingClientRect();
  const type = box('button.type');
  return {
    label:       card.querySelector('.commands .label').textContent,
    text:        card.querySelector('.commands code').textContent,
    buttons:     card.querySelectorAll('button.type').length,
    monospace:   /mono/.test(getComputedStyle(card.querySelector('.commands code')).fontFamily),
    textUnder:   box('.commands code').top >= box('.commands .label').bottom - 1,
    atTheRight:  type.left >= box('.commands .choice').right,
    asHighAsTwo: type.top <= box('.commands .label').top && type.bottom >= box('.commands code').bottom
  };
})js";
const std::string RoomChecks::RECORD_INPUT_TO_THE_WORKERS        = R"js(() => {
  window.interimInput = [];
  const NativeWorker = window.Worker;
  window.Worker = class extends NativeWorker {
    postMessage(message, ...transfer) {
      if (message && ['keyDown', 'keyUp', 'mouseDown', 'mouseUp', 'mouseMoved', 'paste'].includes(message.kind)) {
        window.interimInput.push(message.kind);
      }
      return super.postMessage(message, ...transfer);
    }
  };
})js";
const std::string RoomChecks::ONE_ALTO                           = R"js(() => ({
  name:     document.getElementById('roomName').textContent,
  status:   document.getElementById('roomStatus').textContent,
  screens:  document.querySelectorAll('#roomScreens canvas').length,
  focused:  Module.roomFocused(),
  overview: document.getElementById('roomOverview').checkVisibility(),
  keyboard: document.activeElement.id
}))js";
const std::string RoomChecks::ALTOS_BEFORE_THEY_START             = R"js(() => {
  const screen = document.getElementById('altoScreen0');
  const box    = screen.getBoundingClientRect();
  return {
    status:  document.getElementById('roomStatus').textContent,
    splash:  screen.classList.contains('splash'),
    inView:  box.width > 0 && box.top >= 0 && box.bottom <= window.innerHeight,
    enabled: document.querySelectorAll('#altoCard0 button:not(.close):not([disabled])').length
  };
})js";
const std::string RoomChecks::SAY_THE_PACK_FILES                 = R"js(
HANDLERS.packFiles = function() {
  var filesIn = function(folder) {
    return Module.FS.readdir(folder).filter(function(name) { return !['.', '..', 'dev', 'proc', 'proms'].includes(name); }).flatMap(function(name) {
      return Module.FS.isDir(Module.FS.stat(folder + name).mode) ? filesIn(folder + name + '/') : [folder + name];
    });
  };
  postMessage({ kind: 'packFiles', files: filesIn('/') });
};)js";
const std::string RoomChecks::ASK_THE_PACK_FILES                 = R"js(() => new Promise(resolve => {
  WORKER_MESSAGES.packFiles = message => resolve(message.files);
  workers[0].postMessage({ kind: 'packFiles' });
}))js";
const std::string RoomChecks::GENERAL_HELP                       = R"js(() => {
  const part = document.querySelector('#roomPanel > details:last-child');
  const read = () => Array.from(part.querySelectorAll('#roomUsingInterim > details')).filter(section => section.checkVisibility()).map(section => section.querySelector('summary').textContent);
  document.getElementById('roomPanel').hidden = false;
  const folded = !part.open;
  part.open    = true;
  return { title: part.querySelector('summary').textContent, folded, sections: read(), drawing: part.querySelector('svg').checkVisibility(), helpOpen: document.querySelector('#roomPanel > details:nth-child(2)').open, text: part.textContent };
})js";
const std::string RoomChecks::GENERAL_HELP_IS_SHOWN              = "() => document.querySelector('#roomUsingInterim svg') !== null";
const std::string RoomChecks::BROWSER_EVENTS_ON_THE_SCREEN       = R"js(() => {
  const sent      = [];
  const clipboard = new DataTransfer();
  const taken     = event => !document.getElementById('altoScreen0').dispatchEvent(event);
  const init      = options => ({ bubbles: true, cancelable: true, ...options });
  clipboard.setData('text/plain', 'Hi');
  workerOf[0] = { postMessage: message => sent.push([message.kind, message.code || message.text || message.button, message.optionKey || false]) };
  return {
    taken: {
      key:           taken(new KeyboardEvent('keydown', init({ code: 'KeyA', key: 'a' }))),
      keyUp:         taken(new KeyboardEvent('keyup', init({ code: 'KeyA', key: 'a' }))),
      keysetKey:     taken(new KeyboardEvent('keydown', init({ code: 'F5', key: 'F5' }))),
      keyItLacks:    taken(new KeyboardEvent('keydown', init({ code: 'F12', key: 'F12' }))),
      pasteShortcut: taken(new KeyboardEvent('keydown', init({ code: 'KeyV', key: 'v', ctrlKey: true, metaKey: true }))),
      paste:         taken(new ClipboardEvent('paste', init({ clipboardData: clipboard }))),
      optionClick:   taken(new MouseEvent('mousedown', init({ button: 0, altKey: true }))),
      backButton:    taken(new MouseEvent('mousedown', init({ button: 3 }))),
      contextMenu:   taken(new MouseEvent('contextmenu', init({ button: 2 })))
    },
    sent
  };
})js";
const std::string RoomChecks::SHOWN_LOBBY_QUESTION               = R"js(() => {
  const question = document.getElementById('lobbyQuestion');
  if (question === null || !question.checkVisibility()) {
    return { shown: false };
  }
  const box = question.getBoundingClientRect();
  return {
    shown:     true,
    question:  question.querySelector('h2').textContent,
    warning:   question.querySelector('p').textContent,
    buttons:   Array.from(question.querySelectorAll('button, .button')).map(button => button.textContent),
    focused:   document.activeElement.textContent,
    inThePage: box.left >= 0 && box.top >= 0 && box.right <= window.innerWidth && box.bottom <= window.innerHeight
  };
})js";
const std::string RoomChecks::BACKGROUND_PATH                    = "restricted/backgrounds/parc.png";
const std::string RoomChecks::SHOWN_BACKGROUND                   = R"js(() => {
  const style  = getComputedStyle(document.getElementById('roomBackground'));
  const credit = document.getElementById('roomBackgroundCredit');
  const desk   = document.getElementById('roomScreens').getBoundingClientRect();
  return {
    color:  getComputedStyle(document.documentElement).backgroundColor,
    image:  style.backgroundImage.replace(/^url\("(.*)"\)$/, '$1').replace(new URL('.', location.href).href, ''),
    size:   style.backgroundSize,
    credit: credit.checkVisibility() ? credit.textContent : null,
    behind: document.elementFromPoint(desk.left + desk.width / 2, desk.top + desk.height / 2).id === 'roomScreens'
  };
})js";
const std::string RoomChecks::SHOWN_ORIGINS                      = R"js(() => {
  const origins = document.getElementById('roomOrigins');
  return {
    summary: origins.querySelector('summary').textContent,
    folded:  !origins.open,
    origins: Array.from(origins.querySelectorAll('li')).map(origin => [origin.querySelector('.name').textContent, origin.querySelector('a').textContent, origin.querySelector('a').target])
  };
})js";
const std::string RoomChecks::RECORD_PASTES_TO_THE_WORKERS       = R"js(() => {
  window.interimPastes = [];
  const NativeWorker = window.Worker;
  let made = 0;
  window.Worker = class extends NativeWorker {
    constructor(...options) {
      super(...options);
      this.interimIndex = made++;
    }
    postMessage(message, ...transfer) {
      if (message && message.kind === 'paste') {
        window.interimPastes.push({ worker: this.interimIndex, text: message.text });
      }
      return super.postMessage(message, ...transfer);
    }
  };
})js";

RoomChecks::RoomChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources()),
  _runs(tests.build().app("runs")),
  _rooms(tests.build().app("rooms"))
{
}

void RoomChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testRoomPageStartsEveryAltoOfTheRoomInTheOverview(report); });
  checks.add([this](Report& report) { testRoomPageFocusesTheAltoClickedAndGoesBackToTheOverview(report); });
  checks.add([this](Report& report) { testRoomPageFocusingClickOnlyFocuses(report); });
  checks.add([this](Report& report) { testRoomPageFetchesTheTridentPacksThatAreNotBlank(report); });
  checks.add([this](Report& report) { testRoomPageStartsTheAltosWithNoOtherFileThanTheRoom(report); });
  checks.add([this](Report& report) { testRoomPageRefusesTheUDPCable(report); });
  checks.add([this](Report& report) { testRoomPageShowsTheScreensAtWholePixelsWhenThereIsRoomForLessThanATenthAboveThem(report); });
  checks.add([this](Report& report) { testRoomPageTakesAClickBeforeTheRuntimeIsReady(report); });
  checks.add([this](Report& report) { testRoomPageShowsItsAltosWhileItFetchesTheirPROMs(report); });
  checks.add([this](Report& report) { testRoomPageForgetsThePackFilesOnceItsAltosHoldThem(report); });
  checks.add([this](Report& report) { testRoomPanelHasTheGeneralHelp(report); });
  checks.add([this](Report& report) { testRoomPageTakesFromTheBrowserOnlyWhatAnAltoTakes(report); });
  checks.add([this](Report& report) { testRoomPageSaysWhichScriptMakesThePackItCannotFetch(report); });
  checks.add([this](Report& report) { testRoomPageSaysWhatIsWrongWithTheRoom(report); });
  checks.add([this](Report& report) { testRoomPanelSaysWhereThePacksAndPROMsOfTheRoomComeFrom(report); });
  checks.add([this](Report& report) { testRoomPageShowsTheBackgroundOfTheRoom(report); });
  checks.add([this](Report& report) { testRoomPageShowsNoBackgroundOfTheRunsOfARoomThatSaysNone(report); });
  checks.add([this](Report& report) { testRoomPageRunsEachAltoInAWebWorkerOfItsOwn(report); });
  checks.add([this](Report& report) { testRoomPageTypesOnTheFocusedAlto(report); });
  checks.add([this](Report& report) { testRoomPageReleasesTheKeysLetGoOutOfThePage(report); });
  checks.add([this](Report& report) { testRoomPageAsksBeforeGoingBackToTheLobby(report); });
  checks.add([this](Report& report) { testRoomPageAsksForTheOnlyAltoOfARun(report); });
  checks.add([this](Report& report) { testRoomPageReleasesTheKeysHeldWhenItAsksForTheLobby(report); });
  checks.add([this](Report& report) { testRoomPageOpensTheCardOfAnAltoByItsTitle(report); });
  checks.add([this](Report& report) { testRoomPageTypesTheCommandOfACardOnItsAltoOnly(report); });
  checks.add([this](Report& report) { testRoomPageTypesTheCommandChosenInTheListOfACard(report); });
  checks.add([this](Report& report) { testRoomPageShowsOneAltoAlone(report); });
  checks.add([this](Report& report) { testRoomPageGoesAStopWithEachPinchOnTheTrackpad(report); });
  checks.add([this](Report& report) { testRoomPageMovesTheAltosWhenTheFocusChanges(report); });
  checks.add([this](Report& report) { testRoomPageKeepsTheInputOnTitlesAndCardsFromTheAlto(report); });
  checks.add([this](Report& report) { testRoomPageKeepsTheCommandsOfACardStillWhenItsSpeedShows(report); });
  checks.add([this](Report& report) { testRoomPageRunsTheAltosOnItsCableInOneWorker(report); });
  checks.add([this](Report& report) { testRoomPageStartsARunAsOneFocusedAlto(report); });
  checks.add([this](Report& report) { testRoomPageOffersTheOverviewInARoomOfTwo(report); });
  checks.add([this](Report& report) { testRoomPageTitlesEachAltoWithTheLabelOfTheRoom(report); });
  checks.add([this](Report& report) { testRoomPageShowsTheHelpOfTheRoom(report); });
  checks.add([this](Report& report) { testRoomPanelTypesOnTheAltoOfTheStep(report); });
  checks.add([this](Report& report) { testRoomPanelShowsTheHelpOfARun(report); });
  checks.add([this](Report& report) { testRoomPanelShowsTheHelpOfARoomWithoutATextOfItsOwn(report); });
  checks.add([this](Report& report) { testRoomPanelLeavesTheRoomItsSpaceOrCoversIt(report); });
  checks.add([this](Report& report) { testRoomPageShowsTheHelpTheRoomGivesAnAlto(report); });
}

JSON RoomChecks::shownBackgroundOf(const JSON& room, Report& report) const {
  const std::string splash = TestSite::readFile(_tests.build().app("splash.png"));
  const Room        page(_tests, "?room=rooms/photo.json", App::withoutPROMs({ { "**/rooms/photo.json", Route::fulfill(200, "application/json", room.stringify()) },
                                                                               { "**/" + BACKGROUND_PATH, Route::fulfill(200, "image/png", splash) } }));
  page.statusOnceSettled();
  page.checkNoPageErrors(report);
  return page.page().evaluate(SHOWN_BACKGROUND);
}

Device RoomChecks::windowJustAboveTheAlto(int devicePixels) const {
  const Room room(_tests);
  const int  screensHeight = static_cast<int>(room.page().evaluate("() => document.getElementById('roomScreens').clientHeight").asNumber());
  const int  panelWidth    = static_cast<int>(room.page().evaluate("() => document.getElementById('roomPanel').offsetWidth").asNumber());
  return Device::window(Room::WINDOW.width() + panelWidth, Room::WINDOW.height() - screensHeight + JUST_ABOVE_THE_ALTO_HEIGHT, devicePixels);
}

bool RoomChecks::areAtOnePointAPoint(const JSON& screens) {
  const std::vector<JSON>& all = screens.items();
  return all.size() == 2 && std::all_of(all.begin(), all.end(), [](const JSON& screen) { return screen["width"].asNumber() == 606 && screen["height"].asNumber() == 808; });
}

JSON RoomChecks::openCards(const Room& room) {
  return room.page().evaluate(OPEN_CARDS);
}

std::string RoomChecks::withoutBackquotes(const std::string& marked) {
  std::string plain = marked;
  plain.erase(std::remove(plain.begin(), plain.end(), '`'), plain.end());
  return plain;
}

JSON RoomChecks::codesOf(const std::string& marked) {
  JSON   codes = JSON::array({});
  size_t open  = marked.find('`');
  size_t close = marked.find('`', open + 1);
  while (open != std::string::npos && close != std::string::npos) {
    codes.add(marked.substr(open + 1, close - open - 1));
    open  = marked.find('`', close + 1);
    close = marked.find('`', open + 1);
  }
  return codes;
}

JSON RoomChecks::labelsOfCommands(const JSON& commands) {
  JSON labels = JSON::array({});
  for (const JSON& command : commands.items()) {
    labels.add(command["label"]);
  }
  return labels;
}

bool RoomChecks::isTheOnlyCard(const JSON& cards, int machine, const JSON& label, const JSON& given) {
  return cards.size() == 1 && cards[0]["card"] == JSON("altoCard" + std::to_string(machine)) && cards[0]["name"] == label && cards[0]["description"] == JSON(withoutBackquotes(given["description"].asString())) &&
         cards[0]["help"] == JSON(withoutBackquotes(given["help"].asString())) && cards[0]["helpCodes"] == codesOf(given["help"].asString()) && cards[0]["commands"] == labelsOfCommands(given["commands"]) &&
         cards[0]["disabled"] == JSON(0) && cards[0]["inTheRoom"] == JSON(true) && cards[0]["translucent"] == JSON(true);
}

JSON RoomChecks::focusOf(const Room& room) {
  return room.page().evaluate("() => ({ focused: Module.roomFocused(), overviewButton: document.getElementById('roomOverview').disabled })");
}

JSON RoomChecks::labelsOf(const JSON& room) {
  JSON labels = JSON::array({});
  for (const JSON& machine : room["machines"].items()) {
    labels.add(machine["label"]);
  }
  return labels;
}

bool RoomChecks::titlesAboveOrTurnedBesideTheirScreens(const JSON& shown, const JSON& labels) {
  const JSON& titles  = shown["titles"];
  const JSON& screens = shown["screens"];
  if (titles.size() != labels.size() || screens.size() != labels.size()) {
    return false;
  }
  for (size_t machine = 0; machine < labels.size(); machine++) {
    const JSON&  title  = titles[machine];
    const JSON&  screen = screens[machine];
    const bool   turned = title["turned"].asBoolean();
    const double right  = title["x"].asNumber() + title["width"].asNumber();
    const double bottom = title["y"].asNumber() + title["height"].asNumber();
    const bool   above  = std::abs(title["x"].asNumber() - screen["x"].asNumber()) <= 1 && bottom <= screen["y"].asNumber() && title["height"] == JSON(20) && title["width"].asNumber() <= screen["width"].asNumber() + 1;
    const bool   beside = std::abs(title["y"].asNumber() - screen["y"].asNumber()) <= 1 && right <= screen["x"].asNumber() && title["width"] == JSON(20) && title["height"].asNumber() <= screen["height"].asNumber() + 1;
    if (title["text"] != labels[machine] || !(turned ? beside : above)) {
      return false;
    }
  }
  return true;
}

bool RoomChecks::hasThinBorder(const JSON& screen) {
  const std::string& border = screen["border"].asString();
  return App::endsWith(border, "1px") || border.find("0px 0px 0px 1px") != std::string::npos;
}

JSON RoomChecks::withHelpOnMachine(const JSON& room, size_t helped, const std::string& help) {
  JSON machines = JSON::array({});
  for (size_t machine = 0; machine < room["machines"].size(); machine++) {
    JSON given = room["machines"][machine];
    if (machine == helped) {
      given.set("help", help);
    }
    machines.add(given);
  }
  JSON guided = room;
  guided.set("machines", machines);
  return guided;
}

bool RoomChecks::skipsWithoutTheTwoStations(Report& report, const std::string& what) const {
  if (Room::hasItsRuns(_tests.build(), "two-stations.json")) {
    return false;
  }
  report.log("SKIP room: " + what + " (no PROMs or diag.dsk in " + _resources.folder() + "/restricted)");
  return true;
}

void RoomChecks::testRoomPageStartsEveryAltoOfTheRoomInTheOverview(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the music-xmsmall room starts its Alto I and its Alto II XM")) {
    return;
  }
  const Room room(_tests);
  const JSON status = room.statusOnceSettled();
  const JSON name   = room.page().evaluate("() => document.getElementById('roomName') === null ? null : document.getElementById('roomName').textContent");
  JSON       shown  = JSON::object({ { "name", name } });
  shown.set("status", status);
  report.check("room: room.html?room=rooms/music-xmsmall.json shows the room's name and starts it", name == JSON("Alto I Music and Alto II Smalltalk-76 (music-xmsmall)") && status == JSON("Running."), shown.stringify());
  std::vector<std::string> fetched;
  for (const std::string& request : room.page().requests()) {
    if (request.find("/ROM/") != std::string::npos || App::endsWith(request, ".dsk")) {
      fetched.push_back(request);
    }
  }
  const std::vector<std::string> wanted  = { "/ROM/AltoI/00_23.BIN", "/ROM/AltoII/U55", "/Disks/music.dsk", "/Disks/xmsmall.dsk" };
  const bool                     allThem = std::all_of(wanted.begin(), wanted.end(), [&fetched](const std::string& wantedFile) {
    return std::any_of(fetched.begin(), fetched.end(), [&wantedFile](const std::string& request) { return App::endsWith(request, wantedFile); });
  });
  report.check("room: the page fetches the PROMs of each kind of Alto of the room, the Alto I's and the Alto II's, and the packs of each machine's run", allThem, BrowserTests::json(fetched));
  const JSON boxes      = room.screenBoxes();
  const bool sideBySide = boxes.size() == 2 && boxes[0]["size"] == JSON("606x808") && boxes[1]["size"] == JSON("606x808") && boxes[0]["width"] == boxes[1]["width"] && boxes[0]["height"] == boxes[1]["height"] &&
                          boxes[0]["y"] == boxes[1]["y"] && boxes[1]["x"].asNumber() > boxes[0]["x"].asNumber() + boxes[0]["width"].asNumber() && boxes[0]["width"].asNumber() > 300;
  report.check("room: the page shows one canvas of the Alto screen for each Alto of the room, both as big, side by side, in the overview of a 1280 by 800 window", sideBySide, boxes.stringify());
  const JSON before = room.cycles();
  room.page().waitForTimeout(Room::RUNNING_MILLIS);
  const JSON after  = room.cycles();
  const JSON halts  = room.page().evaluate("() => window.interimHalts");
  JSON       ran    = JSON::object({ { "before", before } });
  ran.set("after", after);
  ran.set("halts", halts);
  report.check("room: both Altos run, their cycles growing, and neither halts", after[0].asNumber() > before[0].asNumber() && after[1].asNumber() > before[1].asNumber() && halts.size() == 0, ran.stringify());
  const JSON corners = room.page().evaluate(App::SCREEN_CORNERS);
  report.check("room: shows the screens of the Altos with square corners", corners.stringify() == R"json(["0px"])json", corners.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageFocusesTheAltoClickedAndGoesBackToTheOverview(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "a click on an Alto of the overview focuses it")) {
    return;
  }
  const Room room(_tests, Room::MUSIC_XMSMALL_ROOM, {}, { { App::RECORD_POINTER_LOCK_REQUESTS, JSON() } });
  room.statusOnceSettled();
  const JSON overview = focusOf(room);
  report.check("room: the page starts in the overview, no Alto focused, its Overview button disabled", overview["focused"] == JSON(-1) && overview["overviewButton"] == JSON(true), overview.stringify());
  room.clickTheMiddleOf(room.screenBoxes()[1]);
  const JSON boxes   = room.screenBoxes();
  JSON       focused = focusOf(room);
  focused.set("locks", room.page().evaluate("() => window.interimPointerLockRequests"));
  const bool bigAndThumbnail = boxes.size() == 2 && boxes[1]["height"].asNumber() > 1.4 * boxes[0]["height"].asNumber() && boxes[0]["x"].asNumber() > boxes[1]["x"].asNumber() + boxes[1]["width"].asNumber();
  JSON       shown           = JSON::object({ { "focused", focused } });
  shown.set("boxes", boxes);
  report.check("room: a click on the second Alto of the overview focuses it: it is shown big, the first as a thumbnail in the strip on its right, and the Overview button is enabled; the click does not lock the pointer",
               focused["focused"] == JSON(1) && focused["overviewButton"] == JSON(false) && bigAndThumbnail && focused["locks"].size() == 0, shown.stringify());
  const bool speedShown = room.page().waitedForFunction("pattern => Array.from(document.querySelectorAll('.altoCard .speed')).every(speed => new RegExp(pattern).test(speed.textContent))", App::SPEED_TEXT, App::SPEED_TIMEOUT_MILLIS);
  report.check("room: the card of each Alto shows its speed", speedShown, JSON(room.page().textContent("#altoCard1 .speed")).stringify());
  room.clickTheMiddleOf(boxes[1]);
  const JSON locks = room.page().evaluate("() => window.interimPointerLockRequests");
  report.check("room: a click on the focused Alto locks the pointer to its screen, so the Alto takes the mouse", locks.stringify() == R"(["altoScreen1"])", locks.stringify());
  room.clickTheMiddleOf(boxes[0]);
  const JSON moved = room.page().evaluate("() => Module.roomFocused()");
  report.check("room: a click on the thumbnail of the other Alto moves the focus to it", moved == JSON(0), moved.stringify());
  room.page().click("#roomOverview");
  JSON back = JSON::object({ { "focused", room.page().evaluate("() => Module.roomFocused()") } });
  back.set("boxes", room.screenBoxes());
  report.check("room: the Overview button goes back to the overview: no Alto focused, both screens as big again",
               back["focused"] == JSON(-1) && back["boxes"][0]["width"] == back["boxes"][1]["width"] && back["boxes"][0]["height"] == back["boxes"][1]["height"], back.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageFocusingClickOnlyFocuses(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the click that focuses an Alto only focuses it")) {
    return;
  }
  const Room room(_tests, Room::MUSIC_XMSMALL_ROOM, {}, { { App::RECORD_POINTER_LOCK_REQUESTS, JSON() } });
  room.statusOnceSettled();
  room.page().evaluate(RECORD_MOUSE_UPS_AFTER_THE_PAGE);
  const JSON focusing = room.page().evaluate(PRESS_AND_RELEASE_IN_THE_MIDDLE_OF, "altoScreen1");
  report.check("room: the click that focuses an Alto only focuses it, even when its click lands on the focused screen: no pointer lock, and its release does not reach the Alto",
               focusing["focused"] == JSON(1) && focusing["locks"].size() == 0 && focusing["mouseUps"] == JSON(0), focusing.stringify());
  const JSON locking = room.page().evaluate(PRESS_AND_RELEASE_IN_THE_MIDDLE_OF, "altoScreen1");
  report.check("room: the next click on the focused Alto locks the pointer to its screen, and its release reaches the Alto",
               locking["focused"] == JSON(1) && locking["locks"].stringify() == R"(["altoScreen1"])" && locking["mouseUps"] == JSON(1), locking.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageFetchesTheTridentPacksThatAreNotBlank(Report& report) const {
  if (!_resources.bootXMSMALL()) {
    report.log("SKIP room: fetches the Trident packs of a run that are not blank (no PROMs or xmsmall.dsk in " + _resources.folder() + "/restricted/contralto2)");
    return;
  }
  const JSON               tridentRoom = JSON::parse(R"json({"name":"Trident room","machines":[{"label":"Trident","drive0":null,"trident0":"blank T-80","trident1":"disks/trident/test.dsk80"}]})json");
  const Room               room(_tests, "?room=rooms/trident.json", { { "**/rooms/trident.json", App::servedRun(tridentRoom) }, { "**/restricted/disks/trident/test.dsk80.gz", App::servedT80Image() } });
  const JSON               status      = room.statusOnceSettled();
  std::vector<std::string> packs;
  for (const std::string& request : room.page().requests()) {
    if (request.find("/restricted/disks/trident/") != std::string::npos) {
      packs.push_back(request);
    }
  }
  JSON got = JSON::object({ { "status", status } });
  got.set("packs", JSON::parse(BrowserTests::json(packs)));
  report.check("room: a room starts an Alto with Trident drives with the compressed image it fetches of each pack that is not blank", status.asString().rfind("Running.", 0) == 0 && BrowserTests::json(packs) == R"(["/app/restricted/disks/trident/test.dsk80.gz"])", got.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageShowsItsAltosWhileItFetchesTheirPROMs(Report& report) const {
  const Room room(_tests, Room::XMSMALL_RUN, { { "**/ROM/AltoII/*", Route::neverAnswered() } });
  room.page().waitedForFunction("() => document.getElementById('altoScreen0') !== null", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON shown = room.page().evaluate(ALTOS_BEFORE_THEY_START);
  report.check("room: while the page fetches the PROMs of its Altos it shows their screens, with the Interim splash, and their cards, with no button that needs an Alto running",
               shown.stringify() == R"json({"status":"Fetching the PROMs and the packs ...","splash":true,"inView":true,"enabled":0})json", shown.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageForgetsThePackFilesOnceItsAltosHoldThem(Report& report) const {
  if (!_resources.bootXMSMALL()) {
    report.log("SKIP room: forgets the pack files once its Altos hold them (no PROMs or xmsmall.dsk in " + _resources.folder() + "/restricted/contralto2)");
    return;
  }
  const std::string worker  = TestSite::readFile(_tests.build().app("room-worker.js")) + SAY_THE_PACK_FILES;
  const JSON        trident = JSON::parse(R"json({"machines":[{"label":"One","drive0":"contralto2/Disks/xmsmall.dsk","trident1":"disks/trident/test.dsk80"},{"label":"Two","hostAddress":"102","drive0":"contralto2/Disks/xmsmall.dsk"}]})json");
  const Room        room(_tests, "?room=rooms/trident.json", { { "**/rooms/trident.json", App::servedRun(trident) }, { "**/room-worker.js", Route::fulfill(200, "text/javascript", worker) }, { "**/restricted/disks/trident/test.dsk80.gz", App::servedT80Image() } });
  room.statusOnceSettled();
  const JSON files = room.page().evaluate(ASK_THE_PACK_FILES);
  report.check("room: once the Altos of a Worker hold their packs, Diablo and Trident, their files leave its memory", files.stringify() == "[]", files.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPanelHasTheGeneralHelp(Report& report) const {
  const Room desktop(_tests, "");
  desktop.page().waitedForFunction(GENERAL_HELP_IS_SHOWN, JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON shown = desktop.page().evaluate(GENERAL_HELP);
  report.check("room: the last part of the panel, folded until the user opens it, is the general help, with the drawing of the Alto's keyboard and only what is for the web",
               shown["title"] == JSON("Using Interim") && shown["folded"] == JSON(true) && shown["drawing"] == JSON(true) &&
               shown["sections"] == JSON::array({ "Start", "Keyboard", "Mouse", "Touch screen", "Keyset", "Several Altos", "Keep your work" }), shown.stringify());
  report.check("room: opening the general help folds the help of the room, which leaves it its space", shown["helpOpen"] == JSON(false), shown.stringify());
  report.check("room: the general help says what captures and releases the mouse, and how a finger moves it",
               shown["text"].asString().find("the Alto takes the mouse. Esc gives it back") != std::string::npos && shown["text"].asString().find("Drag a finger anywhere on the screen to move the cursor") != std::string::npos, shown.stringify());
  desktop.checkNoPageErrors(report);
  const Room phone(_tests, "", {}, {}, Device::IPHONE_15_PORTRAIT);
  const JSON opening = phone.page().evaluate("() => ({ status: document.getElementById('roomStatus').textContent, panel: document.getElementById('roomOpen').checkVisibility() })");
  const auto fetched = phone.page().requests();
  report.check("room: the page with no room or run says to choose one in the Lobby or to open one from the computer in Info, which is open also on a phone, and fetches no PROM nor pack",
               opening.stringify() == R"json({"status":"No room: choose one in the Lobby, or open one from your computer in Info.","panel":true})json" && std::none_of(fetched.begin(), fetched.end(), [](const std::string& request) { return request.find("restricted/") != std::string::npos; }), opening.stringify());
  phone.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageTakesFromTheBrowserOnlyWhatAnAltoTakes(Report& report) const {
  const Room room(_tests, Room::XMSMALL_RUN, { { "**/ROM/AltoII/*", Route::neverAnswered() } });
  room.page().waitedForFunction("() => document.getElementById('altoScreen0') !== null", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON events = room.page().evaluate(BROWSER_EVENTS_ON_THE_SCREEN);
  report.check("room: the focused Alto takes from the browser its keys, its keyset keys, a pasted text, its mouse buttons and the context menu, and leaves it the keys and buttons the Alto lacks and the paste shortcut",
               events["taken"].stringify() == R"json({"key":true,"keyUp":true,"keysetKey":true,"keyItLacks":false,"pasteShortcut":false,"paste":true,"optionClick":true,"backButton":false,"contextMenu":true})json", events["taken"].stringify());
  report.check("room: the page sends the focused Alto the code of a key, the text of a paste and the button of a click, with its Option key",
               events["sent"].stringify() == R"json([["keyDown","KeyA",false],["keyUp","KeyA",false],["keyDown","F5",false],["paste","Hi",false],["mouseDown",0,true]])json", events["sent"].stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageSaysWhichScriptMakesThePackItCannotFetch(Report& report) const {
  if (!_resources.bootXMSMALL()) {
    report.log("SKIP room: says which script makes the pack it cannot fetch (no PROMs or xmsmall.dsk in " + _resources.folder() + "/restricted/contralto2)");
    return;
  }
  const JSON ivyRoom = JSON::parse(R"json({"name":"Ivy room","machines":[{"label":"Ivy","drive0":null,"trident0":"disks/trident/ivy.dsk300"}]})json");
  const Room room(_tests, "?room=rooms/ivy.json", { { "**/rooms/ivy.json", App::servedRun(ivyRoom) }, { "**/restricted/disks/trident/ivy.dsk300.gz", Route::notFound() } });
  const JSON status = room.statusOnceSettled();
  report.check("room: a room that cannot fetch the pack of Ivy, which no archive has, says which script builds it",
               !status.isNull() && status.asString().rfind("Not started: cannot fetch the pack restricted/disks/trident/ivy.dsk300.gz (", 0) == 0 && App::endsWith(status.asString(), "). Run ./build-ivy-pack.sh and then ./serve-wasm.sh again."), status.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageStartsTheAltosWithNoOtherFileThanTheRoom(Report& report) const {
  if (!_resources.bootXMSMALL()) {
    report.log("SKIP room: starts its Altos with no other file than the room (no PROMs or xmsmall.dsk in " + _resources.folder() + "/restricted/contralto2)");
    return;
  }
  const JSON  two      = JSON::parse(R"json({"name":"Two","machines":[{"label":"One","drive0":"contralto2/Disks/xmsmall.dsk"},
                                           {"label":"Two","drive0":"contralto2/Disks/xmsmall.dsk","controlRAM":"3K","description":"Smalltalk-76","help":"Type `?`","commands":[{"label":"List the files","text":"?"}]}]})json");
  const Room  room(_tests, "?room=rooms/two.json", { { "**/rooms/two.json", App::servedRun(two) } });
  const JSON  status   = room.statusOnceSettled();
  const auto& requests = room.page().requests();
  const auto  packs    = std::count_if(requests.begin(), requests.end(), [](const std::string& request) { return App::endsWith(request, "restricted/contralto2/Disks/xmsmall.dsk"); });
  const bool  noRun    = std::none_of(requests.begin(), requests.end(), [](const std::string& request) { return request.find("/runs/") != std::string::npos; });
  const bool  running  = room.page().waitedForFunction("() => Module.roomCycles(0) > 0 && Module.roomCycles(1) > 0", JSON(), App::STATUS_TIMEOUT_MILLIS);
  JSON        got      = JSON::object({ { "status", status }, { "running", running }, { "noRun", noRun } });
  got.set("packs", JSON((int) packs));
  report.check("room: the page starts its Altos with no other file than the room, fetching no run file, and fetches once the pack both name",
               status == JSON("Running.") && running && noRun && packs == 1, got.stringify());
  room.clickTheMiddleOf(room.screenBoxes()[1]);
  room.page().click("#altoTitle1 .name");
  const JSON shown = openCards(room);
  report.check("room: the card of an Alto shows the description, the help and the command the room says of it", isTheOnlyCard(shown, 1, "Two", two["machines"][1]), shown.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageRefusesTheUDPCable(Report& report) const {
  const Room room(_tests, "?room=rooms/udp.json", { { "**/rooms/udp.json", Route::fulfill(200, "application/json", R"json({"machines":[{"label":"Out","drive0":null,"ethernet":"udp"}]})json") } });
  const JSON status = room.statusOnceSettled();
  report.check("room: the page refuses the UDP cable in an Alto of the room, as in a run file",
               status == JSON("Not started: machine 1 of the room rooms/udp.json says ethernet \"udp\": a browser has no UDP, so the web cannot plug its Alto into the UDP cable"), status.stringify());
  const Room run(_tests, "?room=runs/udp.json", { { "**/runs/udp.json", Route::fulfill(200, "application/json", R"json({"drive0":null,"ethernet":"udp"})json") } });
  const JSON said = run.statusOnceSettled();
  report.check("room: the page refuses the UDP cable in a run file, naming the run",
               said == JSON("Not started: the run runs/udp.json says ethernet \"udp\": a browser has no UDP, so the web cannot plug its Alto into the UDP cable"), said.stringify());
}

void RoomChecks::testRoomPageShowsTheScreensAtWholePixelsWhenThereIsRoomForLessThanATenthAboveThem(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the screens show whole pixels for each Alto point when their frames are less than a tenth above them")) {
    return;
  }
  for (const int devicePixels : { 1, 2 }) {
    const Room room(_tests, Room::MUSIC_XMSMALL_ROOM, {}, {}, windowJustAboveTheAlto(devicePixels));
    room.statusOnceSettled();
    const JSON screens = room.page().evaluate(TITLES_AND_SCREENS)["screens"];
    report.check("room: in an overview with room for less than a tenth above the Alto screen, at " + std::to_string(devicePixels) + " device pixels per CSS pixel, each canvas shows the Alto pixel for pixel, so the stippled grays keep their pattern",
                 areAtOnePointAPoint(screens), screens.stringify());
    room.checkNoPageErrors(report);
  }
}

void RoomChecks::testRoomPageTakesAClickBeforeTheRuntimeIsReady(Report& report) const {
  const auto page = _tests.newPage(Room::WINDOW, "none");
  page->route("**/InterimAppEmscripten.js", Route::held());
  page->goTo(Room::ROOM_PAGE);
  page->waitForFunction("() => document.getElementById('roomScreens') !== null && window.interimHalts !== undefined");
  page->click("#roomScreens");
  page->site().release();
  page->waitForFunction("() => window.interimReady === true");
  report.check("room: a click where the screens go, before the runtime is ready, does nothing: no page errors", page->errors().empty(), BrowserTests::json(page->errors()));
}

void RoomChecks::testRoomPageSaysWhatIsWrongWithTheRoom(Report& report) const {
  const Room room(_tests, "?room=rooms/nowhere.json", App::withoutPROMs({ { "**/rooms/nowhere.json", Route::fulfill(200, "application/json", NO_DRIVE_ROOM) } }));
  const JSON status = room.statusOnceSettled();
  report.check("room: the page says why it cannot start a room whose Alto is not a run, in the words of RunJSON",
               status == JSON("Not started: machine 2 of the room rooms/nowhere.json has no drive0: it names the pack of drive 0, or null"), status.stringify());
  const Room unreadable(_tests, "?room=rooms/broken.json", { { "**/rooms/broken.json", Route::fulfill(200, "application/json", R"json({"name": "Broken", "machines": []})json") } });
  const JSON said = unreadable.statusOnceSettled();
  report.check("room: the page says what RoomJSON refuses in a room file", !said.isNull() && said.asString().rfind("Not started: ", 0) == 0 && said.asString().find("rooms/broken.json") != std::string::npos, said.stringify());
  const Room run(_tests, "?room=runs/nowhere.json", { { "**/runs/nowhere.json", Route::fulfill(200, "application/json", R"json({"drive0": null, "controlRAM": "2K"})json") } });
  const JSON refused = run.statusOnceSettled();
  report.check("room: the page says what RunJSON refuses in a run file, in its words", refused == JSON("Not started: the run runs/nowhere.json says controlRAM \"2K\": it is \"1K\" or \"3K\""), refused.stringify());
  const Room none(_tests, "");
  const JSON noRoom = none.statusOnceSettled();
  report.check("room: the page with no room says so", noRoom == JSON("No room: choose one in the Lobby, or open one from your computer in Info."), noRoom.stringify());
  std::vector<std::string> errors = room.page().errors();
  for (const Room* other : { &unreadable, &run, &none }) {
    const std::vector<std::string> more = other->page().errors();
    errors.insert(errors.end(), more.begin(), more.end());
  }
  report.check("room: no page errors", errors.empty(), BrowserTests::json(errors));
}

void RoomChecks::testRoomPanelSaysWhereThePacksAndPROMsOfTheRoomComeFrom(Report& report) const {
  const std::string room = R"json({"name":"Editors","machines":[{"label":"One","system":"Alto I","drive0":"disks/diablo/good/gypsy.dsk"},{"label":"Two","drive0":"contralto2/Disks/games.dsk"},{"label":"Three","drive0":"contralto2/Disks/games.dsk"}]})json";
  const Room        page(_tests, "?room=rooms/editors.json", App::withoutPROMs({ { "**/rooms/editors.json", Route::fulfill(200, "application/json", room) } }));
  page.statusOnceSettled();
  const JSON shown = page.page().evaluate(SHOWN_ORIGINS);
  report.check("room: the panel says, folded, where each pack of the room and the PROMs of its Altos come from, each once, with the site linked in a tab of its own",
               shown == JSON::parse(R"json({"summary":"Where its packs and PROMs come from","folded":true,"origins":[["gypsy.dsk","Computer History Museum: PARC archive","_blank"],["games.dsk","ContrAlto 2","_blank"],["PROMs of the Alto I","ContrAlto 2","_blank"],["PROMs of the Alto II XM","ContrAlto 2","_blank"]]})json"), shown.stringify());
  page.page().click("#roomOrigins summary");
  const JSON open = page.page().evaluate("() => Array.from(document.querySelectorAll('#roomPanel > details[open] > summary')).map(summary => summary.textContent)");
  report.check("room: unfolding where the packs come from folds Help, which leaves it the space", open == JSON::array({ "Info", "Where its packs and PROMs come from" }), open.stringify());
  page.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageShowsTheBackgroundOfTheRoom(Report& report) const {
  const JSON machines = JSON::parse(R"json([{"label":"One","backgroundColor":"#24483e","backgroundImage":"backgrounds/green.png","backgroundCredit":"Green","drive0":null},{"label":"Two","backgroundColor":"#24483e","backgroundImage":"backgrounds/green.png","backgroundCredit":"Green","drive0":null}])json");
  const JSON shown    = shownBackgroundOf(JSON::object({ { "name", "Photo" }, { "backgroundColor", "#f3ead2" }, { "backgroundImage", BACKGROUND_PATH }, { "backgroundFit", "fit" }, { "backgroundCredit", "PARC, 2006 <b>" }, { "machines", machines } }), report);
  report.check("room: the page shows the backgroundImage of the room behind its Altos over its backgroundColor, as its backgroundFit says, with its backgroundCredit",
               shown["color"] == JSON("rgb(243, 234, 210)") && shown["image"] == JSON(BACKGROUND_PATH) && shown["size"] == JSON("contain") && shown["credit"] == JSON("PARC, 2006 <b>") && shown["behind"] == JSON(true), shown.stringify());
}

void RoomChecks::testRoomPageShowsNoBackgroundOfTheRunsOfARoomThatSaysNone(Report& report) const {
  const JSON shown = shownBackgroundOf(JSON::parse(R"json({"name":"Plain","machines":[{"label":"One","backgroundColor":"#24483e","backgroundImage":"backgrounds/green.png","backgroundCredit":"Green","drive0":null},{"label":"Two","backgroundColor":"#24483e","backgroundImage":"backgrounds/green.png","backgroundCredit":"Green","drive0":null}]})json"), report);
  report.check("room: the page of a room with no background is black, with no image nor credit, whatever its Altos say",
               shown["color"] == JSON("rgb(0, 0, 0)") && shown["image"] == JSON("none") && shown["credit"].isNull(), shown.stringify());
}

void RoomChecks::testRoomPageRunsEachAltoInAWebWorkerOfItsOwn(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "each Alto of the music-xmsmall room runs in a Web Worker of its own")) {
    return;
  }
  const Room                     room(_tests);
  const JSON                     status  = room.statusOnceSettled();
  const std::vector<std::string> workers = room.page().workers();
  const bool                     inRoom  = std::all_of(workers.begin(), workers.end(), [](const std::string& worker) { return App::endsWith(worker, "/room-worker.js"); });
  JSON                           shown   = JSON::object({ { "status", status } });
  shown.set("workers", JSON::parse(BrowserTests::json(workers)));
  report.check("room: the page runs each Alto of a room with no cable in a Web Worker of its own, two for music-xmsmall, and starts them", status == JSON("Running.") && workers.size() == 2 && inRoom, shown.stringify());
  const JSON before = room.cycles();
  room.page().waitForTimeout(Room::RUNNING_MILLIS);
  const JSON after  = room.cycles();
  const JSON drawn  = room.page().evaluate("() => Array.from(document.querySelectorAll('#roomScreens canvas')).map(canvas => !canvas.classList.contains('splash'))");
  const bool all    = std::all_of(drawn.items().begin(), drawn.items().end(), [](const JSON& one) { return one.asBoolean(); });
  JSON       ran    = JSON::object({ { "before", before } });
  ran.set("after", after);
  ran.set("drawn", drawn);
  report.check("room: the page draws the frames its Workers send on each Alto's canvas, and counts the cycles they run", after[0].asNumber() > before[0].asNumber() && after[1].asNumber() > before[1].asNumber() && all, ran.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageTypesOnTheFocusedAlto(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "a ? typed on the focused Alto reaches it")) {
    return;
  }
  const Room room(_tests);
  room.statusOnceSettled();
  room.page().waitedForFunction("cycles => Module.roomCycles(1) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  room.clickTheMiddleOf(room.screenBoxes()[1]);
  const JSON rows   = JSON::array({ "altoScreen1", App::ABOVE_PROMPT.top, App::ABOVE_PROMPT.bottom });
  const JSON before = room.page().evaluate(BLACK_POINTS_OF, rows);
  AltoKeyboard(room.page()).typeShifted("Slash");
  room.page().waitedForFunction(BLACK_POINTS_OF, rows, ANSWER_TIMEOUT_MILLIS);
  const JSON after = room.page().evaluate(BLACK_POINTS_OF, rows);
  JSON       shown = JSON::object({ { "before", before } });
  shown.set("after", after);
  report.check("room: a ? typed on the focused Alto II of the room reaches its Executive, which answers on its screen", before == JSON(0) && after.asNumber() > 0, shown.stringify());
  room.checkNoPageErrors(report);
}

double RoomChecks::answerTo(const Room& room, const std::string& keys) {
  const JSON   rows   = JSON::array({ "altoScreen1", App::ABOVE_PROMPT.top, App::ABOVE_PROMPT.bottom });
  const double before = room.page().evaluate(BLACK_POINTS_OF, rows).asNumber();
  room.page().evaluate(keys);
  App::waitForTheAnswerOf(room.page(), 1);
  return room.page().evaluate(BLACK_POINTS_OF, rows).asNumber() - before;
}

void RoomChecks::testRoomPageReleasesTheKeysLetGoOutOfThePage(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "a Shift let go out of the page is released on the focused Alto")) {
    return;
  }
  const Room room(_tests);
  room.statusOnceSettled();
  room.page().waitedForFunction("cycles => Module.roomCycles(1) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  room.clickTheMiddleOf(room.screenBoxes()[1]);
  room.page().evaluate(SHIFT_DOWN_AND_LEAVE);
  const double left = answerTo(room, SLASH_WITH_SHIFT);
  report.check("room: the page releases the keys held on the focused Alto when it loses the focus, so Shift let go in another window does not turn the next / into the ? its Executive answers", left == 0, JSON(left).stringify());
  room.page().evaluate(SHIFT_DOWN);
  const double unseen = answerTo(room, SLASH_WITHOUT_SHIFT);
  report.check("room: the page releases Shift on the focused Alto when an event says it is up, as after a screenshot's Cmd+Shift+4 that keeps the focus, so the next / is a / to its Executive", unseen == 0, JSON(unseen).stringify());
  room.page().evaluate(SHIFT_DOWN);
  const double held = answerTo(room, SLASH_WITH_SHIFT);
  report.check("room: the page keeps Shift down on the focused Alto while its events say it is, so a / typed with it is the ? its Executive answers", held > 0, JSON(held).stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageAsksBeforeGoingBackToTheLobby(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the Lobby button asks before it switches the Altos off")) {
    return;
  }
  const Room room(_tests);
  room.statusOnceSettled();
  room.clickTheMiddleOf(room.screenBoxes()[1]);
  room.page().click("#roomLobby");
  const JSON asked = room.page().evaluate(SHOWN_LOBBY_QUESTION);
  report.check("room: the Lobby button of a room asks, with the texts of the iOS app, before it switches its Altos off, and Return cancels",
               asked.stringify() == R"json({"shown":true,"question":"Back to the lobby?","warning":"The Altos are switched off, and whatever they had in memory is lost.","buttons":["Cancel","Back to the lobby"],"focused":"Cancel","inThePage":true})json", asked.stringify());
  room.page().click("#lobbyCancel");
  const bool toTheAlto = room.page().waitedForFunction("() => document.activeElement.id === 'roomScreens'", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON cancelled = room.page().evaluate("() => ({ asking: document.getElementById('lobbyQuestion').checkVisibility(), page: location.pathname, status: document.getElementById('roomStatus').textContent })");
  report.check("room: Cancel keeps the Altos running and gives the keyboard back to the focused one",
               toTheAlto && cancelled.stringify() == R"json({"asking":false,"page":"/app/room.html","status":"Running."})json", cancelled.stringify());
  room.page().click("#roomLobby");
  room.page().click("#lobbyConfirmation");
  const bool inTheLobby = room.page().waitedForFunction("() => location.pathname === '/app/'", JSON(), App::STATUS_TIMEOUT_MILLIS);
  report.check("room: Back to the lobby goes to it", inTheLobby, room.page().evaluate("() => location.pathname").stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageAsksForTheOnlyAltoOfARun(Report& report) const {
  if (!_resources.bootXMSMALL()) {
    report.log("SKIP room: the Lobby button of a run asks for its only Alto (no PROMs or xmsmall.dsk in " + _resources.folder() + "/restricted/contralto2)");
    return;
  }
  const Room phone(_tests, Room::XMSMALL_RUN, {}, {}, Device::IPHONE_15_PORTRAIT);
  phone.statusOnceSettled();
  phone.page().click("#roomLobby");
  const JSON asked = phone.page().evaluate(SHOWN_LOBBY_QUESTION);
  report.check("room: the Lobby button of a run says that its only Alto is switched off, whole on a phone",
               asked["warning"] == JSON("The Alto is switched off, and whatever it had in memory is lost.") && asked["inThePage"] == JSON(true), asked.stringify());
  phone.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageReleasesTheKeysHeldWhenItAsksForTheLobby(Report& report) const {
  if (!_resources.bootXMSMALL()) {
    report.log("SKIP room: releases the keys held when it asks for the lobby (no PROMs or xmsmall.dsk in " + _resources.folder() + "/restricted/contralto2)");
    return;
  }
  const Room room(_tests, Room::XMSMALL_RUN);
  room.statusOnceSettled();
  const JSON sent = room.page().evaluate(R"js(() => {
    const sent  = [];
    workerOf[0] = { postMessage: message => sent.push(message.kind) };
    document.getElementById('roomLobby').click();
    return sent;
  })js");
  report.check("room: the page releases the keys held on the focused Alto when it asks to go back to the lobby, as the question takes the keyboard", sent.stringify() == R"(["releaseAll"])", sent.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageOpensTheCardOfAnAltoByItsTitle(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the title of an Alto opens its card")) {
    return;
  }
  const JSON music = Room::musicAndXmsmall(_tests.build());
  const JSON given = music["machines"];
  const Room room(_tests);
  room.statusOnceSettled();
  const JSON closed = openCards(room);
  room.page().click("#altoTitle0 .name");
  const JSON first   = openCards(room);
  const JSON focused = room.page().evaluate("() => Module.roomFocused()");
  report.check("room: a click on the title of an Alto of the overview opens its card, translucent, whole over the room, with its name, machine, description, help and a list of its commands, and focuses no Alto",
               closed.size() == 0 && isTheOnlyCard(first, 0, given[0]["label"], given[0]) && focused == JSON(NOT_FOCUSED), JSON::object({ { "closed", closed }, { "first", first }, { "focused", focused } }).stringify());
  room.page().click("#altoCard0 .close");
  room.clickTheMiddleOf(room.screenBoxes()[0]);
  room.page().click("#altoTitle1 .name");
  const JSON second = openCards(room);
  const JSON kept   = room.page().evaluate("() => ({ focused: Module.roomFocused(), keyboard: document.activeElement.id })");
  report.check("room: the card of another Alto opens with the focus and the keyboard still on the focused one", isTheOnlyCard(second, 1, given[1]["label"], given[1]) && kept == JSON::object({ { "focused", 0 }, { "keyboard", "roomScreens" } }),
               JSON::object({ { "second", second }, { "kept", kept } }).stringify());
  room.page().click("#altoTitle0 .name");
  const JSON moved = openCards(room);
  room.page().click("#altoCard0 .close");
  const JSON none = openCards(room);
  report.check("room: one card is open at a time, and its × closes it", moved.size() == 1 && moved[0]["card"] == JSON("altoCard0") && none.size() == 0, JSON::object({ { "moved", moved }, { "none", none } }).stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageTypesTheCommandOfACardOnItsAltoOnly(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "a command of a card is typed on its Alto only")) {
    return;
  }
  const JSON listing = JSON::parse(R"json({"machines":[{"label":"Alto I","system":"Alto I","drive0":"contralto2/Disks/music.dsk"},
                                           {"label":"Alto II","drive0":"contralto2/Disks/xmsmall.dsk","commands":[{"label":"List the files","text":"?"}]}]})json");
  const Room room(_tests, "?room=rooms/listing.json", { { "**/rooms/listing.json", App::servedRun(listing) } }, { { RECORD_PASTES_TO_THE_WORKERS, JSON() } });
  room.statusOnceSettled();
  room.page().waitedForFunction("cycles => Module.roomCycles(1) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON rows   = JSON::array({ "altoScreen1", App::ABOVE_PROMPT.top, App::ABOVE_PROMPT.bottom });
  const JSON before = room.page().evaluate(BLACK_POINTS_OF, rows);
  room.page().click("#altoTitle1 .name");
  room.page().click("#altoCard1 button.type");
  room.page().waitedForFunction(BLACK_POINTS_OF, rows, ANSWER_TIMEOUT_MILLIS);
  const JSON after   = room.page().evaluate(BLACK_POINTS_OF, rows);
  const JSON pastes  = room.page().evaluate("() => window.interimPastes");
  const JSON focused = room.page().evaluate("() => ({ focused: Module.roomFocused(), keyboard: document.activeElement.id, cards: Array.from(document.querySelectorAll('.altoCard')).filter(card => card.checkVisibility()).length })");
  report.check("room: a command of the card of an Alto focuses it, closes the card, gives it the keyboard and types the command and RETURN on it only, through its Worker, as a paste: its Executive answers ?",
               before == JSON(0) && after.asNumber() > 0 && pastes.stringify() == R"json([{"worker":1,"text":"?\r"}])json" && focused == JSON::object({ { "focused", 1 }, { "keyboard", "roomScreens" }, { "cards", 0 } }), JSON::object({ { "before", before }, { "after", after }, { "pastes", pastes }, { "focused", focused } }).stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageTypesTheCommandChosenInTheListOfACard(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the card of an Alto types the command chosen in its list")) {
    return;
  }
  const JSON choosing = JSON::parse(R"json({"machines":[{"label":"Idle","drive0":"contralto2/Disks/xmsmall.dsk"},
                                            {"label":"Choosing","drive0":"contralto2/Disks/xmsmall.dsk","commands":[{"label":"Install the OS","text":"Install"},{"label":"Start the Gateway","text":"RunMesa Gateway"}]}]})json");
  const Room room(_tests, "?room=rooms/choosing.json", { { "**/rooms/choosing.json", App::servedRun(choosing) } }, { { RECORD_PASTES_TO_THE_WORKERS, JSON() } });
  room.statusOnceSettled();
  room.page().click("#altoTitle1 .name");
  const JSON first = room.page().evaluate(COMMAND_CHOSEN_IN_THE_CARD);
  report.check("room: the card of an Alto shows its first command, its label over its text in monospace, and at their right one button as high as both",
               first.stringify() == R"json({"label":"Install the OS","text":"Install","buttons":1,"monospace":true,"textUnder":true,"atTheRight":true,"asHighAsTwo":true})json", first.stringify());
  room.page().selectOption("#altoCard1 .commands select", 1);
  const JSON chosen = room.page().evaluate(COMMAND_CHOSEN_IN_THE_CARD);
  const JSON quiet  = room.page().evaluate("() => window.interimPastes");
  report.check("room: another command chosen in the list of a card shows in place of the first, and types nothing",
               chosen["label"] == JSON("Start the Gateway") && chosen["text"] == JSON("RunMesa Gateway") && quiet.size() == 0, JSON::object({ { "chosen", chosen }, { "quiet", quiet } }).stringify());
  room.saveThePage(_tests.build().output("room-card-command.png"));
  room.page().click("#altoCard1 button.type");
  room.page().click("#altoTitle1 .name");
  const JSON kept   = room.page().evaluate(COMMAND_CHOSEN_IN_THE_CARD);
  const JSON pastes = room.page().evaluate("() => window.interimPastes");
  report.check("room: the button of a card types the command chosen in its list, which stays chosen",
               pastes.stringify() == R"json([{"worker":1,"text":"RunMesa Gateway\r"}])json" && kept["label"] == JSON("Start the Gateway"), JSON::object({ { "kept", kept }, { "pastes", pastes } }).stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageRunsTheAltosOnItsCableInOneWorker(Report& report) const {
  if (!Room::hasItsRuns(_tests.build(), "two-stations.json")) {
    report.log("SKIP room: the Altos on the cable of the two-stations room run in one Worker in turns of one cycle (no PROMs or diag.dsk in " + _resources.folder() + "/restricted)");
    return;
  }
  const Room                     room(_tests, Room::TWO_STATIONS_ROOM);
  const JSON                     status  = room.statusOnceSettled();
  const std::vector<std::string> workers = room.page().workers();
  const JSON                     before  = room.cycles();
  const bool                     inStep  = room.page().waitedForFunction("cycles => Module.roomCycles(0) > cycles && Module.roomCycles(0) === Module.roomCycles(1)", before[0], App::STATUS_TIMEOUT_MILLIS);
  const JSON                     after   = room.cycles();
  const JSON                     shown   = JSON::object({ { "status", status }, { "workers", JSON::parse(BrowserTests::json(workers)) }, { "before", before }, { "after", after }, { "inStep", inStep } });
  report.check("room: the page runs the two Altos on the cable of the two-stations room in one Web Worker, their lane, which steps them in turns of one cycle: the Worker posts the same cycles for both",
               status == JSON("Running.") && workers.size() == 1 && inStep && after[0].asNumber() > before[0].asNumber(), shown.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageStartsARunAsOneFocusedAlto(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the page starts a run file as a room of one Alto, focused")) {
    return;
  }
  const JSON xmsmall = _runs.named("xmsmall.json");
  const Room room(_tests, Room::XMSMALL_RUN);
  room.statusOnceSettled();
  const JSON shown = room.page().evaluate(ONE_ALTO);
  report.check("room: room.html?room=runs/xmsmall.json starts the run's one Alto, focused and with the keyboard, under the run's name, with no Overview button",
               shown == JSON::object({ { "name", xmsmall["name"] }, { "status", "Running." }, { "screens", 1 }, { "focused", 0 }, { "overview", false }, { "keyboard", "roomScreens" } }), shown.stringify());
  const std::vector<std::string> workers = room.page().workers();
  report.check("room: the page runs the Alto of a run in one Web Worker", workers.size() == 1, BrowserTests::json(workers));
  room.page().click("#altoTitle0 .name");
  const JSON offered = openCards(room);
  report.check("room: the title of a run's Alto opens its card too", isTheOnlyCard(offered, 0, xmsmall["name"], xmsmall), offered.stringify());
  room.page().click("#altoTitle0 .name");
  room.page().waitedForFunction("cycles => Module.roomCycles(0) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON rows   = JSON::array({ "altoScreen0", App::ABOVE_PROMPT.top, App::ABOVE_PROMPT.bottom });
  const JSON before = room.page().evaluate(BLACK_POINTS_OF, rows);
  AltoKeyboard(room.page()).typeShifted("Slash");
  room.page().waitedForFunction(BLACK_POINTS_OF, rows, ANSWER_TIMEOUT_MILLIS);
  const JSON after = room.page().evaluate(BLACK_POINTS_OF, rows);
  report.check("room: a ? typed in the page of a run reaches its Alto with no click before, and its Executive answers", before == JSON(0) && after.asNumber() > 0, JSON::object({ { "before", before }, { "after", after } }).stringify());
  room.saveThePage(_tests.build().output("room-of-one.png"));
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageOffersTheOverviewInARoomOfTwo(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the page of a room of two Altos has the Overview button")) {
    return;
  }
  const Room room(_tests);
  room.statusOnceSettled();
  const JSON shown = room.page().evaluate(ONE_ALTO);
  report.check("room: a room of two Altos keeps its Overview button, and gives neither Alto the keyboard until one is focused", shown["overview"] == JSON(true) && shown["focused"] == JSON(NOT_FOCUSED) && shown["keyboard"] == JSON(""), shown.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageTitlesEachAltoWithTheLabelOfTheRoom(Report& report) const {
  if (skipsWithoutTheTwoStations(report, "each Alto of the two-stations room shows the label its room gives it in its title")) {
    return;
  }
  const JSON labels = labelsOf(_rooms.named("two-stations.json"));
  const Room room(_tests, Room::TWO_STATIONS_ROOM);
  room.statusOnceSettled();
  const JSON  overview    = room.page().evaluate(TITLES_AND_SCREENS);
  const auto& screens     = overview["screens"].items();
  const bool  allBordered = std::all_of(screens.begin(), screens.end(), [](const JSON& screen) { return hasThinBorder(screen); });
  report.check("room: in the overview each Alto of the two-stations room shows the label rooms/two-stations.json gives it in a title as short as it can, above its screen or turned on its left, each screen with a thin border",
               titlesAboveOrTurnedBesideTheirScreens(overview, labels) && allBordered && overview["titles"][0]["colour"] == overview["titles"][1]["colour"], JSON::object({ { "labels", labels }, { "overview", overview } }).stringify());
  room.clickTheMiddleOf(room.screenBoxes()[1]);
  const JSON focused = room.page().evaluate(TITLES_AND_SCREENS);
  report.check("room: with station 102 focused, its title is blue and its big screen has no border; 101's title is gray and its thumbnail has a thin border",
               titlesAboveOrTurnedBesideTheirScreens(focused, labels) && focused["titles"][1]["colour"] == JSON("rgb(36, 82, 168)") && focused["titles"][0]["colour"] == overview["titles"][0]["colour"] && focused["screens"][1]["border"] == JSON("none") &&
                 hasThinBorder(focused["screens"][0]) && focused["screens"][1]["height"].asNumber() > focused["screens"][0]["height"].asNumber(),
               JSON::object({ { "labels", labels }, { "focused", focused } }).stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageShowsTheHelpOfTheRoom(Report& report) const {
  if (skipsWithoutTheTwoStations(report, "the panel shows the help of the two-stations room")) {
    return;
  }
  const JSON given  = _rooms.named("two-stations.json");
  const JSON labels = labelsOf(given);
  const Room room(_tests, Room::TWO_STATIONS_ROOM);
  room.statusOnceSettled();
  const JSON shown = room.page().evaluate(SHOWN_ROOM_PANEL);
  report.check("room: the panel has four parts, Info with the name and the description of the room, where its packs and PROMs come from, Help and Using Interim",
               shown["shown"] == JSON(true) && shown["parts"] == JSON::array({ "Info", "Where its packs and PROMs come from", "Help", "Using Interim" }) && shown["name"] == given["name"] && shown["description"] == JSON(withoutBackquotes(given["description"].asString())), shown.stringify());
  report.check("room: the panel shows the steps of help/rooms/two-stations.html, each with the Alto it is for",
               shown["steps"].size() == 6 && shown["steps"][0] == JSON("Delete the local copy") && shown["machines"] == JSON::array({ labels[0], labels[1], labels[0], labels[0], labels[0], labels[0] }), shown.stringify());
  report.check("room: the panel offers a button for each command to type, enabled once the room runs",
               shown["typed"] == JSON::array({ "Delete DIAG.CM\r", "Ftp\r", "Ftp\r", "102#\r", "Retrieve DIAG.CM\r", "Quit\r", "Type DIAG.CM\r" }) && shown["disabled"] == JSON(0), shown.stringify());
  room.saveThePage(_tests.build().output("room-panel.png"));
  const JSON scrolled = room.page().evaluate(HELP_SCROLLED_TO_ITS_END);
  report.check("room: the help scrolls to its last step on its own: Info and the title of Help stay in the panel, and the page does not move",
               scrolled == JSON::object({ { "info", true }, { "help", true }, { "lastStep", true }, { "pageScroll", 0 } }), scrolled.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPanelTypesOnTheAltoOfTheStep(Report& report) const {
  if (skipsWithoutTheTwoStations(report, "a button of the panel types on the Alto of its step")) {
    return;
  }
  const Room room(_tests, Room::TWO_STATIONS_ROOM);
  room.statusOnceSettled();
  room.page().waitedForFunction("cycles => Module.roomCycles(1) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON first  = JSON::array({ "altoScreen0", App::ABOVE_PROMPT.top, App::ABOVE_PROMPT.bottom });
  const JSON second = JSON::array({ "altoScreen1", App::ABOVE_PROMPT.top, App::ABOVE_PROMPT.bottom });
  const JSON before = JSON::array({ room.page().evaluate(BLACK_POINTS_OF, first), room.page().evaluate(BLACK_POINTS_OF, second) });
  room.page().click("#roomGuide > ol > li:nth-child(2) button.type");
  const JSON focused  = room.page().evaluate("() => Module.roomFocused()");
  const JSON keyboard = room.page().evaluate("() => document.activeElement.id");
  room.page().waitedForFunction(BLACK_POINTS_OF, second, FTP_TIMEOUT_MILLIS);
  const JSON after = JSON::array({ room.page().evaluate(BLACK_POINTS_OF, first), room.page().evaluate(BLACK_POINTS_OF, second) });
  const JSON shown = JSON::object({ { "focused", focused }, { "keyboard", keyboard }, { "before", before }, { "after", after } });
  report.check("room: the button of a step for station 102 focuses it and gives it the keyboard", focused == JSON(1) && keyboard == JSON("roomScreens"), shown.stringify());
  report.check("room: the button of a step for station 102 types the command there, and not on 101", before[1] == JSON(0) && after[1].asNumber() > 0 && after[0] == before[0], shown.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPanelShowsTheHelpOfARun(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the panel shows the help of a run")) {
    return;
  }
  const JSON xmsmall = _runs.named("xmsmall.json");
  const Room room(_tests, Room::XMSMALL_RUN);
  room.statusOnceSettled();
  const JSON shown = room.page().evaluate(SHOWN_ROOM_PANEL);
  report.check("room: the panel shows the description of a run and the steps of its help, which name no Alto",
               shown["name"] == xmsmall["name"] && shown["description"] == JSON(withoutBackquotes(xmsmall["description"].asString())) && shown["steps"].size() > 0 && shown["machines"].size() == 0, shown.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPanelShowsTheHelpOfARoomWithoutATextOfItsOwn(Report& report) const {
  const Room room(_tests, "?room=rooms/nowhere.json", { { "**/rooms/nowhere.json", App::servedRun(JSON::parse(HELPED_ROOM)) } });
  room.statusOnceSettled();
  const JSON shown = room.page().evaluate(SHOWN_ROOM_PANEL);
  report.check("room: the panel shows the help the room's JSON gives when help/ has no text for it, its commands in monospace", shown["help"] == JSON("Type Ftp here.") && shown["codes"] == JSON::array({ "Ftp" }) && shown["steps"].size() == 0, shown.stringify());
}

void RoomChecks::testRoomPanelLeavesTheRoomItsSpaceOrCoversIt(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the panel stays beside the room or covers it")) {
    return;
  }
  const Room desktop(_tests, Room::MUSIC_XMSMALL_ROOM, {}, {}, Device::DESKTOP_WINDOW);
  desktop.statusOnceSettled();
  const JSON beside = desktop.page().evaluate(PANEL_PLACE);
  report.check("room: in a desktop window the panel stays open at the right, beside the room", beside["shown"] == JSON(true) && beside["beside"] == JSON(true) && beside["atTheRight"] == JSON(true) && beside["overflows"] == JSON(false), beside.stringify());
  desktop.checkNoPageErrors(report);
  for (const Device& phone : Device::PHONES) {
    const Room room(_tests, Room::MUSIC_XMSMALL_ROOM, {}, {}, phone);
    room.statusOnceSettled();
    const JSON closed = room.page().evaluate(PANEL_PLACE);
    room.page().click("#roomPanelToggle");
    const JSON open = room.page().evaluate(PANEL_PLACE);
    room.page().click("#roomPanelToggle");
    const JSON closedAgain = room.page().evaluate(PANEL_PLACE);
    const JSON shown       = JSON::object({ { "closed", closed }, { "open", open }, { "closedAgain", closedAgain } });
    report.check("room: on an " + phone.name() + " the button Help opens the panel over the room, translucent, at the right, and closes it",
                 closed["shown"] == JSON(false) && open["shown"] == JSON(true) && open["overTheRoom"] == JSON(true) && open["atTheRight"] == JSON(true) && open["translucent"] == JSON(true) && open["overflows"] == JSON(false) && closedAgain["shown"] == JSON(false),
                 shown.stringify());
    room.checkNoPageErrors(report);
  }
}

void RoomChecks::testRoomPageShowsTheHelpTheRoomGivesAnAlto(Report& report) const {
  if (skipsWithoutTheTwoStations(report, "the card shows the help the room gives its Alto")) {
    return;
  }
  const JSON twoStations = _rooms.named("two-stations.json");
  const Room served(_tests, Room::TWO_STATIONS_ROOM, { { "**/rooms/two-stations.json", App::servedRun(withHelpOnMachine(twoStations, 1, "Wait for `101`.")) } });
  served.statusOnceSettled();
  served.page().click("#altoTitle1 .name");
  const JSON helped = openCards(served);
  report.check("room: the card of a machine shows the help the room gives it", helped.size() == 1 && helped[0]["help"] == JSON("Wait for 101.") && helped[0]["helpCodes"].stringify() == R"(["101"])", helped.stringify());
  served.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageShowsOneAltoAlone(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the icon of a title shows its Alto alone")) {
    return;
  }
  const Room room(_tests);
  room.statusOnceSettled();
  room.clickTheMiddleOf(room.screenBoxes()[0]);
  const JSON focused = room.page().evaluate(TITLES_AND_SCREENS);
  room.page().click("#altoTitle1 .alone");
  const JSON alone    = room.page().evaluate(TITLES_AND_SCREENS);
  const JSON onTop    = room.page().evaluate("() => ({ focused: Module.roomFocused(), masthead: document.elementFromPoint(60, 20).id, keyboard: document.activeElement.id })");
  const JSON& screen  = alone["screens"][1];
  const bool  isAlone = screen["y"].asNumber() <= 1 && screen["height"].asNumber() >= Room::WINDOW.height() - 2 && alone["screens"][0]["shown"] == JSON(false) && alone["titles"][0]["shown"] == JSON(false) && alone["titles"][1]["shown"] == JSON(true);
  report.check("room: the icon of an Alto's title shows it alone: focused, as tall as the window, over the masthead and the panel, its title in the black margin, no other Alto shown",
               isAlone && onTop == JSON::object({ { "focused", 1 }, { "masthead", "roomBackdrop" }, { "keyboard", "roomScreens" } }), JSON::object({ { "alone", alone }, { "onTop", onTop } }).stringify());
  room.page().click("#altoTitle1 .alone");
  const JSON back = room.page().evaluate(TITLES_AND_SCREENS);
  report.check("room: the same icon brings the room back as it was, with the Alto still focused",
               back["screens"][0]["shown"] == JSON(true) && back["screens"][1]["width"] == focused["screens"][0]["width"] && room.page().evaluate("() => Module.roomFocused()") == JSON(1), back.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageGoesAStopWithEachPinchOnTheTrackpad(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "a pinch on the trackpad goes one stop")) {
    return;
  }
  const Room room(_tests, Room::MUSIC_XMSMALL_ROOM, {}, {}, Device::window(1000, 1150));
  room.statusOnceSettled();
  const JSON overview = room.screenBoxes();
  const auto pinch    = [&room](double delta) {
    const JSON box = room.screenBoxes()[1];
    room.page().waitForTimeout(TRACKPAD_REST_MILLIS);
    room.page().pinchOnTheTrackpad(box["x"].asNumber() + box["width"].asNumber() / 2, box["y"].asNumber() + box["height"].asNumber() / 2, delta);
    return room.page().evaluate("() => ({ focused: Module.roomFocused(), alone: Module.roomPlacement().alone, width: document.getElementById('altoScreen1').getBoundingClientRect().width, scale: visualViewport.scale, ratio: devicePixelRatio })");
  };
  JSON shown = JSON::array({});
  for (const double delta : { -20.0, -20.0, -20.0, 20.0, 20.0, 20.0 }) {
    shown.add(pinch(delta));
  }
  const JSON after  = room.screenBoxes();
  const auto widthOf = [&shown](size_t stop) { return shown[stop]["width"].asNumber(); };
  report.check("room: each pinch on the trackpad goes one stop: spreading over an Alto of the overview focuses it at whole pixels, then fills the free space, then leaves it alone; and together back to the overview",
               shown[0]["focused"] == JSON(1) && widthOf(0) == 606 && widthOf(1) > widthOf(0) && shown[1]["alone"] == JSON(false) && shown[2]["alone"] == JSON(true) && widthOf(2) > widthOf(1) && widthOf(3) == widthOf(1) && widthOf(4) == widthOf(0) && shown[5]["focused"] == JSON(NOT_FOCUSED) && after == overview,
               shown.stringify());
  const auto& stops = shown.items();
  report.check("room: a pinch on the trackpad does not zoom the page", std::all_of(stops.begin(), stops.end(), [](const JSON& stop) { return stop["scale"] == JSON(1) && stop["ratio"] == JSON(1); }), shown.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageMovesTheAltosWhenTheFocusChanges(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the Altos move to their new places when the focus changes")) {
    return;
  }
  for (const bool motion : { true, false }) {
    const Room room(_tests);
    room.page().showMotion(motion);
    room.statusOnceSettled();
    const JSON   widths  = room.page().evaluate(WIDTHS_WHILE_THE_FOCUS_GOES_TO, 1);
    const double first   = widths[0].asNumber();
    const double last    = widths[widths.size() - 1].asNumber();
    const auto&  all     = widths.items();
    const bool   between = std::any_of(all.begin(), all.end(), [first, last](const JSON& width) { return width.asNumber() > first + 1 && width.asNumber() < last - 1; });
    report.check(motion ? "room: the Alto that takes the focus grows to its new place step by step" : "room: with reduced motion asked of the browser, the Alto that takes the focus shows at its new place at once", last > first && between == motion, widths.stringify());
    room.checkNoPageErrors(report);
  }
}

void RoomChecks::testRoomPageKeepsTheCommandsOfACardStillWhenItsSpeedShows(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the commands of a card stay still when its speed shows")) {
    return;
  }
  const Room room(_tests);
  room.statusOnceSettled();
  room.page().click("#altoTitle1 .name");
  const JSON tops = room.page().evaluate(COMMAND_TOPS_AS_THE_SPEED_SHOWS);
  report.check("room: the commands of an Alto's card stay where they are when its speed shows, under the finger or the pointer about to press one", tops[0] == tops[1], tops.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageKeepsTheInputOnTitlesAndCardsFromTheAlto(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the keys and clicks on the titles and cards do not reach the Alto")) {
    return;
  }
  const Room room(_tests, Room::MUSIC_XMSMALL_ROOM, {}, { { RECORD_INPUT_TO_THE_WORKERS, JSON() } });
  room.statusOnceSettled();
  room.clickTheMiddleOf(room.screenBoxes()[1]);
  room.page().evaluate("() => { window.interimInput = []; }");
  room.page().click("#altoTitle1 .name");
  room.page().focus("#altoCard1 .close");
  room.page().keyDown("KeyA");
  room.page().keyUp("KeyA");
  room.page().click("#altoCard1 button.type");
  const JSON input = room.page().evaluate("() => window.interimInput");
  report.check("room: the clicks on an Alto's title and card and the keys on the card do not reach it: a command sends it only its paste",
               input.stringify() == R"json(["paste"])json", input.stringify());
  room.checkNoPageErrors(report);
}
