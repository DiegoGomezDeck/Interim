#include "RoomChecks.hpp"

#include "AltoKeyboard.hpp"
#include "Route.hpp"
#include "SheetPNG.hpp"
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
const std::string RoomChecks::PRINTER                            = R"js(() => {
  const printer = document.getElementById('roomPrinter');
  return printer === null ? null : { shown: printer.checkVisibility(), sheets: printer.querySelectorAll('img').length };
})js";
const std::string RoomChecks::SCREENS_AND_FRAMES                 = R"js(() => {
  const room = document.getElementById('roomScreens').getBoundingClientRect();
  return { frames: Module.roomFrames(), screens: Array.from(document.querySelectorAll('#roomScreens canvas')).map(canvas => {
    const box = canvas.getBoundingClientRect();
    return { x: box.x - room.x, y: box.y - room.y, width: box.width, height: box.height };
  }) };
})js";
const std::string RoomChecks::CAPTIONS_AND_SCREENS               = R"js(() => {
  const placed = element => {
    const box = element.getBoundingClientRect();
    return { text: element.textContent, x: box.x, y: box.y, width: box.width, height: box.height };
  };
  const labelled = caption => Object.assign(placed(caption), { text: caption.querySelector('.screenLabel').textContent });
  return { captions: Array.from(document.querySelectorAll('#roomScreens .screenCaption')).map(labelled),
           screens:  Array.from(document.querySelectorAll('#roomScreens canvas')).map(canvas => Object.assign(placed(canvas), { border: getComputedStyle(canvas).boxShadow })) };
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
  return { info: visible(document.getElementById('roomPanelName')), help: visible(document.querySelector('#roomPanel > details:last-child > summary')),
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
const std::string RoomChecks::COMMANDS_BESIDE_THE_CAPTION        = R"js(machine => {
  const panel   = document.getElementById('roomCommands');
  const select  = document.getElementById('roomCommand');
  const label   = document.getElementById('roomCommandLabel');
  const shown   = panel.offsetParent !== null && !panel.hidden;
  const box     = element => { const rectangle = element.getBoundingClientRect(); return { x: rectangle.x, y: rectangle.y, width: rectangle.width, height: rectangle.height }; };
  const context = document.createElement('canvas').getContext('2d');
  const widest  = () => {
    const style  = getComputedStyle(select);
    context.font = style.font;
    return Math.max(...Array.from(select.options).map(option => context.measureText(option.textContent).width)) + parseFloat(style.paddingLeft) + parseFloat(style.paddingRight);
  };
  return {
    inMasthead: document.querySelector('.masthead').contains(panel),
    shown:      shown,
    whole:      shown && (select.hidden ? label.scrollWidth <= label.clientWidth : select.clientWidth >= widest()),
    panel:      shown ? box(panel) : null,
    button:     shown ? box(document.getElementById('roomTypeCommand')) : null,
    caption:    machine < 0 ? null : box(document.getElementById('altoCaption' + machine)),
    screen:     machine < 0 ? null : box(document.getElementById('altoScreen' + machine))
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
const std::string RoomChecks::SHOWN_RUN                          = R"js(() => {
  const panel  = document.getElementById('roomCommands');
  const select = document.getElementById('roomCommand');
  const button = document.getElementById('roomTypeCommand');
  const help   = document.getElementById('roomHelp');
  return {
    description: document.getElementById('roomDescription') === null ? null : document.getElementById('roomDescription').textContent,
    help:        help === null ? null : help.textContent,
    helpCodes:   help === null ? [] : Array.from(help.querySelectorAll('code')).map(code => code.textContent),
    commands:    panel !== null && !panel.hidden,
    label:       panel === null || document.getElementById('roomCommandLabel').hidden ? null : document.getElementById('roomCommandLabel').textContent,
    choices:     select === null || select.hidden ? null : Array.from(select.options).map(option => option.textContent),
    button:      button === null ? null : button.textContent,
    disabled:    button === null ? null : button.disabled
  };
})js";
const std::string RoomChecks::ONE_ALTO                           = R"js(() => ({
  name:     document.getElementById('roomName').textContent,
  status:   document.getElementById('roomStatus').textContent,
  screens:  document.querySelectorAll('#roomScreens canvas').length,
  focused:  Module.roomFocused(),
  overview: document.getElementById('roomOverview').checkVisibility(),
  runInfo:  document.getElementById('roomRunInfo').checkVisibility(),
  keyboard: document.activeElement.id
}))js";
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
  checks.add([this](Report& report) { testRoomPageShowsTheScreensAtWholePixelsWhenTheirFramesAreLessThanATenthAboveThem(report); });
  checks.add([this](Report& report) { testRoomPageTakesAClickBeforeTheRuntimeIsReady(report); });
  checks.add([this](Report& report) { testRoomPageSaysWhichScriptMakesThePackItCannotFetch(report); });
  checks.add([this](Report& report) { testRoomPageSaysWhatIsWrongWithTheRoom(report); });
  checks.add([this](Report& report) { testRoomPageShowsTheSheetsAnAltoPrints(report); });
  checks.add([this](Report& report) { testRoomPageShowsTheBackgroundOfTheRoom(report); });
  checks.add([this](Report& report) { testRoomPageShowsNoBackgroundOfTheRunsOfARoomThatSaysNone(report); });
  checks.add([this](Report& report) { testRoomPageRunsEachAltoInAWebWorkerOfItsOwn(report); });
  checks.add([this](Report& report) { testRoomPageTypesOnTheFocusedAlto(report); });
  checks.add([this](Report& report) { testRoomPageReleasesTheKeysLetGoOutOfThePage(report); });
  checks.add([this](Report& report) { testRoomPageOffersTheRunOfTheFocusedAlto(report); });
  checks.add([this](Report& report) { testRoomPageTypesTheCommandOnTheFocusedAltoOnly(report); });
  checks.add([this](Report& report) { testRoomPageOffersTheCommandsBesideTheCaptionOfTheFocusedAlto(report); });
  checks.add([this](Report& report) { testRoomPageKeepsTheInputOnTheCommandsFromTheAlto(report); });
  checks.add([this](Report& report) { testRoomPageRunsTheAltosOnItsCableInOneWorker(report); });
  checks.add([this](Report& report) { testRoomPageStartsARunAsOneFocusedAlto(report); });
  checks.add([this](Report& report) { testRoomPageOffersTheOverviewInARoomOfTwo(report); });
  checks.add([this](Report& report) { testRoomPageCaptionsEachAltoWithTheLabelOfTheRoom(report); });
  checks.add([this](Report& report) { testRoomPageShowsTheHelpOfTheRoom(report); });
  checks.add([this](Report& report) { testRoomPanelTypesOnTheAltoOfTheStep(report); });
  checks.add([this](Report& report) { testRoomPanelShowsTheHelpOfARun(report); });
  checks.add([this](Report& report) { testRoomPanelShowsTheHelpOfARoomWithoutATextOfItsOwn(report); });
  checks.add([this](Report& report) { testRoomPanelLeavesTheRoomItsSpaceOrCoversIt(report); });
  checks.add([this](Report& report) { testRoomPageOffersTheCommandsAndHelpTheRoomGivesTheFocusedAlto(report); });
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

bool RoomChecks::areLessThanATenthAboveTheAlto(const JSON& frames) {
  const std::vector<JSON>& all = frames.items();
  return std::all_of(all.begin(), all.end(), [](const JSON& frame) { return frame["width"].asNumber() > 606 && frame["width"].asNumber() < 606 * 1.1; });
}

bool RoomChecks::showWholePixelsCentredInTheirFrames(const JSON& screensAndFrames, int devicePixels) {
  const std::vector<JSON>& screens   = screensAndFrames["screens"].items();
  const std::vector<JSON>& frames    = screensAndFrames["frames"].items();
  const auto               isCentred = [](const JSON& screen, const JSON& frame, const std::string& start, const std::string& size) {
    return std::abs(screen[start].asNumber() + screen[size].asNumber() / 2 - (frame[start].asNumber() + frame[size].asNumber() / 2)) <= 1;
  };
  return screens.size() == 2 && frames.size() == 2 && std::equal(screens.begin(), screens.end(), frames.begin(), [&](const JSON& screen, const JSON& frame) {
    return screen["width"].asNumber() * devicePixels == 606 * devicePixels && screen["height"].asNumber() * devicePixels == 808 * devicePixels && isCentred(screen, frame, "x", "width") && isCentred(screen, frame, "y", "height");
  });
}

JSON RoomChecks::shownRun(const Room& room) {
  return room.page().evaluate(SHOWN_RUN);
}

bool RoomChecks::offersNoRun(const JSON& shown) {
  return shown["commands"] == JSON(false) && shown["description"] == JSON("") && shown["help"] == JSON("");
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

JSON RoomChecks::offerOf(const JSON& run) {
  const std::string& help    = run["help"].asString();
  JSON               choices = JSON::array({});
  for (const JSON& command : run["commands"].items()) {
    choices.add(command["label"]);
  }
  return JSON::object({ { "description", run["description"] }, { "help", withoutBackquotes(help) }, { "helpCodes", codesOf(help) }, { "commands", true }, { "label", JSON() }, { "choices", choices }, { "button", "Type " + run["commands"][0]["text"].asString() }, { "disabled", false } });
}

JSON RoomChecks::focusOf(const Room& room) {
  return room.page().evaluate("() => ({ focused: Module.roomFocused(), overviewButton: document.getElementById('roomOverview').disabled })");
}

JSON RoomChecks::commandsBesideTheCaptionOf(const Room& room, int machine) {
  return room.page().evaluate(COMMANDS_BESIDE_THE_CAPTION, JSON(machine));
}

bool RoomChecks::areBesideTheCaption(const JSON& shown) {
  if (!shown["shown"].asBoolean() || shown["inMasthead"].asBoolean() || !shown["whole"].asBoolean()) {
    return false;
  }
  const JSON&  panel   = shown["panel"];
  const JSON&  button  = shown["button"];
  const JSON&  caption = shown["caption"];
  const JSON&  screen  = shown["screen"];
  const double middle  = panel["y"].asNumber() + panel["height"].asNumber() / 2;
  return middle >= caption["y"].asNumber() && middle <= caption["y"].asNumber() + caption["height"].asNumber() && panel["height"].asNumber() <= caption["height"].asNumber() + 1 &&
         button["x"].asNumber() + button["width"].asNumber() <= caption["x"].asNumber() + caption["width"].asNumber() && panel["x"].asNumber() >= screen["x"].asNumber() - 1 && panel["x"].asNumber() + panel["width"].asNumber() <= screen["x"].asNumber() + screen["width"].asNumber() + 1;
}

JSON RoomChecks::labelsOf(const JSON& room) {
  JSON labels = JSON::array({});
  for (const JSON& machine : room["machines"].items()) {
    labels.add(machine["label"]);
  }
  return labels;
}

bool RoomChecks::captionsUnderTheirScreens(const JSON& shown, const JSON& labels) {
  const JSON& captions = shown["captions"];
  const JSON& screens  = shown["screens"];
  if (captions.size() != labels.size() || screens.size() != labels.size()) {
    return false;
  }
  for (size_t machine = 0; machine < labels.size(); machine++) {
    const JSON&  caption = captions[machine];
    const JSON&  screen  = screens[machine];
    const double bottom  = screen["y"].asNumber() + screen["height"].asNumber();
    const double middle  = screen["x"].asNumber() + screen["width"].asNumber() / 2;
    if (caption["text"] != labels[machine] || caption["height"].asNumber() <= 0 || caption["y"].asNumber() < bottom - 1 || caption["y"].asNumber() > bottom + screen["height"].asNumber() / 10 ||
        std::abs(caption["x"].asNumber() + caption["width"].asNumber() / 2 - middle) > 1) {
      return false;
    }
  }
  return true;
}

bool RoomChecks::hasThinBorder(const JSON& screen) {
  const std::string& border = screen["border"].asString();
  return App::endsWith(border, "1px") || border.find("0px 0px 0px 1px") != std::string::npos;
}

bool RoomChecks::offersTheCommandsGiven(const JSON& shown, const JSON& given) {
  if (given.size() == 1) {
    return shown["label"] == given[0]["label"] && shown["choices"].isNull();
  }
  JSON labels = JSON::array({});
  for (const JSON& command : given.items()) {
    labels.add(command["label"]);
  }
  return shown["choices"] == labels;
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
  const bool bigAndThumbnail = boxes.size() == 2 && boxes[1]["height"].asNumber() > 1.5 * boxes[0]["height"].asNumber() && boxes[0]["x"].asNumber() > boxes[1]["x"].asNumber() + boxes[1]["width"].asNumber();
  JSON       shown           = JSON::object({ { "focused", focused } });
  shown.set("boxes", boxes);
  report.check("room: a click on the second Alto of the overview focuses it: it is shown big, the first as a thumbnail in the strip on its right, and the Overview button is enabled; the click does not lock the pointer",
               focused["focused"] == JSON(1) && focused["overviewButton"] == JSON(false) && bigAndThumbnail && focused["locks"].size() == 0, shown.stringify());
  room.page().waitedForFunction("pattern => new RegExp(pattern).test(document.getElementById('roomSpeed').textContent)", App::SPEED_TEXT, App::SPEED_TIMEOUT_MILLIS);
  const bool speedShown = room.page().evaluate("pattern => new RegExp(pattern).test(document.getElementById('roomSpeed').textContent)", App::SPEED_TEXT).asBoolean();
  report.check("room: the page shows the speed of the focused Alto", speedShown, JSON(room.page().textContent("#roomSpeed")).stringify());
  room.clickTheMiddleOf(boxes[1]);
  const JSON locks = room.page().evaluate("() => window.interimPointerLockRequests");
  report.check("room: a click on the focused Alto locks the pointer to its screen, as alto.html does, so the Alto takes the mouse", locks.stringify() == R"(["altoScreen1"])", locks.stringify());
  room.clickTheMiddleOf(boxes[0]);
  const JSON moved = room.page().evaluate("() => Module.roomFocused()");
  report.check("room: a click on the thumbnail of the other Alto moves the focus to it", moved == JSON(0), moved.stringify());
  room.page().click("#roomOverview");
  JSON back = JSON::object({ { "focused", room.page().evaluate("() => Module.roomFocused()") } });
  back.set("boxes", room.screenBoxes());
  back.set("speed", room.page().textContent("#roomSpeed"));
  report.check("room: the Overview button goes back to the overview: no Alto focused, both screens as big again, no speed shown",
               back["focused"] == JSON(-1) && back["boxes"][0]["width"] == back["boxes"][1]["width"] && back["boxes"][0]["height"] == back["boxes"][1]["height"] && back["speed"] == JSON(""), back.stringify());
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
  report.check("room: a room starts an Alto with Trident drives with the compressed image it fetches of each pack that is not blank", status == JSON("Running.") && BrowserTests::json(packs) == R"(["/app/restricted/disks/trident/test.dsk80.gz"])", got.stringify());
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
  const JSON shown = shownRun(room);
  report.check("room: the page shows the description, the help and the command the room says of an Alto when it is focused",
               shown["description"] == JSON("Smalltalk-76") && shown["help"] == JSON("Type ?") && shown["commands"] == JSON(true) && shown["label"] == JSON("List the files"), shown.stringify());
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

void RoomChecks::testRoomPageShowsTheScreensAtWholePixelsWhenTheirFramesAreLessThanATenthAboveThem(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the screens show whole pixels for each Alto point when their frames are less than a tenth above them")) {
    return;
  }
  for (const int devicePixels : { 1, 2 }) {
    const Room room(_tests, Room::MUSIC_XMSMALL_ROOM, {}, {}, windowJustAboveTheAlto(devicePixels));
    room.statusOnceSettled();
    const JSON        overview = room.page().evaluate(SCREENS_AND_FRAMES);
    const std::string pixels   = std::to_string(devicePixels);
    report.check("room: in an overview whose frames are less than a tenth above the Alto screen, at " + pixels + " device pixels per CSS pixel, each canvas shows the Alto at " + pixels + " device pixels for each Alto point, centred in its frame, so the stippled grays keep their pattern",
                 areLessThanATenthAboveTheAlto(overview["frames"]) && showWholePixelsCentredInTheirFrames(overview, devicePixels), overview.stringify());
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
  report.check("room: the page with no room says so", noRoom == JSON("No room: choose one in Runs…."), noRoom.stringify());
  std::vector<std::string> errors = room.page().errors();
  for (const Room* other : { &unreadable, &run, &none }) {
    const std::vector<std::string> more = other->page().errors();
    errors.insert(errors.end(), more.begin(), more.end());
  }
  report.check("room: no page errors", errors.empty(), BrowserTests::json(errors));
}

void RoomChecks::testRoomPageShowsTheSheetsAnAltoPrints(Report& report) const {
  const Room room(_tests, "");
  room.statusOnceSettled();
  const JSON before = room.page().evaluate(PRINTER);
  report.check("room: the page shows no Printer while no Alto of the room has printed", before == JSON::object({ { "shown", false }, { "sheets", 0 } }), before.stringify());
  for (const int pages : { 1, 2 }) {
    room.page().evaluate("([pages, bytes]) => Module.onAltoPagePrinted(1, pages, new Uint8Array(bytes))", JSON::array({ pages, SheetPNG::byteList() }));
  }
  const JSON after = room.page().evaluate(PRINTER);
  report.check("room: the Printer shows a thumbnail of each sheet the Dover of an Alto of the room prints", after == JSON::object({ { "shown", true }, { "sheets", 2 } }), after.stringify());
  const Page::Download png = room.page().download("#roomPrinter figure:nth-child(2) button");
  report.check("room: Download PNG of a sheet gives its PNG, named after the page", png.name == "page-2.png" && png.bytes == SheetPNG::bytes(), JSON::object({ { "name", png.name }, { "size", static_cast<int>(png.bytes.size()) } }).stringify());
  room.checkNoPageErrors(report);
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
  room.page().waitForTimeout(App::ANSWER_MILLIS);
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

void RoomChecks::testRoomPageOffersTheRunOfTheFocusedAlto(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the page offers the description, help and commands of the focused Alto's run")) {
    return;
  }
  const JSON musicRun = _runs.named("music.json");
  const Room room(_tests);
  room.statusOnceSettled();
  const JSON overview = shownRun(room);
  report.check("room: the overview offers no run's description, help or commands", offersNoRun(overview), overview.stringify());
  room.clickTheMiddleOf(room.screenBoxes()[1]);
  const JSON xmsmall = shownRun(room);
  report.check("room: the focused Alto II offers its run's description, its help with the commands in monospace, and its commands to choose from by label with a button Type showing the text of the first, enabled as the room runs, as alto.html does",
               xmsmall == offerOf(_runs.named("xmsmall.json")), xmsmall.stringify());
  room.clickTheMiddleOf(room.screenBoxes()[0]);
  const JSON music = shownRun(room);
  report.check("room: focusing the other Alto offers its run's instead", music == offerOf(musicRun), music.stringify());
  room.page().selectOption("#roomCommand", 1);
  const JSON chosen = shownRun(room);
  report.check("room: choosing another command shows its text in the button Type", chosen["button"] == JSON("Type " + musicRun["commands"][1]["text"].asString()), chosen.stringify());
  room.page().click("#roomOverview");
  const JSON back = shownRun(room);
  report.check("room: back in the overview the page offers no run's commands again", offersNoRun(back), back.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageTypesTheCommandOnTheFocusedAltoOnly(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the button Type types the command on the focused Alto only")) {
    return;
  }
  const JSON listing = JSON::parse(R"json({"machines":[{"label":"Alto I","system":"Alto I","drive0":"contralto2/Disks/music.dsk"},
                                           {"label":"Alto II","drive0":"contralto2/Disks/xmsmall.dsk","commands":[{"label":"List the files","text":"?"}]}]})json");
  const Room room(_tests, "?room=rooms/listing.json", { { "**/rooms/listing.json", App::servedRun(listing) } }, { { RECORD_PASTES_TO_THE_WORKERS, JSON() } });
  room.statusOnceSettled();
  room.page().waitedForFunction("cycles => Module.roomCycles(1) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  room.clickTheMiddleOf(room.screenBoxes()[1]);
  const JSON rows   = JSON::array({ "altoScreen1", App::ABOVE_PROMPT.top, App::ABOVE_PROMPT.bottom });
  const JSON before = room.page().evaluate(BLACK_POINTS_OF, rows);
  room.page().click("#roomTypeCommand");
  room.page().waitedForFunction(BLACK_POINTS_OF, rows, ANSWER_TIMEOUT_MILLIS);
  const JSON after   = room.page().evaluate(BLACK_POINTS_OF, rows);
  const JSON pastes  = room.page().evaluate("() => window.interimPastes");
  const JSON focused = room.page().evaluate("() => document.activeElement.id");
  report.check("room: the button Type types the command and RETURN on the focused Alto II only, through its Worker, as a paste, and gives the room back the keyboard: its Executive answers ?",
               before == JSON(0) && after.asNumber() > 0 && pastes.stringify() == R"json([{"worker":1,"text":"?\r"}])json" && focused == JSON("roomScreens"), JSON::object({ { "before", before }, { "after", after }, { "pastes", pastes }, { "focused", focused } }).stringify());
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
  report.check("room: room.html?room=runs/xmsmall.json starts the run's one Alto, focused and with the keyboard, under the run's name, with no Overview button, and leaves its description and help to the panel",
               shown == JSON::object({ { "name", xmsmall["name"] }, { "status", "Running." }, { "screens", 1 }, { "focused", 0 }, { "overview", false }, { "runInfo", false }, { "keyboard", "roomScreens" } }), shown.stringify());
  const std::vector<std::string> workers = room.page().workers();
  report.check("room: the page runs the Alto of a run in one Web Worker", workers.size() == 1, BrowserTests::json(workers));
  const JSON offered = shownRun(room);
  report.check("room: a run offers its description, help and commands from the start", offered == offerOf(xmsmall), offered.stringify());
  const JSON commands = commandsBesideTheCaptionOf(room, 0);
  report.check("room: a run shows its commands and the button Type whole beside its caption, which gives them its room when the run's name is long", areBesideTheCaption(commands), commands.stringify());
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

void RoomChecks::testRoomPageCaptionsEachAltoWithTheLabelOfTheRoom(Report& report) const {
  if (skipsWithoutTheTwoStations(report, "each Alto of the two-stations room shows the label its room gives it under its screen")) {
    return;
  }
  const JSON labels = labelsOf(_rooms.named("two-stations.json"));
  const Room room(_tests, Room::TWO_STATIONS_ROOM);
  room.statusOnceSettled();
  const JSON  overview    = room.page().evaluate(CAPTIONS_AND_SCREENS);
  const auto& screens     = overview["screens"].items();
  const bool  allBordered = std::all_of(screens.begin(), screens.end(), [](const JSON& screen) { return hasThinBorder(screen); });
  report.check("room: in the overview each Alto of the two-stations room shows the label rooms/two-stations.json gives it, centred right under its screen, each screen with a thin border",
               captionsUnderTheirScreens(overview, labels) && allBordered, JSON::object({ { "labels", labels }, { "overview", overview } }).stringify());
  room.clickTheMiddleOf(room.screenBoxes()[1]);
  const JSON focused = room.page().evaluate(CAPTIONS_AND_SCREENS);
  report.check("room: with station 102 focused, its label shows under its big screen, which has no border, and 101's under its thumbnail, which has a thin border",
               captionsUnderTheirScreens(focused, labels) && focused["screens"][1]["border"] == JSON("none") && hasThinBorder(focused["screens"][0]) && focused["screens"][1]["height"].asNumber() > 1.5 * focused["screens"][0]["height"].asNumber(),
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
  report.check("room: the panel has two parts, Info with the name and the description of the room, and Help",
               shown["shown"] == JSON(true) && shown["parts"] == JSON::array({ "Info", "Help" }) && shown["name"] == given["name"] && shown["description"] == JSON(withoutBackquotes(given["description"].asString())), shown.stringify());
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

void RoomChecks::testRoomPageOffersTheCommandsAndHelpTheRoomGivesTheFocusedAlto(Report& report) const {
  if (skipsWithoutTheTwoStations(report, "the page offers the commands the two-stations room gives each Alto")) {
    return;
  }
  const JSON        twoStations = _rooms.named("two-stations.json");
  const std::string runHelp     = withoutBackquotes(_runs.named("diag.json")["help"].asString());
  const Room        room(_tests, Room::TWO_STATIONS_ROOM);
  room.statusOnceSettled();
  for (const size_t machine : { size_t(0), size_t(1) }) {
    room.clickTheMiddleOf(room.screenBoxes()[machine]);
    const JSON  shown = shownRun(room);
    const JSON& given = twoStations["machines"][machine]["commands"];
    report.check("room: the focused station " + std::to_string(machine + 1) + " of the two-stations room offers the commands rooms/two-stations.json gives it, in its order, not its run's, with the help of its run where the room gives none",
                 offersTheCommandsGiven(shown, given) && shown["button"] == JSON("Type " + given[0]["text"].asString()) && shown["help"] == JSON(runHelp),
                 JSON::object({ { "shown", shown }, { "given", given } }).stringify());
  }
  room.checkNoPageErrors(report);
  const Room served(_tests, Room::TWO_STATIONS_ROOM, { { "**/rooms/two-stations.json", App::servedRun(withHelpOnMachine(twoStations, 1, "Wait for `101`.")) } });
  served.statusOnceSettled();
  served.clickTheMiddleOf(served.screenBoxes()[1]);
  const JSON helped = shownRun(served);
  report.check("room: a machine that gives help in its room shows that help instead of its run's", helped["help"] == JSON("Wait for 101.") && helped["helpCodes"].stringify() == R"(["101"])", helped.stringify());
  served.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageOffersTheCommandsBesideTheCaptionOfTheFocusedAlto(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the page offers the commands of the focused Alto beside its caption")) {
    return;
  }
  const Room room(_tests);
  room.statusOnceSettled();
  const JSON overview = commandsBesideTheCaptionOf(room, NOT_FOCUSED);
  report.check("room: the overview shows no commands, neither in the masthead nor under a screen", !overview["shown"].asBoolean(), overview.stringify());
  room.clickTheMiddleOf(room.screenBoxes()[1]);
  const JSON xmsmall = commandsBesideTheCaptionOf(room, 1);
  report.check("room: the focused Alto II shows its commands and the button Type beside its caption, under its screen, not in the masthead, the label of every command whole",
               areBesideTheCaption(xmsmall), xmsmall.stringify());
  room.clickTheMiddleOf(room.screenBoxes()[0]);
  const JSON music = commandsBesideTheCaptionOf(room, 0);
  report.check("room: focusing the other Alto shows its commands beside its own caption", areBesideTheCaption(music), music.stringify());
  room.page().click("#roomOverview");
  const JSON back = commandsBesideTheCaptionOf(room, NOT_FOCUSED);
  report.check("room: back in the overview no commands show", !back["shown"].asBoolean(), back.stringify());
  room.checkNoPageErrors(report);
}

void RoomChecks::testRoomPageKeepsTheInputOnTheCommandsFromTheAlto(Report& report) const {
  if (Room::skipsWithoutItsResources(report, _resources, "the keys and clicks on the commands beside the focused Alto's caption do not reach the Alto")) {
    return;
  }
  const Room room(_tests, Room::MUSIC_XMSMALL_ROOM, {}, { { RECORD_INPUT_TO_THE_WORKERS, JSON() } });
  room.statusOnceSettled();
  room.clickTheMiddleOf(room.screenBoxes()[1]);
  room.page().evaluate("() => { window.interimInput = []; }");
  room.page().focus("#roomCommand");
  room.page().keyDown("ArrowDown");
  room.page().keyUp("ArrowDown");
  room.page().click("#roomTypeCommand");
  const JSON input = room.page().evaluate("() => window.interimInput");
  report.check("room: a key on the focused Alto's commands chooses among them and a click on Type sends the Alto only the paste of the command, no key and no mouse button",
               input.stringify() == R"json(["paste"])json", input.stringify());
  room.checkNoPageErrors(report);
}
