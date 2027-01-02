#include "SetupChecks.hpp"

#include "Page.hpp"
#include "Route.hpp"


const std::string SetupChecks::TWO_ALTOS        = R"json({"name":"Two","machines":[{"label":"101 Alto II XM","hostAddress":"101","drive0":null},{"label":"102 Alto II XM","hostAddress":"102","drive0":null}]})json";
const std::string SetupChecks::PROPOSING        = R"json({"name":"Two","setup":{"titleBars":false,"hardwareSound":true,"altos":"whole","background":"black","border":"black"},"machines":[{"label":"101 Alto II XM","drive0":null},{"label":"102 Alto II XM","drive0":null}]})json";
const std::string SetupChecks::LOUD             = R"json({"name":"Two","setup":{"hardwareSound":true},"machines":[{"label":"101 Alto II XM","drive0":null}]})json";
const std::string SetupChecks::PREPARED         = R"json({"name":"Prepared","machines":[{"label":"Here","drive0":null}],"snapshots":[{"label":"Ready","file":"snapshots/ready.snapshot"}]})json";
const std::string SetupChecks::SETUP            = R"js(() => {
  const setup = document.getElementById('roomSetup');
  const text  = selector => {
    const found = setup.querySelector(selector);
    return found.checkVisibility() ? found.textContent : '';
  };
  return {
    open:    setup.checkVisibility(),
    start:   text('#setupStart'),
    origin:  text('#setupOrigin'),
    offer:   text('#setupOffer p'),
    take:    text('#setupTake'),
    marks:   Array.from(setup.querySelectorAll('.proposed')).filter(mark => mark.checkVisibility()).map(mark => mark.textContent),
    keptOff: text('[data-setting=hardwareSound] .switchName > span:last-child'),
    back:    text('#setupBack').trim(),
    go:      text('#setupGo > span'),
    skips:   document.getElementById('roomSkipSetup').checked,
    values:  setup.querySelector('#roomHardwareSound').checked + ' ' + setup.querySelector('#roomTitles').checked + ' ' + setup.querySelector('[name=roomAltos]:checked').value,
    status:  document.getElementById('roomStatus').textContent
  };
})js";
const std::string SetupChecks::IS_OPEN          = "() => window.interimReady && document.getElementById('roomSetup').checkVisibility()";
const std::string SetupChecks::IS_CLOSED        = "() => window.interimReady && started !== undefined && room !== null && !document.getElementById('roomSetup').checkVisibility() && /^(Running|Not started)/.test(document.getElementById('roomStatus').textContent)";
const std::string SetupChecks::KEPT             = "() => JSON.parse(localStorage.getItem('interim.setup.rooms/two.json') || 'null')";
const std::string SetupChecks::LAYOUT           = R"js(() => {
  const box   = element => element.getBoundingClientRect();
  const setup = document.getElementById('roomSetup');
  const go    = box(document.getElementById('setupGo'));
  return {
    beside: Array.from(document.querySelectorAll('#roomScreens > canvas')).every(canvas => box(canvas).right <= box(setup).left + 0.5),
    whole:  box(setup).left === 0 && box(setup).right === innerWidth && box(setup).top === 0 && box(setup).bottom === innerHeight,
    wide:   setup.scrollWidth <= setup.clientWidth && Array.from(setup.querySelectorAll('.switch, .look')).every(row => row.scrollWidth <= row.clientWidth),
    alone:  !document.getElementById('roomPanel').checkVisibility(),
    go:     go.bottom <= innerHeight && go.height >= 44
  };
})js";
const std::string SetupChecks::IS_CHOOSING      = "() => document.getElementById('roomStatus').textContent.startsWith('Choose') && document.getElementById('roomChoice').checkVisibility()";
const std::string SetupChecks::OWN_SETUP_BUTTON = "() => document.getElementById('chooseSetup').checkVisibility()";

SetupChecks::SetupChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void SetupChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testFirstTimeAsksAndNothingRunsUntilSTART(report); });
  checks.add([this](Report& report) { testReturnStarts(report); });
  checks.add([this](Report& report) { testRoomNotSkippedAsksEachTime(report); });
  checks.add([this](Report& report) { testARoomStartsAsTheLastDemo(report); });
  checks.add([this](Report& report) { testProposalIsAskedOnceAndMarked(report); });
  checks.add([this](Report& report) { testProposalIsTakenAndGivenBack(report); });
  checks.add([this](Report& report) { testSoundOfTheLastDemoStaysOff(report); });
  checks.add([this](Report& report) { testBackReturnsToTheStartsAndLosesWhatWasTouched(report); });
  checks.add([this](Report& report) { testStartsHaveSetupOnlyWhereItIsSkipped(report); });
  checks.add([this](Report& report) { testChangesWhileRunningAreSeenAndKept(report); });
  checks.add([this](Report& report) { testSetupLeavesTheAltosInSight(report); });
  checks.add([this](Report& report) { testSetupCoversAnUprightPhoneToStart(report); });
  checks.add([this](Report& report) { testSnapshotCarriesTheSetup(report); });
  checks.add([this](Report& report) { testSnapshotShowsItsScreensBehindSetup(report); });
  checks.add([this](Report& report) { testPageOfOneDemoDoesNotAsk(report); });
}

App::InitScripts SetupChecks::asking(const std::string& kept, const std::string& last) {
  const std::string keep = R"js(([kept, last]) => {
    if (sessionStorage.getItem('interim.test.kept') === null) {
      sessionStorage.setItem('interim.test.kept', 'yes');
      if (kept !== '') { localStorage.setItem('interim.setup.rooms/two.json', kept); }
      if (last !== '') { localStorage.setItem('interim.setup.last', last); }
    }
  })js";
  return { { Page::ASK_FOR_THE_SETUP, JSON() }, { keep, JSON::array({ kept, last }) } };
}

std::unique_ptr<Room> SetupChecks::roomOf(const std::string& json, const App::InitScripts& initScripts, const Device& device) const {
  return std::make_unique<Room>(_tests, "?room=rooms/two.json", App::withoutPROMs({ { "**/rooms/two.json", Route::fulfill(200, "application/json", json) } }), initScripts, device);
}

std::unique_ptr<Room> SetupChecks::openedOn(const std::string& json, const App::InitScripts& initScripts, const Device& device) const {
  auto room = roomOf(json, initScripts, device);
  room->page().waitForFunction(IS_OPEN, JSON(), FILL_MILLIS);
  return room;
}

std::unique_ptr<Room> SetupChecks::preparedRoom(const App::InitScripts& initScripts) const {
  auto room = std::make_unique<Room>(_tests, "?room=rooms/two.json",
                                     App::withoutPROMs({ { "**/rooms/two.json", Route::fulfill(200, "application/json", PREPARED) },
                                                         { "**/app/snapshots.json", Route::fulfill(200, "application/json", R"(["snapshots/ready.snapshot"])") },
                                                         { "**/snapshots/ready.snapshot", Route::notFound() } }),
                                     initScripts);
  room->page().waitForFunction(IS_CHOOSING, JSON(), FILL_MILLIS);
  return room;
}

JSON SetupChecks::setupOf(const Room& room) {
  return room.page().evaluate(SETUP);
}

JSON SetupChecks::keptOf(const Room& room) {
  return room.page().evaluate(KEPT);
}

bool SetupChecks::hasStartedNothing(const Room& room) {
  return room.page().workers().empty();
}

void SetupChecks::openAgain(const Room& room) {
  room.page().evaluate("() => { location.reload(); }");
  room.page().waitForTimeout(500);
}

void SetupChecks::testFirstTimeAsksAndNothingRunsUntilSTART(Report& report) const {
  const auto room  = openedOn(TWO_ALTOS, asking());
  const JSON shown = setupOf(*room);
  report.check("setup: a room never started opens Setup, with the skip marked, the way to the Lobby and START, and nothing runs",
               shown["status"] == JSON("Nothing runs until START.") && shown["skips"] == JSON(true) && shown["back"] == JSON("Lobby") && shown["go"] == JSON("START") && shown["marks"] == JSON::array({}) && shown["offer"] == JSON("") && shown["origin"] == JSON("") && hasStartedNothing(*room) && keptOf(*room) == JSON(),
               shown.stringify());
  room->page().click("#roomTitles");
  const JSON touched = setupOf(*room);
  report.check("setup: what is touched becomes yours, is seen in the room behind and is not kept yet",
               touched["origin"] == JSON("Yours") && room->page().evaluate("() => document.getElementById('roomScreens').classList.contains('withoutTitles')") == JSON(true) && keptOf(*room) == JSON(), touched.stringify());
  room->page().click("#setupGo");
  room->page().waitForFunction(IS_CLOSED, JSON(), FILL_MILLIS);
  const JSON kept = keptOf(*room);
  report.check("setup: START keeps the setup of the room", kept["setup"]["titleBars"] == JSON(false) && kept["skipsSetup"] == JSON(true), kept.stringify());
  openAgain(*room);
  room->page().waitForFunction(IS_CLOSED, JSON(), FILL_MILLIS);
  report.check("setup: the next time the room starts at once, as it was left", setupOf(*room)["values"] == JSON("true false screen") && room->page().evaluate("() => document.getElementById('roomScreens').classList.contains('withoutTitles')") == JSON(true), setupOf(*room).stringify());
  room->checkNoPageErrors(report);
}

void SetupChecks::testReturnStarts(Report& report) const {
  const auto room = openedOn(TWO_ALTOS, asking());
  room->page().click("#roomTitles");
  room->page().keyDown("Enter");
  room->page().keyUp("Enter");
  const bool starts = room->page().waitedForFunction(IS_CLOSED, JSON(), FILL_MILLIS);
  report.check("setup: Return is START, also once a switch was touched", starts && keptOf(*room)["setup"]["titleBars"] == JSON(false), keptOf(*room).stringify());
  room->checkNoPageErrors(report);
}

void SetupChecks::testRoomNotSkippedAsksEachTime(Report& report) const {
  const auto room = openedOn(TWO_ALTOS, asking());
  room->page().click("#roomSkipSetup");
  room->page().click("#setupGo");
  room->page().waitForFunction(IS_CLOSED, JSON(), FILL_MILLIS);
  openAgain(*room);
  const bool asks  = room->page().waitedForFunction(IS_OPEN, JSON(), FILL_MILLIS);
  const JSON shown = setupOf(*room);
  report.check("setup: with the skip off the room asks again, with yours", asks && shown["skips"] == JSON(false) && shown["origin"] == JSON("Yours"), shown.stringify());
  room->checkNoPageErrors(report);
}

void SetupChecks::testARoomStartsAsTheLastDemo(Report& report) const {
  const auto room  = openedOn(TWO_ALTOS, asking("", R"json({"titleBars":false,"altos":"keyboard"})json"));
  const JSON shown = setupOf(*room);
  report.check("setup: a room never started has what the last demo had, and says so", shown["origin"] == JSON("As in your last demo") && shown["values"] == JSON("true false keyboard"), shown.stringify());
  room->checkNoPageErrors(report);
}

static const std::string YOURS = R"json({"setup":{"titleBars":true,"hardwareSound":false},"skipsSetup":true})json";

void SetupChecks::testProposalIsAskedOnceAndMarked(Report& report) const {
  const auto room  = openedOn(PROPOSING, asking(YOURS));
  const JSON shown = setupOf(*room);
  report.check("setup: a demo that proposes what is not yours asks, though you skip it, keeps yours and marks each difference",
               shown["offer"] == JSON("This demo comes with 4 settings that are not yours. Yours are kept unless you take them.") && shown["take"] == JSON("Use the demo’s") && shown["values"] == JSON("false true screen") &&
               shown["marks"] == JSON::array({ "Demo: off", "Demo: on", "Demo: Whole Alto", "Demo: Black" }),
               shown.stringify());
  room->page().click("#setupGo");
  room->page().waitForFunction(IS_CLOSED, JSON(), FILL_MILLIS);
  openAgain(*room);
  const bool starts = room->page().waitedForFunction(IS_CLOSED, JSON(), FILL_MILLIS);
  report.check("setup: the same proposal is not asked again", starts, setupOf(*room).stringify());
  room->checkNoPageErrors(report);
}

void SetupChecks::testProposalIsTakenAndGivenBack(Report& report) const {
  const auto room = openedOn(PROPOSING, asking(YOURS));
  room->page().click("#setupTake");
  const JSON taken = setupOf(*room);
  room->page().click("#setupTake");
  const JSON back = setupOf(*room);
  report.check("setup: the proposal is taken with one button, its sound too, and the same button gives yours back",
               taken["values"] == JSON("true false whole") && taken["origin"] == JSON("As this demo proposes") && taken["take"] == JSON("Back to yours") && back["values"] == JSON("false true screen") && back["origin"] == JSON("Yours"),
               JSON::array({ taken, back }).stringify());
  room->checkNoPageErrors(report);
}

void SetupChecks::testSoundOfTheLastDemoStaysOff(Report& report) const {
  const auto room  = openedOn(LOUD, asking("", R"json({"hardwareSound":false})json"));
  const JSON shown = setupOf(*room);
  report.check("setup: a sound that the last demo had off stays off though the demo proposes it on, and a line says so",
               shown["values"] == JSON("false true screen") && shown["keptOff"] == JSON("Off, as in your last demo. This one proposes it on."), shown.stringify());
  room->checkNoPageErrors(report);
}

void SetupChecks::testBackReturnsToTheStartsAndLosesWhatWasTouched(Report& report) const {
  const auto room = preparedRoom(asking());
  room->page().click("#roomChoice .scratch button");
  room->page().waitForFunction(IS_OPEN, JSON(), FILL_MILLIS);
  const JSON first = setupOf(*room);
  room->page().click("#roomTitles");
  room->page().click("#setupBack");
  const bool chooses = room->page().waitedForFunction(IS_CHOOSING, JSON(), FILL_MILLIS);
  const JSON left    = room->page().evaluate("() => document.querySelectorAll('#roomScreens > :is(canvas, .altoTitle, .altoCard, .altoOff)').length");
  report.check("setup: Back returns to the starts, with no Alto left behind them and nothing kept", first["back"] == JSON("Back") && first["start"] == JSON("Start from scratch") && chooses && left == JSON(0) && keptOf(*room) == JSON(), JSON::array({ first, left }).stringify());
  room->page().click("#roomChoice .scratch button");
  room->page().waitForFunction(IS_OPEN, JSON(), FILL_MILLIS);
  const JSON again = setupOf(*room);
  room->page().click("#setupGo");
  const bool starts = room->page().waitedForFunction(IS_CLOSED, JSON(), FILL_MILLIS);
  report.check("setup: chosen again, the start has what it had, and starts", again["values"] == first["values"] && starts && room->screenBoxes().size() == 1, again.stringify());
  room->checkNoPageErrors(report);
}

void SetupChecks::testStartsHaveSetupOnlyWhereItIsSkipped(Report& report) const {
  const auto never = preparedRoom(asking());
  const JSON none  = never->page().evaluate(OWN_SETUP_BUTTON);
  const auto room  = preparedRoom(asking(YOURS));
  const JSON one   = room->page().evaluate(OWN_SETUP_BUTTON);
  report.check("setup: the starts have a Setup button only where you skip Setup", none == JSON(false) && one == JSON(true), JSON::array({ none, one }).stringify());
  room->page().click("#chooseSetup");
  const JSON shown = setupOf(*room);
  room->page().click("#roomTitles");
  room->page().click("#setupGo");
  const bool chooses = room->page().waitedForFunction(IS_CHOOSING, JSON(), FILL_MILLIS);
  report.check("setup: that button opens yours, with Done and no start, keeps what changes and returns to the starts",
               shown["go"] == JSON("Done") && shown["back"] == JSON("") && shown["start"] == JSON("") && shown["values"] == JSON("false true screen") && chooses && keptOf(*room)["setup"]["titleBars"] == JSON(false) && hasStartedNothing(*room), shown.stringify());
  room->checkNoPageErrors(report);
  never->checkNoPageErrors(report);
}

void SetupChecks::testChangesWhileRunningAreSeenAndKept(Report& report) const {
  const auto room = roomOf(TWO_ALTOS, asking(YOURS), Device::window(834, 1194));
  room->page().waitForFunction(IS_CLOSED, JSON(), FILL_MILLIS);
  const JSON before = room->screenBoxes();
  room->openSetup();
  const JSON shown = setupOf(*room);
  const JSON layout = room->page().evaluate(LAYOUT);
  room->page().click("#roomTitles");
  room->page().click("#roomSkipSetup");
  const JSON kept = keptOf(*room);
  room->closeSetup();
  const JSON panel = room->page().evaluate("() => document.getElementById('roomPanel').checkVisibility()");
  report.check("setup: while the room runs Setup has Done and no Back, and the room shrinks to stay in sight",
               shown["go"] == JSON("Done") && shown["back"] == JSON("") && layout["beside"] == JSON(true), JSON::array({ shown, layout, before }).stringify());
  report.check("setup: what changes while the room runs is kept at once, and Done returns to the panel", kept["setup"]["titleBars"] == JSON(false) && kept["skipsSetup"] == JSON(false) && panel == JSON(true), kept.stringify());
  room->checkNoPageErrors(report);
}

void SetupChecks::testSetupLeavesTheAltosInSight(Report& report) const {
  for (const Device& device : { Device::window(1440, 900), Device::window(834, 1194), Device::window(874, 402) }) {
    const auto room   = openedOn(PROPOSING, asking(YOURS), device);
    const JSON layout = room->page().evaluate(LAYOUT);
    room->saveThePage(_tests.build().output("setup-" + device.name() + ".png"));
    report.check("setup: on the " + device.name() + " Setup is beside the Altos, and START in sight", layout == JSON::object({ { "beside", true }, { "whole", false }, { "wide", true }, { "alone", true }, { "go", true } }), layout.stringify());
    room->checkNoPageErrors(report);
  }
}

void SetupChecks::testSetupCoversAnUprightPhoneToStart(Report& report) const {
  for (const Device& device : { Device::IPHONE_15_PORTRAIT, Device::window(500, 700) }) {
    const auto room   = openedOn(PROPOSING, asking(YOURS), device);
    const JSON layout = room->page().evaluate(LAYOUT);
    room->saveThePage(_tests.build().output("setup-" + device.name() + ".png"));
    report.check("setup: on the " + device.name() + " Setup covers the page to start, with START in sight", layout["whole"] == JSON(true) && layout["wide"] == JSON(true) && layout["go"] == JSON(true), layout.stringify());
    room->checkNoPageErrors(report);
  }
}

void SetupChecks::testSnapshotCarriesTheSetup(Report& report) const {
  const auto room = roomOf(TWO_ALTOS, asking(YOURS));
  room->page().waitForFunction(IS_CLOSED, JSON(), FILL_MILLIS);
  const JSON saved = room->page().evaluate(R"js(() => {
    let text = '';
    Module.snapshotToSave = (file, json) => {
      text = json;
      return { bytes: new Uint8Array(0) };
    };
    return snapshotToSave([], { description: '', author: '' }, true, true).then(() => JSON.parse(text));
  })js");
  report.check("setup: a snapshot carries the setup of whoever saves it", saved["setup"]["hardwareSound"] == JSON(false) && saved["setup"]["titleBars"] == JSON(true) && saved["name"] == JSON("Two"), saved.stringify());
  room->checkNoPageErrors(report);
}

void SetupChecks::testSnapshotShowsItsScreensBehindSetup(Report& report) const {
  const std::string file = "snapshots/time-server.snapshot";
  if (!_resources.bootXMSMALL() || !_resources.has("restricted/" + file)) {
    report.log("SKIP setup: a snapshot shows its screens behind Setup (no PROMs or " + file + " in " + _resources.folder() + "/restricted)");
    return;
  }
  const std::string drawn = R"js(() => Array.from(document.querySelectorAll('#roomScreens > canvas')).map(canvas => {
    const points = canvas.getContext('2d').getImageData(0, 0, canvas.width, canvas.height).data;
    return points.some((level, index) => index % 4 === 0 && level === 0) && points.some((level, index) => index % 4 === 0 && level === 255) && getComputedStyle(canvas).filter !== 'none';
  }))js";
  const Room        room(_tests, "?room=rooms/time-server.json", { { "**/app/snapshots.json", Route::fulfill(200, "application/json", "[\"" + file + "\"]") } }, asking());
  room.page().waitForFunction(IS_CHOOSING, JSON(), FILL_MILLIS);
  room.page().click("#roomChoice li:nth-child(2) button");
  room.page().waitForFunction(IS_OPEN, JSON(), FILL_MILLIS);
  const JSON shown   = setupOf(room);
  const JSON screens = room.page().evaluate(drawn);
  room.saveThePage(_tests.build().output("setup-snapshot.png"));
  report.check("setup: a snapshot shows its screens, dimmed, behind Setup, and nothing runs", screens == JSON::array({ true, true }) && !shown["start"].asString().empty() && hasStartedNothing(room), JSON::array({ screens, shown }).stringify());
  room.page().click("#setupGo");
  const bool runs = room.page().waitedForFunction("() => Module.roomCycles(0) > 0 && Module.roomCycles(1) > 0 && document.querySelector('#roomScreens > canvas').checkVisibility() && getComputedStyle(document.querySelector('#roomScreens > canvas')).filter === 'none'", JSON(), App::CYCLES_TIMEOUT_MILLIS);
  report.check("setup: START runs the snapshot, no longer dimmed", runs, App::withCycles(setupOf(room).stringify(), room.page()));
  room.checkNoPageErrors(report);
}

void SetupChecks::testPageOfOneDemoDoesNotAsk(Report& report) const {
  App::InitScripts ofOneDemo = asking();
  ofOneDemo.push_back({ "() => { new MutationObserver((changes, observer) => { if (document.documentElement) { document.documentElement.dataset.demo = 'rooms/two.json'; observer.disconnect(); } }).observe(document, { childList: true }); }", JSON() });
  const auto room   = roomOf(TWO_ALTOS, ofOneDemo);
  const bool starts = room->page().waitedForFunction(IS_CLOSED, JSON(), FILL_MILLIS);
  report.check("setup: the page of one demo starts it without asking", starts, setupOf(*room).stringify());
  room->checkNoPageErrors(report);
}
