#include "ComputerChecks.hpp"

#include "Route.hpp"
#include "TemporaryFolder.hpp"
#include "TestSite.hpp"


const std::vector<std::string> ComputerChecks::COMMAND_KEYS     = { "KeyC", "KeyO", "KeyP", "KeyY", "Space", "KeyN", "KeyE", "KeyW", "Period", "KeyT", "KeyX", "KeyT", "Space", "ArrowLeft", "Space", "KeyU", "KeyS", "KeyE", "KeyR", "Period", "KeyC", "KeyM", "Enter" };
const std::string              ComputerChecks::COMMAND_LINE     = "new.txt _ user.cm\r";
const std::string              ComputerChecks::URL_PARAMETERS   = "() => ({ parameters: Array.from(new URLSearchParams(location.search).entries()).sort().map(entry => entry.join('=')).join('&'), history: history.length })";
const std::string              ComputerChecks::DOWNLOAD_BUTTONS = R"js(() => ['altoDownload0', 'altoDownload1'].map(id => {
  const button = document.getElementById(id);
  return button === null ? null : { text: button.textContent, disabled: button.disabled };
}))js";
const std::string              ComputerChecks::RECORD_THE_BANNER_WHEN_A_SCREENSHOT_IS_TAKEN = R"js(([top, bottom]) => {
  const toBlob = HTMLCanvasElement.prototype.toBlob;
  HTMLCanvasElement.prototype.toBlob = function(...callbackAndType) {
    const data = this.getContext('2d').getImageData(0, top, this.width, bottom - top).data;
    let black = 0;
    for (let i = 0; i < data.length; i += 4) {
      black += data[i] === 0 ? 1 : 0;
    }
    window.interimBannerWhenScreenshotTaken = black;
    return toBlob.apply(this, callbackAndType);
  };
})js";
const std::string              ComputerChecks::PNG_SIGNATURE = std::string("\x89PNG\r\n\x1A\n", 8);
const std::string              ComputerChecks::BACKGROUND_PATH  = "restricted/backgrounds/parc.png";
const std::string              ComputerChecks::PAGE_IMAGE       = R"js(() => {
  const style  = getComputedStyle(document.getElementById('altoBackground'));
  const screen = document.getElementById('altoScreen').getBoundingClientRect();
  const credit = document.getElementById('altoBackgroundCredit');
  return {
    image: style.backgroundImage.replace(/^url\("(.*)"\)$/, '$1').replace(new URL('.', location.href).href, ''),
    size: style.backgroundSize,
    repeat: style.backgroundRepeat,
    credit: credit.checkVisibility() ? credit.textContent : null,
    behind: document.elementFromPoint(screen.left + 5, screen.top + 5).id === 'altoScreen'
  };
})js";
const std::string              ComputerChecks::PANEL_BORDERS    = "() => Array.from(new Set(Array.from(document.querySelectorAll('aside .panel, #altoActivity')).filter(panel => panel.checkVisibility()).map(panel => getComputedStyle(panel).borderWidth + ' ' + getComputedStyle(panel).borderColor)))";

ComputerChecks::ComputerChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void ComputerChecks::addTheRunsOpenedTo(CheckList& checks) const {
  checks.add([this](Report& report) { testAppSaysWhatIsWrongWithARunFromTheUsersComputer(report); });
  checks.add([this](Report& report) { testAppSaysWhatIsWrongWithTheHostAddressOfARun(report); });
  checks.add([this](Report& report) { testAppShowsTheBackgroundColorOfARun(report); });
  checks.add([this](Report& report) { testAppShowsTheBackgroundImageOfARun(report); });
  checks.add([this](Report& report) { testAppSetsThePanelsApartFromABackgroundImage(report); });
  checks.add([this](Report& report) { testAppRefusesARunOnTheUDPCable(report); });
  checks.add([this](Report& report) { testAppStartsTheAltoWithItsWholeRun(report); });
}

void ComputerChecks::addTheBootsTo(CheckList& checks) const {
  checks.add([this](Report& report) { testAppResetsTheAltoWhenADriveChanges(report); });
  checks.add([this](Report& report) { testAppBootsAPackFromTheUsersComputer(report); });
  checks.add([this](Report& report) { testAppDownloadsThePackOfADrive(report); });
  checks.add([this](Report& report) { testAppDownloadsAScreenshotNamedAfterTheRun(report); });
  checks.add([this](Report& report) { testAppOpensARunFromTheUsersComputer(report); });
}

App ComputerChecks::openAppWithTheBackgroundImage() const {
  const std::string splash = TestSite::readFile(_tests.build().app("splash.png"));
  return App(_tests, "", App::withoutPROMs({ { "**/" + BACKGROUND_PATH, Route::fulfill(200, "image/png", splash) } }));
}

Page::FileChooser ComputerChecks::openARunFromMyComputer(const App& app, const std::string& file) {
  app.page().evaluate("() => document.exitPointerLock()");
  return app.page().chooseFile("#altoOpenRun", file);
}

JSON ComputerChecks::pageColorAroundTheAltoOf(const App& app, const JSON& run) {
  const TemporaryFolder folder;
  const std::string     name = run["name"].asString();
  openARunFromMyComputer(app, folder.write(name + ".json", run.stringify()));
  app.page().waitedForFunction("name => document.getElementById('altoRunTitle').textContent === name", name, App::STATUS_TIMEOUT_MILLIS);
  return app.page().evaluate("() => getComputedStyle(document.documentElement).backgroundColor");
}

JSON ComputerChecks::pageImageAroundTheAltoOf(const App& app, const JSON& run) {
  pageColorAroundTheAltoOf(app, run);
  return app.page().evaluate(PAGE_IMAGE);
}

bool ComputerChecks::showsTheBackgroundImage(const JSON& shown, const std::string& size, const std::string& repeat) {
  return shown["image"] == JSON(BACKGROUND_PATH) && shown["size"] == JSON(size) && shown["repeat"] == JSON(repeat);
}

JSON ComputerChecks::runStarted(const App& app, const JSON& run) {
  const TemporaryFolder folder;
  const std::string     file = folder.write("started.json", run.stringify());
  app.page().evaluate("() => { window.startedRun = undefined; }");
  openARunFromMyComputer(app, file);
  app.page().waitedForFunction("() => window.startedRun !== undefined", JSON(), App::STATUS_TIMEOUT_MILLIS);
  return app.page().evaluate("() => window.startedRun === undefined ? null : window.startedRun");
}

Page::Download ComputerChecks::downloadedPack(const App& app, int unit) {
  app.page().evaluate("() => document.exitPointerLock()");
  return app.page().download("#altoDownload" + std::to_string(unit));
}

std::string ComputerChecks::pngSize(const std::string& bytes) {
  const auto bigEnd32 = [&bytes](size_t at) {
    unsigned long value = 0;
    for (size_t index = at; index < at + 4; index++) {
      value = value * 256 + static_cast<unsigned char>(bytes[index]);
    }
    return std::to_string(value);
  };
  return bytes.size() >= 24 && bytes.compare(0, 8, PNG_SIGNATURE) == 0 && bytes.compare(12, 4, "IHDR") == 0 ? bigEnd32(16) + "x" + bigEnd32(20) : "";
}

ComputerChecks::Screenshot ComputerChecks::downloadedScreenshot(const App& app) {
  app.page().evaluate("() => document.exitPointerLock()");
  app.page().waitedForFunction("() => !document.getElementById('altoScreenshot').disabled", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const Page::Download download = app.page().download("#altoScreenshot");
  return Screenshot{ download.name, pngSize(download.bytes), download.bytes };
}

std::string ComputerChecks::packText(const std::string& bytes) {
  std::string swapped(bytes.size(), '\0');
  for (size_t index = 0; index + 1 < bytes.size(); index += 2) {
    swapped[index]     = bytes[index + 1];
    swapped[index + 1] = bytes[index];
  }
  return swapped;
}

void ComputerChecks::testAppSaysWhatIsWrongWithARunFromTheUsersComputer(Report& report) const {
  const App app(_tests, "", App::withoutPROMs());
  app.statusOnceSettled();
  const TemporaryFolder   folder;
  const std::string       file    = folder.write("two-k.json", R"json({"name":"Two K","controlRAM":"2K","drive0":"contralto2/Disks/xmsmall.dsk","drive1":null})json");
  const Page::FileChooser chooser = openARunFromMyComputer(app, file);
  report.check("app: Open run… opens a file chooser for one .json", !chooser.multiple && chooser.accept == ".json", chooser.accept);
  app.waitForTheStatusIncluding("two-k.json");
  const std::string status = app.page().textContent("#altoStatus");
  report.check("app: says what is wrong with a run opened from the computer", status == "Not started: the run two-k.json says controlRAM \"2K\": it is \"1K\" or \"3K\"", JSON(status).stringify());
  app.checkNoPageErrors(report);
}

void ComputerChecks::testAppSaysWhatIsWrongWithTheHostAddressOfARun(Report& report) const {
  const App app(_tests, "", App::withoutPROMs());
  app.statusOnceSettled();
  const TemporaryFolder folder;
  openARunFromMyComputer(app, folder.write("broadcast.json", R"json({"name":"Broadcast","hostAddress":"0","drive0":null})json"));
  app.waitForTheStatusIncluding("broadcast.json");
  const std::string status = app.page().textContent("#altoStatus");
  report.check("app: refuses a hostAddress the Ethernet keeps for broadcast, as RunJSON does, saying it is an octal address from 1 to 375",
               status == "Not started: the run broadcast.json says hostAddress \"0\": it is the Alto's Ethernet host address in octal, \"1\" to \"375\"", JSON(status).stringify());
  app.checkNoPageErrors(report);
}

void ComputerChecks::testAppShowsTheBackgroundColorOfARun(Report& report) const {
  const App app(_tests, "", App::withoutPROMs());
  app.statusOnceSettled();
  const JSON green = pageColorAroundTheAltoOf(app, JSON::parse(R"json({"name":"green","backgroundColor":"#24483e","drive0":null})json"));
  report.check("app: shows the backgroundColor of a run around its Alto", green == JSON("rgb(36, 72, 62)"), green.stringify());
  const JSON plain = pageColorAroundTheAltoOf(app, JSON::parse(R"json({"name":"plain","drive0":null})json"));
  report.check("app: shows black around the Alto of a run with no backgroundColor, also after one that has it", plain == JSON("rgb(0, 0, 0)"), plain.stringify());
  app.checkNoPageErrors(report);
}

void ComputerChecks::testAppShowsTheBackgroundImageOfARun(Report& report) const {
  const App app = openAppWithTheBackgroundImage();
  app.statusOnceSettled();
  const JSON filled = pageImageAroundTheAltoOf(app, JSON::object({ { "name", "filled" }, { "backgroundImage", BACKGROUND_PATH }, { "backgroundCredit", "PARC, 2006 <b>" }, { "drive0", JSON() } }));
  report.check("app: fills the page behind the Alto of a run with its backgroundImage, and says its backgroundCredit",
               showsTheBackgroundImage(filled, "cover", "no-repeat") && filled["credit"] == JSON("PARC, 2006 <b>") && filled["behind"] == JSON(true), filled.stringify());
  const JSON fitted = pageImageAroundTheAltoOf(app, JSON::object({ { "name", "fitted" }, { "backgroundImage", BACKGROUND_PATH }, { "backgroundFit", "fit" }, { "drive0", JSON() } }));
  report.check("app: shows a backgroundImage whole when its backgroundFit is fit", showsTheBackgroundImage(fitted, "contain", "no-repeat"), fitted.stringify());
  const JSON tiled = pageImageAroundTheAltoOf(app, JSON::object({ { "name", "tiled" }, { "backgroundImage", BACKGROUND_PATH }, { "backgroundFit", "tile" }, { "drive0", JSON() } }));
  report.check("app: repeats a backgroundImage at its own size when its backgroundFit is tile", showsTheBackgroundImage(tiled, "auto", "repeat"), tiled.stringify());
  const JSON plain = pageImageAroundTheAltoOf(app, JSON::object({ { "name", "plain" }, { "drive0", JSON() } }));
  report.check("app: shows no image nor credit for a run with no backgroundImage, also after one that has it", plain["image"] == JSON("none") && plain["credit"].isNull(), plain.stringify());
  app.checkNoPageErrors(report);
}

void ComputerChecks::testAppSetsThePanelsApartFromABackgroundImage(Report& report) const {
  const App app = openAppWithTheBackgroundImage();
  app.statusOnceSettled();
  const JSON corners = app.page().evaluate(App::SCREEN_CORNERS);
  report.check("app: shows the screen of the Alto with square corners", corners.stringify() == R"json(["0px"])json", corners.stringify());
  pageColorAroundTheAltoOf(app, JSON::object({ { "name", "photo" }, { "backgroundImage", BACKGROUND_PATH }, { "drive0", JSON() } }));
  const JSON onImage = app.page().evaluate(PANEL_BORDERS);
  report.check("app: gives every panel a black border over a backgroundImage, as thick as the blue one of the screen in focus", onImage.stringify() == R"json(["2px rgb(0, 0, 0)"])json", onImage.stringify());
  pageColorAroundTheAltoOf(app, JSON::object({ { "name", "plain" }, { "drive0", JSON() } }));
  const JSON onPlain = app.page().evaluate(PANEL_BORDERS);
  report.check("app: gives every panel its thin border with no backgroundImage, also after a run that has it", onPlain.stringify() == R"json(["1px rgb(46, 51, 59)"])json", onPlain.stringify());
  app.checkNoPageErrors(report);
}

void ComputerChecks::testAppRefusesARunOnTheUDPCable(Report& report) const {
  const App app(_tests, "", App::withoutPROMs());
  app.statusOnceSettled();
  const TemporaryFolder folder;
  const std::string     cabled = folder.write("cabled.json", R"json({"name":"Cabled","ethernet":"udp","drive0":null})json");
  const std::string     tcp    = folder.write("tcp.json", R"json({"name":"TCP","ethernet":"tcp","drive0":null})json");
  openARunFromMyComputer(app, cabled);
  app.waitForTheStatusIncluding("cabled.json");
  const std::string cabledStatus = app.page().textContent("#altoStatus");
  openARunFromMyComputer(app, tcp);
  app.waitForTheStatusIncluding("tcp.json");
  const std::string tcpStatus = app.page().textContent("#altoStatus");
  report.check("app: refuses a run whose Alto is plugged into the UDP cable, saying a browser has no UDP",
               cabledStatus == "Not started: the run cabled.json says ethernet \"udp\": a browser has no UDP, so the web cannot plug its Alto into the UDP cable", JSON(cabledStatus).stringify());
  report.check("app: refuses an ethernet RunJSON refuses, with its words",
               tcpStatus == "Not started: the run tcp.json says ethernet \"tcp\": it is \"none\" or \"udp\"", JSON(tcpStatus).stringify());
  app.checkNoPageErrors(report);
}

void ComputerChecks::testAppStartsTheAltoWithItsWholeRun(Report& report) const {
  const auto servedAsAPROM = Route::fulfill(200, "application/octet-stream", std::string(256, '\0'));
  const App  app(_tests, "", { { "**/ROM/AltoII/*", servedAsAPROM }, { "**/ROM/ACSOURCE.OLD", servedAsAPROM } });
  app.statusOnceSettled();
  app.page().evaluate(R"js(() => {
  const startAlto = Module.startAlto;
  Module.startAlto = function(...started) {
    window.startedRun = started.slice(1);
    return startAlto(...started);
  };
})js");
  const JSON server  = JSON::parse(R"json({"name":"FTP server","controlRAM":"3K","hostAddress":"123","printer":"dover","drive0":null,"trident0":"blank T-80"})json");
  const JSON started = runStarted(app, server);
  report.check("app: starts the Alto with its whole run, the file and the text RunJSON reads, and no pack in its drives", started == JSON::array({ "started.json", server.stringify(), "", "" }), started.stringify());
  app.checkNoPageErrors(report);
}

void ComputerChecks::testAppResetsTheAltoWhenADriveChanges(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "choosing a pack in a drive resets the Alto with it")) {
    return;
  }
  const std::string games = _resources.file(Resources::GAMES);
  const App         app(_tests, App::XMSMALL_RUN, {}, App::recordingCompiledFunctions({ { App::RECORD_AUDIO_CONTEXTS, JSON() } }));
  app.page().waitedForFunction("cycles => Module.altoCycles() > cycles", JSON(App::RESET_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON        before    = app.page().evaluate("() => Module.altoCycles()");
  const std::string dp1Before = app.page().textContent("#dp1Place");
  app.chooseFromMyComputer(1, games);
  app.waitForTheStatusIncluding("Drive 1: games.dsk");
  const std::string status = app.page().textContent("#altoStatus");
  const JSON        after  = app.page().evaluate("() => Module.altoCycles()");
  JSON              cycled = JSON::object({ { "status", status } });
  cycled.set("before", before);
  cycled.set("after", after);
  report.check("app: choosing games.dsk from the computer in drive 1 resets the Alto with xmsmall.dsk in drive 0 and games.dsk in drive 1: it runs again from cycle 0",
               status == "Running. Drive 0: contralto2/Disks/xmsmall.dsk. Drive 1: games.dsk (from your computer). The URL cannot hold a pack from your computer." && before.asNumber() > App::RESET_CYCLE && after.asNumber() < before.asNumber(), cycled.stringify());
  app.chooseFromMyComputer(0, games);
  const bool executive = app.page().waitedForFunction("cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON reset     = app.page().evaluate("() => ({ status: document.getElementById('altoStatus').textContent, halt: window.interimHalt === undefined ? null : window.interimHalt })");
  report.check("app: choosing games.dsk in drive 0 too resets the Alto again and runs games.dsk past cycle " + std::to_string(App::EXECUTIVE_CYCLE) + " with no halt",
               executive && reset["status"] == JSON("Running. Drive 0: games.dsk (from your computer). Drive 1: games.dsk (from your computer). The URL cannot hold a pack from your computer.") && reset["halt"].isNull(), reset.stringify());
  app.saveTheScreen(_tests.build().output("games-screen.png"));
  const JSON running = app.page().evaluate("() => window.interimAudioContexts.filter(context => context.state !== 'closed').length");
  report.check("app: after two resets only one Alto runs: one AudioContext left open, the others closed", running == JSON(1), running.stringify());
  const JSON panel = app.page().evaluate("() => ({ state: document.getElementById('activityState').textContent, dp1: document.getElementById('dp1Place').textContent })");
  JSON       shown = JSON::object({ { "dp1Before", dp1Before } });
  shown.set("panel", panel);
  report.check("app: after the resets the activity panel shows the new Alto running, with a pack in DP1, which had none before", dp1Before == "no pack" && panel["state"] == JSON("Running") && panel["dp1"] != JSON("no pack"), shown.stringify());
  const App::Rows screen = { 0, 808 };
  const int       quiet  = app.blackPoints(screen);
  app.page().click("#altoScreen");
  app.typeShifted("Slash");
  app.page().waitForTimeout(App::ANSWER_MILLIS);
  const int answered = app.blackPoints(screen);
  report.check("app: after the resets the new Alto takes the keys: the Executive of games.dsk answers a ? typed on the canvas", answered != quiet, JSON::object({ { "quiet", quiet }, { "answered", answered } }).stringify());
  app.checkNoPageErrors(report);
}

void ComputerChecks::testAppBootsAPackFromTheUsersComputer(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "boots a pack from the user's computer")) {
    return;
  }
  const App app(_tests, "?run=runs/xmsmall.json");
  app.statusOnceSettled();
  const Page::FileChooser chooser = app.page().chooseFile("#altoChoose0", _resources.file(Resources::GAMES));
  report.check("app: From my computer… opens a file chooser for one .dsk", !chooser.multiple && chooser.accept == ".dsk", chooser.accept);
  app.waitForTheStatusIncluding("from your computer");
  const std::string status = app.page().textContent("#altoStatus");
  report.check("app: boots the pack chosen from the computer and says the URL cannot hold it", status == "Running. Drive 0: games.dsk (from your computer). Drive 1: none. The URL cannot hold a pack from your computer.", JSON(status).stringify());
  const JSON drives = app.page().evaluate(App::DRIVES);
  const JSON shown  = drives[0]["pack"];
  report.check("app: drive 0 shows the pack chosen from the computer", shown == JSON("games.dsk (from your computer)"), shown.stringify());
  const JSON url = app.page().evaluate(URL_PARAMETERS);
  report.check("app: the URL keeps its run", url["parameters"] == JSON("run=runs/xmsmall.json"), url.stringify());
  const bool executive = app.page().waitedForFunction("cycles => Module.altoCycles() > cycles || window.interimHalt !== undefined", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON halt      = app.halt();
  report.check("app: runs the pack from the computer past cycle " + std::to_string(App::EXECUTIVE_CYCLE) + " with no halt", executive && halt.isNull(), halt.isNull() ? "undefined" : halt.stringify());
  app.checkNoPageErrors(report);
}

void ComputerChecks::testAppDownloadsThePackOfADrive(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "downloads the pack of a drive, with what the Alto wrote into it")) {
    return;
  }
  const App app(_tests);
  app.statusOnceSettled();
  const JSON buttons  = app.page().evaluate(DOWNLOAD_BUTTONS);
  JSON       disabled = JSON::array({});
  for (const JSON& button : buttons.items()) {
    disabled.add(button.isNull() ? JSON() : button["disabled"]);
  }
  report.check("app: Download pack is enabled in drive 0, which holds xmsmall.dsk, and disabled in drive 1, which holds none", disabled.stringify() == "[false,true]", buttons.stringify());
  app.runsPastTheExecutive();
  app.page().click("#altoScreen");
  app.typeOnTheAlto(COMMAND_KEYS);
  app.page().waitForTimeout(App::ANSWER_MILLIS);
  const std::string    original = TestSite::readFile(_resources.file(Resources::XMSMALL));
  const Page::Download pack     = downloadedPack(app, 0);
  report.check("app: Download pack downloads the pack of drive 0 as xmsmall.dsk, the size of the pack", pack.name == "xmsmall.dsk" && pack.bytes.size() == original.size(), JSON::object({ { "name", pack.name }, { "size", pack.bytes.size() } }).stringify());
  const bool downloaded = packText(pack.bytes).find(COMMAND_LINE) != std::string::npos;
  const bool served     = packText(original).find(COMMAND_LINE) != std::string::npos;
  report.check("app: the downloaded pack holds what the Alto wrote into it: the command line the Executive wrote into Com.cm, which the served pack does not hold",
               downloaded && !served, JSON::object({ { "downloaded", downloaded }, { "served", served } }).stringify());
  app.chooseFromMyComputer(0, pack.file);
  app.waitForTheStatusIncluding("from your computer");
  const bool           rebooted = app.runsPastTheExecutive();
  const Page::Download again    = downloadedPack(app, 0);
  const bool           holds    = packText(again.bytes).find(COMMAND_LINE) != std::string::npos;
  report.check("app: the downloaded pack, chosen From my computer…, boots past cycle " + std::to_string(App::EXECUTIVE_CYCLE) + " with no halt and still holds the command line",
               rebooted && holds, JSON::object({ { "rebooted", rebooted }, { "holds", holds } }).stringify());
  app.checkNoPageErrors(report);
}

void ComputerChecks::testAppDownloadsAScreenshotNamedAfterTheRun(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "Screenshot downloads the Alto screen as a PNG named after the run")) {
    return;
  }
  {
    const App app(_tests, App::XMSMALL_RUN, {}, App::recordingCompiledFunctions({ { RECORD_THE_BANNER_WHEN_A_SCREENSHOT_IS_TAKEN, JSON::array({ App::BANNER.top, App::BANNER.bottom }) } }));
    app.runsPastTheExecutive();
    app.page().click("#altoScreen");
    const Screenshot shot   = downloadedScreenshot(app);
    const JSON       canvas = app.page().evaluate("() => window.interimBannerWhenScreenshotTaken");
    const int        png    = app.blackPointsOfThePNG(shot.bytes, App::BANNER);
    JSON             banner = JSON::object({ { "canvas", canvas } });
    banner.set("png", png);
    report.check("app: Screenshot, with the pointer freed from the canvas, downloads the Alto screen as a PNG of 606x808 named after the run file, xmsmall.png",
                 shot.name == "xmsmall.png" && shot.size == "606x808", JSON::object({ { "name", shot.name }, { "size", shot.size } }).stringify());
    report.check("app: the screenshot holds the screen: the black points of its banner rows are those of the canvas at the moment the PNG is taken from it", png > 0 && canvas == JSON(png), banner.stringify());
    openARunFromMyComputer(app, _tests.build().app("runs/games.json"));
    app.waitForTheStatusIncluding("a run from your computer");
    const Screenshot local = downloadedScreenshot(app);
    report.check("app: the screenshot of a run opened from the computer is named after its file, games.png", local.name == "games.png" && local.size == "606x808", JSON::object({ { "name", local.name }, { "size", local.size } }).stringify());
    app.checkNoPageErrors(report);
  }
  const App noRun(_tests, "");
  noRun.chooseFromMyComputer(0, _resources.file(Resources::XMSMALL));
  noRun.page().waitedForFunction("() => document.getElementById('altoStatus').textContent.startsWith('Running')", JSON(), App::STATUS_TIMEOUT_MILLIS);
  const Screenshot unnamed = downloadedScreenshot(noRun);
  report.check("app: the screenshot with no run is alto.png", unnamed.name == "alto.png" && unnamed.size == "606x808", JSON::object({ { "name", unnamed.name }, { "size", unnamed.size } }).stringify());
  noRun.checkNoPageErrors(report);
}

void ComputerChecks::testAppOpensARunFromTheUsersComputer(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "opens a run from the user's computer and boots it")) {
    return;
  }
  const App app(_tests);
  app.page().waitedForFunction("cycles => Module.altoCycles() > cycles", JSON(App::RESET_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON before = app.page().evaluate("() => Module.altoCycles()");
  openARunFromMyComputer(app, _tests.build().app("runs/games.json"));
  app.waitForTheStatusIncluding("a run from your computer");
  const JSON opened = app.page().evaluate("() => ({ status: document.getElementById('altoStatus').textContent, run: document.getElementById('altoRun').textContent, cycles: Module.altoCycles() })");
  JSON       shown  = JSON::object({ { "before", before } });
  shown.set("opened", opened);
  report.check("app: Open run… boots the run chosen on the computer, its packs from the server, and says the URL cannot hold it",
               opened["status"] == JSON("Running. Drive 0: contralto2/Disks/games.dsk. Drive 1: none. The URL cannot hold a run from your computer.") && opened["run"] == JSON("Games (games), Alto II XM, 1K control RAM") && opened["cycles"].asNumber() < before.asNumber(), shown.stringify());
  const JSON url = app.page().evaluate(URL_PARAMETERS);
  report.check("app: the URL keeps the run it had", url["parameters"] == JSON("run=runs/xmsmall.json"), url.stringify());
  const bool executive = app.runsPastTheExecutive();
  report.check("app: runs the run opened from the computer past cycle " + std::to_string(App::EXECUTIVE_CYCLE) + " with no halt", executive, executive ? "true" : "false");
  app.checkNoPageErrors(report);
}
