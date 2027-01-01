#include "RoomSchematicChecks.hpp"

#include "App.hpp"
#include "Route.hpp"


const std::string RoomSchematicChecks::WIRED    = R"json({"name":"Wired","machines":[{"label":"Client","drive0":null,"hostAddress":"101"},{"label":"Server","drive0":null,"hostAddress":"3","printer":"dover","trident0":"blank T-300"}]})json";
const std::string RoomSchematicChecks::UNWIRED  = R"json({"name":"Unwired","machines":[{"label":"One","drive0":null},{"label":"Two","drive0":null}]})json";
const std::string RoomSchematicChecks::RUN      = R"json({"name":"Run","drive0":null,"playsAudioDAC":true,"utilityPort":"hytype"})json";
const std::string RoomSchematicChecks::BARE_RUN = R"json({"name":"Bare","drive0":null,"roms":"roms/sieve"})json";
const std::string RoomSchematicChecks::SHOWN    = R"js(() => {
  const shown = selector => Array.from(document.querySelectorAll('#roomSchematic ' + selector)).filter(found => found.checkVisibility()).length;
  return { boxes: shown('.boxes rect'), cableNames: shown('.cableName'), devices: Array.from(document.querySelectorAll('#roomSchematic .device')).filter(found => found.checkVisibility()).map(found => found.getAttribute('aria-label')) };
})js";

RoomSchematicChecks::RoomSchematicChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void RoomSchematicChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testDrawsTheCableAndTheDevicesOfEachAlto(report); });
  checks.add([this](Report& report) { testDrawsTheBoxesOnWholePixels(report); });
  checks.add([this](Report& report) { testDrawsThemWithAnAltoFocusedToo(report); });
  checks.add([this](Report& report) { testDrawsTheDevicesOfTheOnlyAltoOfARun(report); });
  checks.add([this](Report& report) { testDrawsThemWithTheTitleBarsAndTheRoomButtonOffToo(report); });
  checks.add([this](Report& report) { testDrawsEachAltoAroundItsScreenAsChosen(report); });
  checks.add([this](Report& report) { testGoesToTheOverviewWhenADrawingIsChosen(report); });
  checks.add([this](Report& report) { testDrawsTheDevicesWithEachDrawnAlto(report); });
  checks.add([this](Report& report) { testNamesEachDrawnAltoOnItsMonitor(report); });
  checks.add([this](Report& report) { testOffersNothingWhereThereIsNothingToDraw(report); });
  checks.add([this](Report& report) { testDrawsEachDriveOnceItHasAPackFromTheComputer(report); });
  checks.add([this](Report& report) { testLightsEachDeviceAtWork(report); });
  checks.add([this](Report& report) { testLightsTheLampsOfTheDrawnDevicesWhileTheirAltoIsOn(report); });
  checks.add([this](Report& report) { testShowsTheSheetsOfTheDover(report); });
  checks.add([this](Report& report) { testCountsTheSheetsOfTheHyType(report); });
  checks.add([this](Report& report) { testShowsTheHyTypeTyping(report); });
  checks.add([this](Report& report) { testLightsTheTransceivers(report); });
  checks.add([this](Report& report) { testOpensTheHelpOfWhatIsDrawn(report); });
  checks.add([this](Report& report) { testOffersTheSheetsOrTheHelpOfAPrinter(report); });
}

std::unique_ptr<Room> RoomSchematicChecks::roomOf(const std::string& json, const Device& device) const {
  auto room = std::make_unique<Room>(_tests, "?room=rooms/wired.json", App::withoutPROMs({ { "**/rooms/wired.json", Route::fulfill(200, "application/json", json) } }), App::InitScripts{}, device);
  room->statusOnceSettled();
  return room;
}

void RoomSchematicChecks::toggleTheWiring(const Room& room) const {
  room.openSetup();
  room.page().click("#roomWiring");
  room.page().waitForTimeout(MOVE_MILLIS);
}

static const Device TINY        = Device::window(280, 280);
static const int    WIRED_BOXES = 22;
static const int    RUN_BOXES   = 8;

static JSON nothingDrawn() {
  return JSON::object({ { "boxes", 0 }, { "cableNames", 0 }, { "devices", JSON::array({}) } });
}

void RoomSchematicChecks::testDrawsTheCableAndTheDevicesOfEachAlto(Report& report) const {
  const std::string chosen = "() => document.getElementById('roomWiring').checked";
  for (const Device& device : { Device::window(1440, 900), Device::PHONES[1], TINY }) {
    const auto room       = roomOf(WIRED, device);
    const JSON atFirst    = JSON::array({ room->page().evaluate(chosen), room->page().evaluate(SHOWN) });
    toggleTheWiring(*room);
    const JSON onceHidden = JSON::array({ room->page().evaluate(chosen), room->page().evaluate(SHOWN) });
    report.check("room: on the " + device.name() + " the Ethernet and the devices of each Alto are drawn at first, until Cable and devices, in Setup, says otherwise",
                 atFirst[0] == JSON(true) && atFirst[1]["boxes"].asNumber() >= WIRED_BOXES && atFirst[1]["cableNames"] == JSON(1) && atFirst[1]["devices"] == JSON::array({ "Dover", "Trident T-300" }) && onceHidden == JSON::array({ false, nothingDrawn() }), JSON::array({ atFirst, onceHidden }).stringify());
    room->checkNoPageErrors(report);
  }
}

void RoomSchematicChecks::testDrawsTheBoxesOnWholePixels(Report& report) const {
  const std::string blurred = R"js(() => {
    const isWhole = length => Math.abs(length - Math.round(length)) < 0.001;
    return Array.from(document.querySelectorAll('#roomSchematic .boxes rect')).map(box => {
      const edge = Number(box.getAttribute('stroke-width')) / 2;
      const [x, y, width, height] = ['x', 'y', 'width', 'height'].map(name => Number(box.getAttribute(name)));
      return [x - edge, y - edge, x + width + edge, y + height + edge];
    }).filter(sides => !sides.every(isWhole));
  })js";
  const auto room  = roomOf(WIRED, Device::window(700, 900));
  const JSON shown = room->page().evaluate(SHOWN);
  const JSON found = room->page().evaluate(blurred);
  report.check("room: the boxes of the cable and the devices have their sides on whole pixels, so none looks blurred", shown["boxes"].asNumber() > 0 && found == JSON::array({}), found.stringify());
  room->checkNoPageErrors(report);
}

void RoomSchematicChecks::testDrawsThemWithAnAltoFocusedToo(Report& report) const {
  const auto room = roomOf(WIRED, Device::window(1440, 900));
  room->page().click("#altoTitle0 .enlarge");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON focused = room->page().evaluate(SHOWN);
  room->page().click("#altoTitle0 .enlarge");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON alone = room->page().evaluate(SHOWN);
  report.check("room: the cable and the devices are drawn with an Alto made larger too, and go while one is alone", focused["boxes"].asNumber() >= WIRED_BOXES && focused["devices"] == JSON::array({ "Dover", "Trident T-300" }) && alone == nothingDrawn(), JSON::array({ focused, alone }).stringify());
  room->checkNoPageErrors(report);
}

void RoomSchematicChecks::testDrawsTheDevicesOfTheOnlyAltoOfARun(Report& report) const {
  for (const Device& device : { Device::window(1440, 900), Device::IPHONE_15_PORTRAIT }) {
    const auto room = roomOf(RUN, device);
    const JSON shown = room->page().evaluate(SHOWN);
    report.check("room: on the " + device.name() + " the devices of the only Alto of a run are drawn at first too", shown["boxes"] == JSON(RUN_BOXES) && shown["cableNames"] == JSON(0) && shown["devices"] == JSON::array({ "Audio DAC", "HyType" }), shown.stringify());
    room->checkNoPageErrors(report);
  }
}

void RoomSchematicChecks::testDrawsThemWithTheTitleBarsAndTheRoomButtonOffToo(Report& report) const {
  const auto room = roomOf(WIRED, Device::window(1440, 900));
  room->openSetup();
  room->page().click("#roomTitles");
  room->page().click("#roomButton");
  room->closeSetup();
  room->page().click("#closeRoomPanel");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON shown = room->page().evaluate(SHOWN);
  report.check("room: the cable and the devices go only by their own switch: with the title bars and the room button off they are still drawn", shown["boxes"] == JSON(WIRED_BOXES) && shown["devices"] == JSON::array({ "Dover", "Trident T-300" }), shown.stringify());
  room->checkNoPageErrors(report);
}

void RoomSchematicChecks::testDrawsEachAltoAroundItsScreenAsChosen(Report& report) const {
  const std::string look = R"js(() => ({
    boxes: document.querySelectorAll('#altoDrawing rect').length,
    shadows: Array.from(document.querySelectorAll('#altoDrawing .shadow')).filter(shadow => document.getElementById(shadow.getAttribute('filter').slice(5, -1)) !== null).length,
    width: document.getElementById('altoScreen0').getBoundingClientRect().width,
    chosen: document.querySelector('#roomAltos .chosen').textContent
  }))js";
  for (const std::string& json : { WIRED, RUN }) {
    const auto room   = roomOf(json, Device::window(1440, 900));
    const auto choose = [&room](const std::string& value) {
      room->openSetup();
      room->page().click("#roomAltos label:has([value='" + value + "'])");
      room->page().waitForTimeout(MOVE_MILLIS);
    };
    const JSON screen = room->page().evaluate(look);
    choose("keyboard");
    const JSON withKeyboard = room->page().evaluate(look);
    choose("whole");
    const JSON whole = room->page().evaluate(look);
    choose("screen");
    const JSON again = room->page().evaluate(look);
    report.check("room: Altos, in Setup, shows the screen of each Alto at first, or draws the Alto around it with its keyboard or whole, the screen smaller each time",
                 screen["boxes"] == JSON(0) && screen["chosen"] == JSON("Screen") && again.stringify() == screen.stringify() && withKeyboard["boxes"].asNumber() > 0 && withKeyboard["chosen"] == JSON("With keyboard") && whole["boxes"].asNumber() > withKeyboard["boxes"].asNumber() && whole["chosen"] == JSON("Whole Alto") && screen["width"].asNumber() > withKeyboard["width"].asNumber() && withKeyboard["width"].asNumber() > whole["width"].asNumber(),
                 JSON::array({ screen, withKeyboard, whole, again }).stringify());
    report.check("room: each whole piece of a drawn Alto has a blurred shadow, and an Alto shown as its screen has none",
                 screen["shadows"] == JSON(0) && withKeyboard["shadows"].asNumber() >= 5 && whole["shadows"].asNumber() >= 5, JSON::array({ screen, withKeyboard, whole }).stringify());
    room->checkNoPageErrors(report);
  }
}

void RoomSchematicChecks::testGoesToTheOverviewWhenADrawingIsChosen(Report& report) const {
  const std::string look = "() => ({ inOverview: document.getElementById('roomOverview').disabled, isDrawn: document.querySelectorAll('#altoDrawing rect').length > 0 })";
  const auto        room  = roomOf(WIRED, Device::window(1440, 900));
  const auto        focus = [&room]() {
    room->page().click("#altoTitle1 .enlarge");
    room->page().waitForTimeout(MOVE_MILLIS);
  };
  const auto choose = [&room, &look](const std::string& value) {
    room->page().click("#roomAltos label:has([value='" + value + "'])");
    room->page().waitForTimeout(MOVE_MILLIS);
    return room->page().evaluate(look);
  };
  room->openSetup();
  focus();
  const JSON focused = room->page().evaluate(look);
  const JSON chosen  = choose("whole");
  focus();
  const JSON same = choose("whole");
  focus();
  const JSON screen   = choose("screen");
  const JSON away     = JSON::object({ { "inOverview", false }, { "isDrawn", false } });
  const JSON overview = JSON::object({ { "inOverview", true }, { "isDrawn", true } });
  report.check("room: choosing a drawing of the Altos with one focused goes to the overview, the drawing already chosen too, and choosing their screens stays where it is",
               focused == away && chosen == overview && same == overview && screen == away, JSON::array({ focused, chosen, same, screen }).stringify());
  room->checkNoPageErrors(report);
}

void RoomSchematicChecks::testDrawsTheDevicesWithEachDrawnAlto(Report& report) const {
  const std::string look = R"js(() => {
    const drawn = Array.from(document.querySelectorAll('#drawnDevices .device'));
    const boxes = document.getElementById('altoDrawing').getBoundingClientRect();
    return {
      icons: Array.from(document.querySelectorAll('#roomSchematic .device')).map(found => found.getAttribute('aria-label')),
      drawn: drawn.map(found => found.getAttribute('aria-label')),
      names: Array.from(document.querySelectorAll('#drawnDevices .deviceName')).map(found => found.textContent),
      inside: drawn.every(found => { const place = found.getBoundingClientRect(); return place.width > 0 && place.left >= boxes.left && place.right <= boxes.right && place.top >= boxes.top && place.bottom <= boxes.bottom; })
    };
  })js";
  const auto room   = roomOf(RUN, Device::window(1440, 900));
  const JSON screen = room->page().evaluate(look);
  room->openSetup();
  room->page().click("#roomAltos label:has([value='keyboard'])");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON withKeyboard = room->page().evaluate(look);
  toggleTheWiring(*room);
  const JSON off     = room->page().evaluate(look);
  const JSON devices = JSON::array({ "Audio DAC", "HyType" });
  const JSON none    = JSON::array({});
  report.check("room: the devices are icons by the screen of an Alto, and drawn beside its monitor, each with its name, where the Alto is drawn; Cable and devices hides both",
               screen["icons"] == devices && screen["drawn"] == none && withKeyboard["icons"] == none && withKeyboard["drawn"] == devices && withKeyboard["names"] == devices && withKeyboard["inside"] == JSON(true) && off["drawn"] == none,
               JSON::array({ screen, withKeyboard, off }).stringify());
  room->checkNoPageErrors(report);
  const auto wired = roomOf(WIRED, Device::window(1440, 900));
  wired->openSetup();
  wired->page().click("#roomAltos label:has([value='whole'])");
  wired->page().waitForTimeout(MOVE_MILLIS);
  const JSON whole = wired->page().evaluate(look);
  report.check("room: a Dover is drawn with its Alto too, inside the page and with its name", whole["icons"] == none && whole["drawn"] == JSON::array({ "Trident T-300", "Dover" }) && whole["names"] == whole["drawn"] && whole["inside"] == JSON(true), whole.stringify());
  wired->checkNoPageErrors(report);
}

void RoomSchematicChecks::testNamesEachDrawnAltoOnItsMonitor(Report& report) const {
  const std::string look = R"js(() => {
    const seen    = found => found.checkVisibility();
    const title   = document.getElementById('altoTitle0');
    const label   = title.querySelector('.label');
    const screen  = document.getElementById('altoScreen0').getBoundingClientRect();
    const place   = title.getBoundingClientRect();
    const sticker = label.getBoundingClientRect();
    const pressed = document.elementFromPoint(sticker.x + sticker.width / 2, sticker.y + sticker.height / 2);
    return {
      name:    label.textContent,
      isUnder: sticker.top >= screen.bottom,
      isTall:  place.height >= 44,
      opens:   title.querySelector('.name').contains(pressed),
      parts:   ['.name .icon', '.speed'].map(part => seen(title.querySelector(part))),
      opacity: getComputedStyle(title).opacity,
      width:   Math.round(screen.width)
    };
  })js";
  for (const std::string& json : { WIRED, RUN }) {
    for (const Device& device : { Device::window(1440, 900), Device::IPHONE_15_PORTRAIT }) {
      const auto room = roomOf(json, device);
      const JSON bar  = room->page().evaluate(look);
      room->openSetup();
      room->page().click("#roomAltos label:has([value='keyboard'])");
      room->page().waitForTimeout(MOVE_MILLIS);
      room->closeSetup();
      room->page().click("#closeRoomPanel");
      room->page().waitForTimeout(MOVE_MILLIS);
      const JSON sticker = room->page().evaluate(look);
      report.check("room: on the " + device.name() + " the name of a drawn Alto is on its monitor, under its screen, with nothing else of the title bar, and in a place as tall as a finger",
                   bar["isUnder"] == JSON(false) && sticker["name"] == bar["name"] && sticker["isUnder"] == JSON(true) && sticker["isTall"] == JSON(true) && sticker["opens"] == JSON(true) && sticker["parts"] == JSON::array({ false, false }), JSON::array({ bar, sticker }).stringify());
      room->page().click("#altoTitle0 .label");
      const JSON opened = room->page().evaluate("() => { const card = document.getElementById('altoCard0'); return { open: card.checkVisibility(), larger: card.querySelector('.enlarge').textContent }; }");
      while (room->page().evaluate("() => Module.roomPlacement().alone") == JSON(false)) {
        if (room->page().evaluate("() => document.getElementById('altoCard0').hidden") == JSON(true)) {
          room->page().click("#altoTitle0 .label");
        }
        room->page().click("#altoCard0 .enlarge");
        room->page().waitForTimeout(MOVE_MILLIS);
      }
      room->page().waitForTimeout(MOVE_MILLIS);
      const JSON alone = room->page().evaluate("() => ({ alone: Module.roomPlacement().alone, card: document.getElementById('altoCard0').checkVisibility(), bar: !document.getElementById('altoTitle0').classList.contains('sticker'), back: document.querySelector('#altoCard0 .reduce').textContent })");
      report.check("room: on the " + device.name() + " the name on the monitor opens the card of its Alto, which makes it larger until it is alone, with its title bar again",
                   opened == JSON::object({ { "open", true }, { "larger", "Larger" } }) && alone == JSON::object({ { "alone", true }, { "card", false }, { "bar", true }, { "back", "Smaller" } }), JSON::array({ opened, alone }).stringify());
      room->checkNoPageErrors(report);
    }
  }
  const auto room = roomOf(WIRED, Device::window(1440, 900));
  room->openSetup();
  room->page().click("#roomAltos label:has([value='whole'])");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON shown = room->page().evaluate(look);
  room->page().click("#roomTitles");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON hidden = room->page().evaluate(look);
  report.check("room: Title bars hides the names on the monitors too, and leaves the Altos as large", shown["opacity"] == JSON("1") && hidden["opacity"] == JSON("0") && shown["width"] == hidden["width"], JSON::array({ shown, hidden }).stringify());
  room->checkNoPageErrors(report);
}

void RoomSchematicChecks::testOffersNothingWhereThereIsNothingToDraw(Report& report) const {
  const std::string offered = "() => !document.getElementById('roomSetup').querySelector('[data-setting=cableAndDevices]').hidden";
  const auto        wired   = roomOf(WIRED, Room::WINDOW);
  const auto        unwired = roomOf(UNWIRED, Room::WINDOW);
  const JSON        both    = JSON::array({ wired->page().evaluate(offered), unwired->page().evaluate(offered) });
  report.check("room: Cable and devices is offered only in a room with a cable or a device", both == JSON::array({ true, false }), both.stringify());
  wired->checkNoPageErrors(report);
  unwired->checkNoPageErrors(report);
}

void RoomSchematicChecks::testDrawsEachDriveOnceItHasAPackFromTheComputer(Report& report) const {
  const std::string choosePack = R"js(drive => {
    const input = document.querySelectorAll('#altoCard0 .drive input')[drive];
    const files = new DataTransfer();
    files.items.add(new File([new Uint8Array(2 * 12 * 534)], 'chosen.dsk'));
    input.files = files.files;
    input.dispatchEvent(new Event('change'));
  })js";
  const std::string canChoose  = "() => Array.from(document.querySelectorAll('#altoCard0 .choosePack')).every(button => !button.disabled)";
  const std::string hasChosen  = "drive => document.querySelectorAll('#altoCard0 .pack')[drive].textContent.startsWith('chosen.dsk')";
  const std::string offered    = "() => !document.getElementById('roomSetup').querySelector('[data-setting=cableAndDevices]').hidden";
  const auto        room       = roomOf(BARE_RUN, Device::window(1440, 900));
  room->page().waitedForFunction(canChoose, JSON(), App::STATUS_TIMEOUT_MILLIS);
  const JSON        before     = JSON::array({ room->page().evaluate(offered), room->page().evaluate(SHOWN)["devices"] });
  room->page().evaluate(choosePack, JSON(1));
  room->page().waitedForFunction(hasChosen, JSON(1), App::STATUS_TIMEOUT_MILLIS);
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON after = JSON::array({ room->page().evaluate(offered), room->page().evaluate(SHOWN)["devices"] });
  report.check("room: a pack from the computer put in the empty drive 1 of an Alto draws its second drive, and Cable and devices is offered from then on",
               before == JSON::array({ false, JSON::array({}) }) && after == JSON::array({ true, JSON::array({ "Diablo 31" }) }), JSON::array({ before, after }).stringify());
  room->page().evaluate(choosePack, JSON(0));
  room->page().waitedForFunction(hasChosen, JSON(0), App::STATUS_TIMEOUT_MILLIS);
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON both = room->page().evaluate(SHOWN)["devices"];
  room->openSetup();
  room->page().click("#roomAltos label:has([value='keyboard'])");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON onTheDesk = room->page().evaluate("() => Array.from(document.querySelectorAll('#drawnDevices .deviceName')).map(name => name.textContent)");
  report.check("room: a pack from the computer put in drive 0 draws the first drive too, as an icon by the screen and as its light and its name on the desk of an Alto drawn with its keyboard",
               both == JSON::array({ "Diablo 31", "Diablo 31" }) && onTheDesk == JSON::array({ "Diablo 31", "Diablo 31" }), JSON::array({ both, onTheDesk }).stringify());
  room->page().click("#roomAltos label:has([value='whole'])");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON packs = room->page().evaluate("() => Array.from(document.querySelectorAll('#drawnDevices .packLabel')).map(pack => pack.textContent)");
  report.check("room: the label on the glass of each drive of a whole Alto names its pack", packs == JSON::array({ "chosen", "chosen" }), packs.stringify());
}

void RoomSchematicChecks::testLightsTheLampsOfTheDrawnDevicesWhileTheirAltoIsOn(Report& report) const {
  const std::string waiting = "{\"name\":\"Waiting\",\"drive0\":null,\"printer\":\"dover\",\"power\":\"button\"}";
  const std::string lit     = "() => ['#6fd36a', '#264925'].map(color => document.querySelectorAll(`#altoDrawing rect[fill='${color}']`).length)";
  const auto        room    = roomOf(waiting, Device::window(1440, 900));
  room->openSetup();
  room->page().click("#roomAltos label:has([value='whole'])");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON off = room->page().evaluate(lit);
  room->page().evaluate("() => showThePower(0, false)");
  const JSON on = room->page().evaluate(lit);
  report.check("room: an Alto that waits for its button has the green lamp of its Dover dark, and lit once it is on", off == JSON::array({ 0, 1 }) && on == JSON::array({ 1, 0 }), JSON::array({ off, on }).stringify());
  room->checkNoPageErrors(report);
}

static const std::string PRINT = R"js(sheets => {
  const png = Uint8Array.from(atob('iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAAAAAA6fptVAAAACklEQVR4nGP4DwABAQEAG7buVgAAAABJRU5ErkJggg=='), letter => letter.charCodeAt(0));
  for (let sheet = 1; sheet <= sheets; sheet++) {
    Module.onAltoPagePrinted(0, sheet, png);
  }
})js";

void RoomSchematicChecks::testShowsTheSheetsOfTheDover(Report& report) const {
  const std::string dover = "{\"name\":\"Dover\",\"drive0\":null,\"printer\":\"dover\"}";
  const std::string look  = R"js(() => {
    const mark   = document.querySelector('#printerSheets .sheetsMark text');
    const button = document.querySelector('#printerSheets button');
    return { mark: mark && mark.textContent, piled: document.querySelectorAll('#printerSheets img').length, button: button && button.getAttribute('aria-label') };
  })js";
  const std::string reached = R"js(() => {
    const place = document.querySelector('#printerSheets button').getBoundingClientRect();
    return document.elementFromPoint(place.x + place.width / 2, place.y + place.height / 2) === document.querySelector('#printerSheets button');
  })js";
  const auto room   = roomOf(dover, Device::window(1440, 900));
  const JSON none   = room->page().evaluate(look);
  room->page().evaluate(PRINT, JSON(2));
  const JSON iconic = room->page().evaluate(look);
  room->openSetup();
  room->page().click("#roomAltos label:has([value='whole'])");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON drawn  = room->page().evaluate(look);
  const JSON inHand = room->page().evaluate(reached);
  room->page().evaluate(PRINT, JSON(10));
  const JSON many   = room->page().evaluate(look);
  report.check("room: the sheets of the Dover are counted on a small paper by its icon, and pile up in its box where it is drawn, the last eight of them, with a button that opens them",
               none == JSON::object({ { "mark", JSON() }, { "piled", 0 }, { "button", JSON() } }) && iconic == JSON::object({ { "mark", "2" }, { "piled", 0 }, { "button", "Open the 2 sheets printed by Dover" } }) &&
                 drawn == JSON::object({ { "mark", "2" }, { "piled", 2 }, { "button", "Open the 2 sheets printed by Dover" } }) && inHand == JSON(true) && many["mark"] == JSON("12") && many["piled"] == JSON(8),
               JSON::array({ none, iconic, drawn, inHand, many }).stringify());
  room->checkNoPageErrors(report);
}

void RoomSchematicChecks::testCountsTheSheetsOfTheHyType(Report& report) const {
  const std::string hyType = "{\"name\":\"Gypsy\",\"drive0\":null,\"utilityPort\":\"hytype\"}";
  const std::string look   = R"js(() => {
    const mark   = document.querySelector('#printerSheets .sheetsMark');
    const button = document.querySelector('#printerSheets button');
    if (mark === null) {
      return null;
    }
    const isOverThePaper = (mark.compareDocumentPosition(document.getElementById('typedPaper')) & Node.DOCUMENT_POSITION_PRECEDING) !== 0;
    return { mark: mark.textContent, piled: document.querySelectorAll('#printerSheets img').length, button: button.getAttribute('aria-label'), isOverThePaper: isOverThePaper };
  })js";
  const auto counted = [](const std::string& sheets, const std::string& button) { return JSON::object({ { "mark", sheets }, { "piled", 0 }, { "button", button }, { "isOverThePaper", true } }); };
  const auto room    = roomOf(hyType, Device::window(1440, 900));
  const JSON none    = room->page().evaluate(look);
  room->page().evaluate(PRINT, JSON(1));
  const JSON iconic = room->page().evaluate(look);
  room->openSetup();
  room->page().click("#roomAltos label:has([value='whole'])");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON drawn = room->page().evaluate(look);
  room->page().evaluate(PRINT, JSON(2));
  const JSON more = room->page().evaluate(look);
  report.check("room: the sheets of the HyType are counted on a small paper, by its icon and on its drawing, over what it types, with no pile",
               none == JSON() && iconic == counted("1", "Open the sheet printed by Gypsy") && drawn == iconic && more == counted("3", "Open the 3 sheets printed by Gypsy"),
               JSON::array({ none, iconic, drawn, more }).stringify());
  room->checkNoPageErrors(report);
}

void RoomSchematicChecks::testLightsTheTransceivers(Report& report) const {
  const std::string pair  = "{\"name\":\"Pair\",\"machines\":[{\"label\":\"One\",\"drive0\":null,\"hostAddress\":\"101\"},{\"label\":\"Two\",\"drive0\":null,\"hostAddress\":\"102\"}]}";
  const std::string light = R"js(([machine, color, work]) => {
    const states = Array.from({ length: 15 }, () => ({ work: 0, isOn: false, color: 0x50555d, brightness: 1 }));
    states[14] = { work: work, isOn: work !== 0, color: color, brightness: 1 };
    Module.onAltoLights(machine, states);
  })js";
  const std::string look  = R"js(() => Array.from(document.querySelectorAll('#deviceLights .glow')).filter(glow => getComputedStyle(glow).visibility === 'visible').map(glow => glow.getAttribute('fill')))js";
  const auto room         = roomOf(pair, Device::window(1440, 900));
  const JSON silent       = room->page().evaluate(look);
  const std::string line  = R"js(() => {
    const signal = document.querySelector('#roomSchematic .signal');
    return { isOn: signal.classList.contains('on'), fills: Array.from(new Set(Array.from(signal.querySelectorAll('rect')).map(rect => getComputedStyle(rect).fill))) };
  })js";
  const JSON quiet = room->page().evaluate(line);
  room->page().evaluate(light, JSON::array({ 0, 0xffb020, 2 }));
  room->page().evaluate(light, JSON::array({ 1, 0x8ab4ff, 1 }));
  const JSON sent   = room->page().evaluate(look);
  const JSON packet = room->page().evaluate(line);
  room->page().evaluate(light, JSON::array({ 0, 0xff5a4d, 3 }));
  const JSON clash = room->page().evaluate(line);
  room->page().evaluate(light, JSON::array({ 0, 0x50555d, 0 }));
  room->page().evaluate(light, JSON::array({ 1, 0x50555d, 0 }));
  const JSON after = room->page().evaluate(line);
  report.check("room: the transceiver of each Alto on the cable has a light, amber when it sends and light blue when it receives", silent == JSON::array({}) && sent == JSON::array({ "#ffb020", "#8ab4ff" }), JSON::array({ silent, sent }).stringify());
  report.check("room: a thin line inside the cable lights up with each packet, whoever sends it, in red with a collision, and goes off after it",
               quiet["isOn"] == JSON(false) && packet == JSON::object({ { "isOn", true }, { "fills", JSON::array({ "rgb(138, 180, 255)" }) } }) && clash == JSON::object({ { "isOn", true }, { "fills", JSON::array({ "rgb(255, 90, 77)" }) } }) && after["isOn"] == JSON(false),
               JSON::array({ quiet, packet, clash, after }).stringify());
  room->checkNoPageErrors(report);
}

void RoomSchematicChecks::testShowsTheHyTypeTyping(Report& report) const {
  const std::string hyType = "{\"name\":\"HyType\",\"drive0\":null,\"utilityPort\":\"hytype\"}";
  const std::string type   = "work => Module.onAltoTyping(0, work)";
  const std::string look   = R"js(() => {
    const paper    = document.querySelector('#typedPaper canvas');
    const carriage = document.querySelector('#typedPaper .carriage');
    if (paper === null || carriage.offsetParent === null) {
      return null;
    }
    const pixels = paper.getContext('2d').getImageData(0, 0, paper.width, paper.height).data;
    return { inked: pixels.some(value => value !== 0), top: paper.getBoundingClientRect().top, left: carriage.getBoundingClientRect().left };
  })js";
  const JSON letter = JSON::object({ { "hasNewSheet", false }, { "across", 0.2 }, { "down", 0.1 }, { "strikes", JSON::array({ JSON::object({ { "across", 0.2 }, { "down", 0.1 } }) }) } });
  const JSON line   = JSON::object({ { "hasNewSheet", false }, { "across", 0.7 }, { "down", 0.3 }, { "strikes", JSON::array({}) } });
  const JSON sheet  = JSON::object({ { "hasNewSheet", true }, { "across", 0 }, { "down", 0.1 }, { "strikes", JSON::array({}) } });
  const auto room   = roomOf(hyType, Device::window(1440, 900));
  room->openSetup();
  room->page().click("#roomAltos label:has([value='whole'])");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON atRest = room->page().evaluate(look);
  room->page().evaluate(type, letter);
  const JSON typed = room->page().evaluate(look);
  room->page().evaluate(type, line);
  const JSON fed = room->page().evaluate(look);
  room->page().evaluate(type, sheet);
  const JSON blank = room->page().evaluate(look);
  report.check("room: the HyType types on its paper, which rises line by line as its carriage goes along it, and takes a blank sheet after the last line",
               atRest == JSON() && typed["inked"] == JSON(true) && fed["inked"] == JSON(true) && fed["top"].asNumber() < typed["top"].asNumber() && fed["left"].asNumber() > typed["left"].asNumber() && blank["inked"] == JSON(false),
               JSON::array({ atRest, typed, fed, blank }).stringify());
  room->checkNoPageErrors(report);
}

void RoomSchematicChecks::testLightsEachDeviceAtWork(Report& report) const {
  const std::string sounding = "{\"name\":\"Sounding\",\"drive0\":null,\"utilityPort\":\"loudspeaker\",\"trident0\":\"blank T-80\"}";
  const std::string work     = R"js(lit => {
    const states = Array.from({ length: 15 }, () => ({ work: 0, isOn: false, color: 0x50555d, brightness: 1 }));
    lit.forEach(([light, color]) => { states[light] = { isOn: true, color: color, brightness: 1 }; });
    Module.onAltoLights(0, states);
  })js";
  const std::string look     = R"js(() => {
    const seen = found => found !== null && getComputedStyle(found).visibility === 'visible';
    const wave = document.querySelector('#deviceLights .wave');
    return {
      lamps: document.querySelectorAll('#deviceLights .lamp').length,
      lit:   Array.from(document.querySelectorAll('#deviceLights .glow')).filter(seen).map(glow => glow.getAttribute('fill')),
      waves: seen(wave) ? getComputedStyle(wave).animationPlayState : null
    };
  })js";
  const JSON loudspeaker = JSON::array({ JSON::array({ 3, 0x8ab4ff }) });
  const JSON trident     = JSON::array({ JSON::array({ 4, 0xffb020 }) });
  const auto room        = roomOf(sounding, Device::window(1440, 900));
  room->page().showMotion(true);
  const JSON atRest = room->page().evaluate(look);
  room->page().evaluate(work, loudspeaker);
  const JSON sounds = room->page().evaluate(look);
  room->page().evaluate("() => { document.getElementById('roomPaused').hidden = false; }");
  const JSON paused = room->page().evaluate(look);
  room->page().evaluate("() => { document.getElementById('roomPaused').hidden = true; }");
  room->page().evaluate(work, trident);
  const JSON writes = room->page().evaluate(look);
  room->openSetup();
  room->page().click("#roomAltos label:has([value='whole'])");
  room->page().waitForTimeout(MOVE_MILLIS);
  const JSON whole = room->page().evaluate(look);
  report.check("room: each device has a light, off at rest, light blue with waves for a loudspeaker that sounds, which stop with the room paused, and amber for a drive that writes",
               atRest == JSON::object({ { "lamps", 2 }, { "lit", JSON::array({}) }, { "waves", JSON() } }) && sounds == JSON::object({ { "lamps", 2 }, { "lit", JSON::array({ "#8ab4ff" }) }, { "waves", "running" } }) &&
                 paused["waves"] == JSON("paused") && writes == JSON::object({ { "lamps", 2 }, { "lit", JSON::array({ "#ffb020" }) }, { "waves", JSON() } }),
               JSON::array({ atRest, sounds, paused, writes }).stringify());
  report.check("room: a whole Alto has the light of its first drive too, and a drawing chosen while a device works shows it lit", whole["lamps"] == JSON(3) && whole["lit"] == JSON::array({ "#ffb020" }), whole.stringify());
  room->checkNoPageErrors(report);
}

void RoomSchematicChecks::testOpensTheHelpOfWhatIsDrawn(Report& report) const {
  const std::string touched = R"js(() => ({
    panel: document.getElementById('roomPanel').checkVisibility(),
    using: document.getElementById('roomUse').open,
    open: Array.from(document.querySelectorAll('#roomUsingInterim details[data-section][open]')).filter(section => section.checkVisibility()).map(section => section.dataset.section + ': ' + section.querySelector('summary').textContent),
    inSight: Array.from(document.querySelectorAll('#roomUsingInterim details[open] > summary')).some(summary => { const box = summary.getBoundingClientRect(); return document.elementFromPoint(box.x + 20, box.y + box.height / 2) === summary; }),
    focused: Module.roomFocused(),
    keyboard: document.activeElement.id
  }))js";
  struct Touch {
    std::string portrait;
    std::string label;
    JSON        open;
  };
  const std::vector<Touch> touches = {
    { "screen", "About the Ethernet", JSON::array({ "ethernet: Ethernet" }) },
    { "screen", "About the Trident T-300", JSON::array({ "disks: Disks" }) },
    { "screen", "About the Dover", JSON::array({ "printers: Printed sheets" }) },
    { "keyboard", "How to use the mouse", JSON::array({ "mouse: Mouse", "mouse: With your fingers" }) },
    { "keyboard", "How to use the keyboard", JSON::array({ "keyboard: Keyboard" }) },
    { "keyboard", "About the Trident T-300", JSON::array({ "disks: Disks" }) },
    { "whole", "About the Dover", JSON::array({ "printers: Printed sheets" }) },
    { "whole", "About the Diablo", JSON::array({ "disks: Disks" }) },
  };
  for (const Device& device : { Device::window(1440, 900), Device::IPHONE_15_PORTRAIT }) {
    const auto room = roomOf(WIRED, device);
    for (const Touch& touch : touches) {
      room->openSetup();
      room->page().click("#roomAltos label:has([value='" + touch.portrait + "'])");
      room->page().waitForTimeout(MOVE_MILLIS);
      room->closeSetup();
      room->page().click("#closeRoomPanel");
      room->page().waitForTimeout(MOVE_MILLIS);
      room->page().evaluate("() => { const buttons = Array.from(document.querySelectorAll('#helpPlaces button')); const last = buttons.filter(button => button.title === '" + touch.label + "').pop(); buttons.forEach(button => button.toggleAttribute('data-touched', button === last)); }");
      room->page().click("#helpPlaces [data-touched]");
      const JSON shown = room->page().evaluate(touched);
      report.check("room: on the " + device.name() + ", with the Altos drawn as " + touch.portrait + ", touching " + touch.label + " opens the panel at its help, and the focus and the keyboard stay where they were",
                   shown == JSON::object({ { "panel", true }, { "using", true }, { "open", touch.open }, { "inSight", true }, { "focused", 0 }, { "keyboard", "roomScreens" } }), shown.stringify());
    }
    room->checkNoPageErrors(report);
  }
}

void RoomSchematicChecks::testOffersTheSheetsOrTheHelpOfAPrinter(Report& report) const {
  const std::string look = R"js(() => {
    const menu = document.getElementById('printerMenu');
    const box  = menu.getBoundingClientRect();
    return {
      offers: menu.checkVisibility() ? Array.from(menu.querySelectorAll('button')).map(button => button.textContent) : [],
      inSight: box.left >= 0 && box.top >= 0 && box.right <= innerWidth && box.bottom <= innerHeight,
      panel: document.getElementById('roomPanel').checkVisibility(),
      opened: window.openedTabs
    };
  })js";
  const std::string touch = R"js(place => {
    const box = document.querySelector(place).getBoundingClientRect();
    document.elementFromPoint(box.x + box.width / 2, box.y + box.height / 2).click();
  })js";
  const std::string keepTheTabs = "() => { window.openedTabs = 0; window.open = () => { window.openedTabs++; return null; }; }";
  const auto        shows       = [](const JSON& offers, bool panel, int opened) { return JSON::object({ { "offers", offers }, { "inSight", true }, { "panel", panel }, { "opened", opened } }); };
  struct Printer {
    std::string name;
    std::string run;
  };
  const std::vector<Printer> printers = { { "Dover", R"json({"name":"Laser","drive0":null,"printer":"dover"})json" }, { "HyType", RUN } };
  for (const Device& device : { Device::window(1440, 900), Device::IPHONE_15_PORTRAIT }) {
    for (const Printer& printer : printers) {
      for (const std::string& portrait : { "screen", "whole" }) {
        const auto        room  = roomOf(printer.run, device);
        const std::string place = "#helpPlaces [title='About the " + printer.name + "']";
        const std::string where = "room: on the " + device.name() + ", with the Altos drawn as " + portrait + ", touching the " + printer.name + " ";
        room->page().evaluate(keepTheTabs);
        room->openSetup();
        room->page().click("#roomAltos label:has([value='" + portrait + "'])");
        room->page().waitForTimeout(MOVE_MILLIS);
        room->closeSetup();
        room->page().click("#closeRoomPanel");
        room->page().waitForTimeout(MOVE_MILLIS);
        room->page().evaluate(touch, JSON(place));
        const JSON bare = room->page().evaluate(look);
        room->page().click("#closeRoomPanel");
        room->page().waitForTimeout(MOVE_MILLIS);
        room->page().evaluate(PRINT, JSON(2));
        room->page().evaluate(touch, JSON(place));
        JSON offered = room->page().evaluate(look);
        room->page().click("#printerMenu button:first-child");
        const JSON sheets   = room->page().evaluate(look);
        const JSON keyboard = room->page().evaluate("() => document.activeElement.id");
        room->page().evaluate(touch, JSON("#printerSheets button"));
        room->page().click("#printerMenu button:last-child");
        const JSON helped = room->page().evaluate(look);
        const JSON offers = JSON::array({ "See the 2 sheets", "About the " + printer.name });
        report.check(where + "opens its help while it has no sheets", bare == shows(JSON::array({}), true, 0), bare.stringify());
        report.check(where + "offers its sheets or its help once it has printed", offered["offers"] == offers && offered["inSight"] == JSON(true) && offered["panel"] == JSON(false), offered.stringify());
        report.check(where + "and choosing its sheets opens them, and its help the panel, and the Alto has the keyboard again", sheets == shows(JSON::array({}), false, 1) && helped == shows(JSON::array({}), true, 1) && keyboard == JSON("roomScreens"), JSON::array({ sheets, helped, keyboard }).stringify());
      }
    }
  }
}
