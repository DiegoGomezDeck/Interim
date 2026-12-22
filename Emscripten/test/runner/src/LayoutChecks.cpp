#include "LayoutChecks.hpp"

#include "Route.hpp"


const Device      LayoutChecks::SHORT_WINDOW    = Device::window(734, 343);
const std::string LayoutChecks::HELPED_RUN_NAME = "Executive and Smalltalk-76, resume xmsmall.boot (xmsmall)";
const std::string LayoutChecks::CONTROL_PLACES  = R"(() => {
  const box     = element => element.getBoundingClientRect();
  const header  = document.querySelector('header');
  const inside  = (container, ids) => ids.every(id => container !== null && container.contains(document.getElementById(id)));
  const drives  = [0, 1].map(unit => {
    const group = document.getElementById('altoPack' + unit).closest('.drive');
    return group !== null && group.querySelector('.label').textContent === 'Drive ' + unit && inside(group, ['altoChoose' + unit, 'altoDownload' + unit]);
  });
  const screen  = box(document.getElementById('altoScreen'));
  const panel   = document.querySelector('aside');
  return {
    header:        inside(header, ['altoRuns', 'altoRun', 'altoOpenRun', 'altoScreenshot']),
    drives,
    drivesInPanel: inside(panel, ['altoPack0', 'altoPack1', 'altoStatus', 'altoMouseHelp']),
    panelBeside:   panel !== null && box(panel).left >= screen.right && box(panel).top < screen.bottom,
    screenBelow:   header !== null && screen.top >= box(header).bottom,
    overflows:     document.documentElement.scrollWidth > window.innerWidth
  };
})";
const std::string LayoutChecks::SCREEN_FIT = R"((window) => {
  const screen   = document.getElementById('altoScreen');
  const box      = screen.getBoundingClientRect();
  const masthead = document.querySelector('.masthead').getBoundingClientRect();
  return {
    backing:       screen.width + 'x' + screen.height,
    shown:         Math.round(box.width) + 'x' + Math.round(box.height),
    ratioKept:     Math.abs(box.width * 808 - box.height * 606) <= 808,
    atMostFull:    box.width <= 606 && box.height <= 808,
    fitsTheWidth:  box.left >= 0 && box.right <= window.width,
    fitsTheHeight: box.height <= window.height - masthead.height,
    activity:      Math.round(document.getElementById('altoActivity').getBoundingClientRect().width),
    pageWidth:     document.documentElement.scrollWidth,
    overflows:     document.documentElement.scrollWidth > window.width
  };
})";
const std::string LayoutChecks::MASTHEAD_LINE = R"(() => {
  const shown    = element => element.getClientRects().length > 0;
  const masthead = document.querySelector('.masthead');
  const boxes    = Array.from(masthead.children).filter(shown).map(child => child.getBoundingClientRect());
  const run      = getComputedStyle(document.getElementById('altoRun'));
  return {
    oneLine:   boxes.every(box => box.top < boxes[0].bottom && box.bottom > boxes[0].top),
    fits:      masthead.scrollWidth <= masthead.clientWidth,
    ellipsis:  run.textOverflow === 'ellipsis' && run.whiteSpace === 'nowrap' && run.overflow === 'hidden',
    shownName: document.getElementById('altoRun').innerText
  };
})";
const std::string LayoutChecks::HELP_SHOWN = R"(() => {
  const shown   = element => element !== null && element.checkVisibility();
  const summary = document.querySelector('#altoRunInfo summary');
  return { help: shown(document.getElementById('altoHelp')), summary: shown(summary) ? summary.textContent : null, summaryHeight: shown(summary) ? Math.round(summary.getBoundingClientRect().height) : 0 };
})";
const std::string LayoutChecks::TOUCH_CONTROLS = R"((tapTargetPixels) => {
  const shown    = element => element.getClientRects().length > 0;
  const controls = Array.from(document.querySelectorAll('button, .button, select, summary')).filter(shown);
  return {
    small:      controls.filter(control => control.getBoundingClientRect().height < tapTargetPixels).map(control => (control.id || control.textContent.trim()) + ' ' + Math.round(control.getBoundingClientRect().height)),
    fontPixels: Array.from(document.querySelectorAll('select, input:not([hidden])')).filter(shown).map(field => parseFloat(getComputedStyle(field).fontSize)),
    textSizeAdjust: getComputedStyle(document.documentElement).webkitTextSizeAdjust
  };
})";
const std::string LayoutChecks::DRIVES = R"(() => [0, 1].map(unit => {
  const pack   = document.getElementById('altoPack' + unit);
  const choose = document.getElementById('altoChoose' + unit);
  const drive  = pack === null ? null : pack.closest('.drive');
  return { label: drive === null ? null : drive.querySelector('.label').textContent, pack: pack === null ? null : pack.textContent, choose: choose === null ? null : choose.textContent };
}))";
const std::string LayoutChecks::DRIVES_DISABLED              = "() => ['altoChoose0', 'altoChoose1', 'altoOpenRun'].map(id => document.getElementById(id) === null ? null : document.getElementById(id).disabled)";
const std::string LayoutChecks::RECORD_POINTER_LOCK_REQUESTS = R"(() => {
  window.interimPointerLockRequests = [];
  HTMLCanvasElement.prototype.requestPointerLock = function() {
    window.interimPointerLockRequests.push(this.id);
  };
})";

LayoutChecks::LayoutChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void LayoutChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testAppShowsThePackOfEachDrive(report); });
  checks.add([this](Report& report) { testAppGroupsItsControls(report); });
  checks.add([this](Report& report) { testAppFitsTheScreenInAPhoneWindow(report); });
  checks.add([this](Report& report) { testAppShowsTheScreenAtItsFullSizeOnTheDesktop(report); });
  checks.add([this](Report& report) { testAppKeepsTheMastheadInViewWhenTheAltoTakesTheKeyboard(report); });
  checks.add([this](Report& report) { testAppShowsAOneLineMastheadOnAPhone(report); });
  checks.add([this](Report& report) { testAppShowsTheWholeRunNameOnTheDesktop(report); });
  checks.add([this](Report& report) { testAppFoldsTheHelpOfTheRunOnAPhone(report); });
  checks.add([this](Report& report) { testAppShowsTheHelpOfTheRunUnfoldedOnTheDesktop(report); });
  checks.add([this](Report& report) { testEveryPageGivesAPhoneTouchSizedControls(report); });
  checks.add([this](Report& report) { testAppAlwaysShowsTheMouseHelp(report); });
  checks.add([this](Report& report) { testAppDisablesTheDrivesUntilTheRuntimeIsReady(report); });
  checks.add([this](Report& report) { testAppLocksThePointerOnTheCanvas(report); });
  checks.add([this](Report& report) { testAppShowsAnIdleActivityPanel(report); });
  checks.add([this](Report& report) { testAppCannotDownloadAPackWithNoAltoRunning(report); });
  checks.add([this](Report& report) { testAppCannotTakeAScreenshotWithNoAltoRunning(report); });
}

App::Routes LayoutChecks::withoutPROMs(const App::Routes& routes) {
  App::Routes without = { { "**/ROM/AltoII/*", Route::notFound() } };
  without.insert(without.end(), routes.begin(), routes.end());
  return without;
}

JSON LayoutChecks::helpedRun() {
  return JSON::parse(R"json({"name":"Executive and Smalltalk-76, resume xmsmall.boot (xmsmall)","description":"Alto OS Executive with Smalltalk-76","help":"Type `resume xmsmall.boot` to start Smalltalk-76.","drive0":null,"commands":[{"label":"Set the date","text":"12/18 1200"},{"label":"Load the microcode","text":"@a"}]})json");
}

App LayoutChecks::openAppOn(const Device& device, const std::string& query, const App::Routes& routes) const {
  return App(_tests, query, routes, {}, device);
}

App LayoutChecks::openHelpedRunOn(const Device& device) const {
  return openAppOn(device, "?run=runs/helped.json", withoutPROMs({ { "**/runs/helped.json", App::servedRun(helpedRun()) } }));
}

bool LayoutChecks::fitsThePhone(const JSON& fit) {
  return fit["backing"] == JSON("606x808") && fit["ratioKept"].asBoolean() && fit["atMostFull"].asBoolean() && fit["fitsTheWidth"].asBoolean() && fit["fitsTheHeight"].asBoolean() && !fit["overflows"].asBoolean();
}

bool LayoutChecks::touchFriendly(const JSON& controls) {
  bool unzoomed = true;
  for (const JSON& pixels : controls["fontPixels"].items()) {
    unzoomed = unzoomed && pixels.asNumber() >= UNZOOMED_FONT_PIXELS;
  }
  return controls["small"].items().empty() && unzoomed && controls["textSizeAdjust"] == JSON("100%");
}

void LayoutChecks::testAppShowsThePackOfEachDrive(Report& report) const {
  const JSON twoDrives = JSON::object({ { "name", "Two drives" }, { "drive0", "contralto2/Disks/xmsmall.dsk" }, { "drive1", "contralto2/Disks/games.dsk" } });
  const App  app(_tests, "?run=runs/two-drives.json", withoutPROMs({ { "**/runs/two-drives.json", App::servedRun(twoDrives) } }));
  app.statusOnceSettled();
  const std::string run = app.page().textContent("#altoRun");
  report.check("app: a run with no system is the Alto II XM, and with no controlRAM has the Alto II's standard 1K control RAM", run == "Two drives, Alto II XM, 1K control RAM", JSON(run).stringify());
  const JSON shown = app.page().evaluate(DRIVES);
  report.check("app: shows each drive, Drive 0 and Drive 1, with the pack its run names and a From my computer… button",
               shown.stringify() == R"([{"label":"Drive 0","pack":"contralto2/Disks/xmsmall.dsk","choose":"From my computer…"},{"label":"Drive 1","pack":"contralto2/Disks/games.dsk","choose":"From my computer…"}])", shown.stringify());
  const JSON pickers = app.page().evaluate("() => ['altoPROMs', 'altoDisk', 'altoStart', 'altoDrive0', 'altoDrive1'].filter(id => document.getElementById(id) !== null).concat(Array.from(document.querySelectorAll('select:not(#altoCommand)')).map(select => select.id))");
  report.check("app: has no PROM file picker, no disk file picker, no Start button and no dropdown of server packs: the URL names what the Alto runs and it starts by itself", pickers.items().empty(), pickers.stringify());
  app.checkNoPageErrors(report);
}

void LayoutChecks::testAppGroupsItsControls(Report& report) const {
  const App  app = openAppOn(Device::window(1400, 1000), App::XMSMALL_RUN, withoutPROMs());
  app.statusOnceSettled();
  const JSON places = app.page().evaluate(CONTROL_PLACES);
  report.check("app: a header holds Runs…, the run and its control RAM, Open run… and Screenshot; a panel beside the screen holds each drive, its pack, From my computer… and Download pack grouped under Drive 0 and Drive 1, the status and the mouse help; the screen sits under the header, with no sideways scrolling",
               places.stringify() == R"({"header":true,"drives":[true,true],"drivesInPanel":true,"panelBeside":true,"screenBelow":true,"overflows":false})", places.stringify());
  app.checkNoPageErrors(report);
}

void LayoutChecks::testAppFitsTheScreenInAPhoneWindow(Report& report) const {
  for (const Device& phone : Device::PHONES) {
    const App app = openAppOn(phone, App::XMSMALL_RUN, withoutPROMs());
    app.statusOnceSettled();
    const JSON fit = app.page().evaluate(SCREEN_FIT, phone.viewport());
    report.check("app: on an " + phone.name() + " window the Alto screen shrinks to fit the width and, below the masthead, the height of the window, in the 606:808 of the Alto, its canvas still 606x808, with no sideways scrolling",
                 fitsThePhone(fit), fit.stringify());
    app.checkNoPageErrors(report);
  }
}

void LayoutChecks::testAppShowsTheScreenAtItsFullSizeOnTheDesktop(Report& report) const {
  const App app = openAppOn(Device::DESKTOP_WINDOW, App::XMSMALL_RUN, withoutPROMs());
  app.statusOnceSettled();
  const JSON fit = app.page().evaluate(SCREEN_FIT, Device::DESKTOP_WINDOW.viewport());
  report.check("app: on a 1440x900 desktop window the Alto screen and the hardware activity panel keep their full 606 px width, the screen 606x808",
               fit["backing"] == JSON("606x808") && fit["shown"] == JSON("606x808") && fit["activity"] == JSON(606) && !fit["overflows"].asBoolean(), fit.stringify());
  app.checkNoPageErrors(report);
}

void LayoutChecks::testAppKeepsTheMastheadInViewWhenTheAltoTakesTheKeyboard(Report& report) const {
  if (!_resources.bootXMSMALL()) {
    report.log("SKIP app: keeps the masthead in view when the Alto takes the keyboard (no PROMs or xmsmall.dsk in " + _resources.folder() + "/restricted/contralto2)");
    return;
  }
  const JSON        run     = JSON::parse(R"({"name":"Test run","controlRAM":"1K","drive0":null,"drive1":null,"commands":[{"label":"List the files","text":"?"}]})");
  const App         app     = openAppOn(SHORT_WINDOW, "?run=runs/listing.json", { { "**/runs/listing.json", App::servedRun(run) } });
  const std::string status  = app.statusOnceSettled();
  const JSON        started = app.scrolledAndFocused();
  JSON              got     = JSON::object({ { "status", status } });
  got.set("started", started);
  report.check("app: on a 734x343 window the Alto takes the keyboard when it starts without scrolling the page, so the masthead stays in view",
               status.rfind("Running.", 0) == 0 && started.stringify() == R"({"scrollY":0,"focused":"altoScreen"})", got.stringify());
  app.page().evaluate("() => document.getElementById('altoTypeCommand').scrollIntoView({ block: 'end' })");
  const JSON before = app.scrolledAndFocused();
  app.page().click("#altoTypeCommand");
  const JSON typed = app.scrolledAndFocused();
  JSON       moved = JSON::object({ { "before", before } });
  moved.set("typed", typed);
  report.check("app: on a 734x343 window the button Type gives the Alto the keyboard without scrolling the page",
               before["scrollY"].asNumber() > 0 && typed["scrollY"] == before["scrollY"] && typed["focused"] == JSON("altoScreen"), moved.stringify());
  app.checkNoPageErrors(report);
}

void LayoutChecks::testAppShowsAOneLineMastheadOnAPhone(Report& report) const {
  for (const Device& phone : Device::PHONES) {
    const App app = openHelpedRunOn(phone);
    app.statusOnceSettled();
    const JSON line = app.page().evaluate(MASTHEAD_LINE);
    report.check("app: on an " + phone.name() + " window the masthead is one line that fits the page, the run shown by its name alone, cut with an ellipsis when too long",
                 line["oneLine"].asBoolean() && line["fits"].asBoolean() && line["ellipsis"].asBoolean() && line["shownName"] == JSON(HELPED_RUN_NAME), line.stringify());
    app.checkNoPageErrors(report);
  }
}

void LayoutChecks::testAppShowsTheWholeRunNameOnTheDesktop(Report& report) const {
  const App app = openHelpedRunOn(Device::DESKTOP_WINDOW);
  app.statusOnceSettled();
  const JSON line = app.page().evaluate(MASTHEAD_LINE);
  report.check("app: on a 1440x900 desktop window the masthead is one line showing the name of the run, its Alto and its control RAM",
               line["oneLine"].asBoolean() && line["shownName"] == JSON(HELPED_RUN_NAME + ", Alto II XM, 1K control RAM"), line.stringify());
  app.checkNoPageErrors(report);
}

void LayoutChecks::testAppFoldsTheHelpOfTheRunOnAPhone(Report& report) const {
  for (const Device& phone : Device::PHONES) {
    const App app = openHelpedRunOn(phone);
    app.statusOnceSettled();
    const JSON folded = app.page().evaluate(HELP_SHOWN);
    if (!folded["summary"].isNull()) {
      app.page().click("#altoRunInfo summary");
    }
    const JSON opened = folded["summary"].isNull() ? folded : app.page().evaluate(HELP_SHOWN);
    JSON       got    = JSON::object({ { "folded", folded } });
    got.set("opened", opened);
    report.check("app: on an " + phone.name() + " window the help of the run is folded behind a Help disclosure, a tap target of at least " + std::to_string(Device::TAP_TARGET_PIXELS) + " px, that unfolds it",
                 !folded["help"].asBoolean() && folded["summary"] == JSON("Help") && folded["summaryHeight"].asNumber() >= Device::TAP_TARGET_PIXELS && opened["help"].asBoolean(), got.stringify());
    app.checkNoPageErrors(report);
  }
}

void LayoutChecks::testAppShowsTheHelpOfTheRunUnfoldedOnTheDesktop(Report& report) const {
  const App app = openHelpedRunOn(Device::DESKTOP_WINDOW);
  app.statusOnceSettled();
  const JSON shown = app.page().evaluate(HELP_SHOWN);
  report.check("app: on a 1440x900 desktop window the help of the run shows beside its description, with no disclosure to unfold",
               shown["help"].asBoolean() && shown["summary"].isNull(), shown.stringify());
  app.checkNoPageErrors(report);
}

void LayoutChecks::testEveryPageGivesAPhoneTouchSizedControls(Report& report) const {
  for (const Device& phone : Device::PHONES) {
    const App app = openHelpedRunOn(phone);
    app.statusOnceSettled();
    const JSON run = app.page().evaluate(TOUCH_CONTROLS, Device::TAP_TARGET_PIXELS);
    report.check("app: on an " + phone.name() + " window every button, link button, disclosure and dropdown of alto.html is at least " + std::to_string(Device::TAP_TARGET_PIXELS) + " px tall, its dropdown text " + std::to_string(UNZOOMED_FONT_PIXELS) + " px so iOS does not zoom in, and the page asks for no text size adjustment",
                 touchFriendly(run) && run["fontPixels"].items().size() == 1, run.stringify());
    app.page().goTo("/app/");
    app.page().waitedForFunction("() => document.querySelectorAll('#runs > li').length > 0", JSON(), App::STATUS_TIMEOUT_MILLIS);
    const JSON launcher = app.page().evaluate(TOUCH_CONTROLS, Device::TAP_TARGET_PIXELS);
    report.check("app: on an " + phone.name() + " window every button and link button of the launcher is at least " + std::to_string(Device::TAP_TARGET_PIXELS) + " px tall, and the page asks for no text size adjustment",
                 touchFriendly(launcher), launcher.stringify());
    app.checkNoPageErrors(report);
  }
}

void LayoutChecks::testAppAlwaysShowsTheMouseHelp(Report& report) const {
  const std::string mouseHelpLines = R"(["Click the screen to capture the mouse; Esc releases it.","Left button: RED","Middle button or Option+click (Alt+click): YELLOW","Right button or two-finger click: BLUE"])";
  JSON              shown          = JSON::array({});
  bool              always         = true;
  for (const std::string& query : { std::string(), std::string("?run=runs/plain.json"), App::XMSMALL_RUN }) {
    const App app(_tests, query, withoutPROMs({ { "**/runs/plain.json", App::servedRun(JSON::object({ { "name", "Plain" }, { "drive0", JSON() } })) } }));
    app.statusOnceSettled();
    const JSON lines = app.shownMouseHelp();
    always = always && lines.stringify() == mouseHelpLines;
    shown.add(lines);
    app.checkNoPageErrors(report);
  }
  report.check("app: always shows a mouse help, with no run, with a run with no help and with a run with help: click the screen to capture the mouse, Esc releases it, left RED, middle or Option+click (Alt+click) YELLOW, right or two-finger click BLUE",
               always, shown.stringify());
}

void LayoutChecks::testAppDisablesTheDrivesUntilTheRuntimeIsReady(Report& report) const {
  const auto page = _tests.newPage(Device::window(1280, 720), "none");
  page->route("**/InterimAppEmscripten.js", Route::held());
  page->route("**/ROM/AltoII/*", Route::notFound());
  page->goTo(App::APP_PAGE);
  page->waitForFunction("() => document.getElementById('altoChoose1') !== null");
  const JSON before = page->evaluate(DRIVES_DISABLED);
  page->site().release();
  page->waitForFunction("() => window.interimReady === true");
  const JSON after = page->evaluate(DRIVES_DISABLED);
  JSON       got   = JSON::object({ { "before", before } });
  got.set("after", after);
  report.check("app: the drives cannot be changed nor a run opened until the runtime is ready, then they can", before.stringify() == "[true,true,true]" && after.stringify() == "[false,false,false]", got.stringify());
  report.check("app: no page errors", page->errors().empty(), BrowserTests::json(page->errors()));
}

void LayoutChecks::testAppLocksThePointerOnTheCanvas(Report& report) const {
  const App app(_tests, App::XMSMALL_RUN, {}, App::recordingCompiledFunctions({ { RECORD_POINTER_LOCK_REQUESTS, JSON() } }));
  app.page().click("#altoScreen");
  const JSON requests = app.page().evaluate("() => window.interimPointerLockRequests");
  report.check("app: a click on the canvas locks the pointer to it, so the Alto cursor reaches every edge", requests.stringify() == "[\"altoScreen\"]", requests.stringify());
  app.checkNoPageErrors(report);
}

void LayoutChecks::testAppShowsAnIdleActivityPanel(Report& report) const {
  const App  app(_tests, App::XMSMALL_RUN, withoutPROMs());
  const JSON panel = app.page().evaluate(R"(() => {
  const element = document.getElementById('altoActivity');
  return element === null ? null : { note: element.textContent.includes('emulator aid'), state: document.getElementById('activityState').textContent };
})");
  report.check("app: shows a hardware activity panel idle while no Alto runs, as when the PROMs cannot be fetched, marked as an emulator aid that a real Alto does not have", !panel.isNull() && panel["note"].asBoolean() && panel["state"] == JSON("Idle"), panel.stringify());
  app.checkNoPageErrors(report);
}

void LayoutChecks::testAppCannotDownloadAPackWithNoAltoRunning(Report& report) const {
  const App app(_tests, App::XMSMALL_RUN, withoutPROMs());
  app.statusOnceSettled();
  const JSON buttons = app.page().evaluate(R"(() => ['altoDownload0', 'altoDownload1'].map(id => {
  const button = document.getElementById(id);
  return button === null ? null : { text: button.textContent, disabled: button.disabled };
}))");
  report.check("app: each drive has a Download pack button, disabled while no Alto runs", buttons.stringify() == R"([{"text":"Download pack","disabled":true},{"text":"Download pack","disabled":true}])", buttons.stringify());
  app.checkNoPageErrors(report);
}

void LayoutChecks::testAppCannotTakeAScreenshotWithNoAltoRunning(Report& report) const {
  const App app(_tests, App::XMSMALL_RUN, withoutPROMs());
  app.statusOnceSettled();
  const JSON button = app.page().evaluate("() => { const screenshot = document.getElementById('altoScreenshot'); return screenshot === null ? null : { text: screenshot.textContent, disabled: screenshot.disabled }; }");
  report.check("app: has a Screenshot button, disabled while no Alto runs", button.stringify() == R"({"text":"Screenshot","disabled":true})", button.stringify());
  app.checkNoPageErrors(report);
}
