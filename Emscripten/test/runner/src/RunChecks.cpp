#include "RunChecks.hpp"

#include "Route.hpp"

#include <algorithm>


const std::string RunChecks::LONG_COMMANDS_KEPT_INSIDE = R"js(() => {
  const within = container => Array.from(container.querySelectorAll('code')).filter(code => code.checkVisibility()).every(code => code.getBoundingClientRect().right <= container.getBoundingClientRect().right);
  return {
    codes:     document.querySelectorAll('#roomGuide code').length,
    panel:     within(document.getElementById('roomPanel')),
    card:      within(document.getElementById('altoCard0')),
    overflows: document.documentElement.scrollWidth > window.innerWidth
  };
})js";
const std::string RunChecks::RECORD_THE_BANNER_WHEN_A_SCREENSHOT_IS_TAKEN = R"js(([top, bottom]) => {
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

RunChecks::RunChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void RunChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testAppFetchesNothingForAWrongRun(report); });
  checks.add([this](Report& report) { testAppBootsTheRunOfTheURL(report); });
  checks.add([this](Report& report) { testAppWrapsTheLongCommandsOfARun(report); });
  checks.add([this](Report& report) { testAppBootsARunWithAPackInDrive1(report); });
  checks.add([this](Report& report) { testAppSaysItCannotFetchThePack(report); });
  checks.add([this](Report& report) { testAppConnectsATridentBoardForARunWithTridentDrives(report); });
  checks.add([this](Report& report) { testAppSaysItCannotFetchATridentPack(report); });
  checks.add([this](Report& report) { testAppAnswersTheKeysAfterAPackIsChosenInDrive1(report); });
  checks.add([this](Report& report) { testAppTakesAScreenshotOfWhatItsScreenShows(report); });
}

JSON RunChecks::runWith(const JSON& drive0, const JSON& drive1) {
  JSON run = JSON::object({ { "name", "Test run" }, { "controlRAM", "1K" } });
  run.set("drive0", drive0);
  run.set("drive1", drive1);
  return run;
}

JSON RunChecks::tridentRun() {
  return JSON::parse(R"json({"name":"Trident run","controlRAM":"1K","drive0":"contralto2/Disks/xmsmall.dsk","drive1":null,"trident0":"blank T-80","trident1":"disks/trident/test.dsk80","trident2":null})json");
}

JSON RunChecks::longCommandsRun() {
  std::string longName;
  for (int repeat = 0; repeat < 16; repeat++) {
    longName += "Smalltalk76";
  }
  const JSON commands = JSON::array({
    JSON::object({ { "label", "Outline text selections" }, { "text", "ParagraphEditor understands: 'complementfrom: a to: b [super complementfrom: a to: b. super complementfrom: (a origin+2 rect: a corner+2) to: (b origin+2 rect: b corner+2)]'" } }),
    JSON::object({ { "label", "Copy a file of a long name" }, { "text", "Copy " + longName + ".st _ old.st" } })
  });
  std::string help;
  for (const JSON& command : commands.items()) {
    help += (help.empty() ? "" : " ") + std::string("Type `") + command["text"].asString() + "`.";
  }
  JSON run = JSON::object({ { "name", "Long commands" }, { "drive0", JSON() }, { "help", help } });
  run.set("commands", commands);
  return run;
}

void RunChecks::testAppFetchesNothingForAWrongRun(Report& report) const {
  const App         app(_tests, "?room=runs/two-k.json", { { "**/runs/two-k.json", App::servedRun(JSON::parse(R"json({"name":"Two K","controlRAM":"2K","drive0":"contralto2/Disks/xmsmall.dsk"})json")) } });
  const std::string status  = app.statusOnceSettled();
  const auto        fetched = app.requestsWhere([](const std::string& request) { return request.find("/ROM/") != std::string::npos || App::endsWith(request, ".dsk"); });
  JSON              got     = JSON::object({ { "status", status } });
  got.set("fetched", JSON::parse(BrowserTests::json(fetched)));
  report.check("app: says what is wrong with a run, and fetches no PROM nor pack", status == "Not started: the run runs/two-k.json says controlRAM \"2K\": it is \"1K\" or \"3K\"" && fetched.empty(), got.stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppBootsTheRunOfTheURL(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "boots the run of the URL")) {
    return;
  }
  const App         app(_tests, "?room=runs/games.json");
  const std::string status  = app.statusOnceSettled();
  const auto        fetched = app.requestsWhere([](const std::string& request) { return App::endsWith(request, ".dsk") || App::endsWith(request, ".json"); });
  const std::string run     = app.run();
  JSON              got     = JSON::object({ { "status", status } });
  got.set("fetched", JSON::parse(BrowserTests::json(fetched)));
  report.check("app: ?room=runs/games.json fetches the run, then games.dsk from restricted/, the path of its drive0, and runs it", status == "Running." && BrowserTests::json(fetched) == R"(["/app/runs/games.json","/app/restricted/contralto2/Disks/games.dsk"])", got.stringify());
  report.check("app: shows the name of the run, its Alto and its control RAM", run == "Games (games), Alto II XM, 1K control RAM", JSON(run).stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppWrapsTheLongCommandsOfARun(Report& report) const {
  const JSON                run    = longCommandsRun();
  const std::vector<Device> drawn  = { Device("desktop", 1440, 900, 1, false), Device("iPhone 15 portrait", 393, 659, 3, true) };
  for (const Device& device : drawn) {
    const App app(_tests, "?room=runs/long.json", App::withoutPROMs({ { "**/runs/long.json", App::servedRun(run) } }), {}, device);
    app.statusOnceSettled();
    app.openTheCard();
    if (device.name() != "desktop") {
      app.page().click("#roomPanelToggle");
    }
    const JSON kept = app.page().evaluate(LONG_COMMANDS_KEPT_INSIDE);
    report.check("app: on the " + device.name() + " window the commands too long for a line wrap inside the help, with no sideways scrolling",
                 kept["codes"].asNumber() >= 3 && kept["panel"].asBoolean() && kept["card"].asBoolean() && !kept["overflows"].asBoolean(), kept.stringify());
    app.checkNoPageErrors(report);
  }
}

void RunChecks::testAppBootsARunWithAPackInDrive1(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "puts the pack of the run's drive1 in drive 1")) {
    return;
  }
  const App         app(_tests, "?room=runs/two-drives.json", { { "**/runs/two-drives.json", App::servedRun(runWith("contralto2/Disks/xmsmall.dsk", "contralto2/Disks/games.dsk")) } });
  const std::string status = app.statusOnceSettled();
  auto              packs  = app.requestsWhere([](const std::string& request) { return App::endsWith(request, ".dsk"); });
  std::sort(packs.begin(), packs.end());
  JSON got = JSON::object({ { "status", status } });
  got.set("packs", JSON::parse(BrowserTests::json(packs)));
  report.check("app: a run with drive1 fetches its pack too and runs xmsmall.dsk in drive 0, games.dsk in drive 1", status == "Running." && BrowserTests::json(packs) == R"(["/app/restricted/contralto2/Disks/games.dsk","/app/restricted/contralto2/Disks/xmsmall.dsk"])", got.stringify());
  const bool executive = app.page().waitedForFunction("cycles => Module.roomCycles(0) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON halt      = app.halt();
  report.check("app: with a pack in drive 1 too, runs xmsmall.dsk past cycle " + std::to_string(App::EXECUTIVE_CYCLE) + ", the Alto Executive, with no halt", executive && halt.isNull(), halt.isNull() ? "undefined" : halt.stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppSaysItCannotFetchThePack(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "says it cannot fetch a pack that is not on the server")) {
    return;
  }
  const App         app(_tests, "?room=runs/nope.json", { { "**/runs/nope.json", App::servedRun(runWith("contralto2/Disks/nope.dsk", JSON())) } });
  const std::string status = app.statusOnceSettled();
  report.check("app: says it cannot fetch the pack of the run from its folder under restricted/ when it is not there", status.rfind("Not started: cannot fetch the pack restricted/contralto2/Disks/nope.dsk (", 0) == 0, JSON(status).stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppConnectsATridentBoardForARunWithTridentDrives(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "connects a Trident board for a run that names Trident drives")) {
    return;
  }
  const App         app(_tests, "?room=runs/trident.json", { { "**/runs/trident.json", App::servedRun(tridentRun()) }, { "**/restricted/disks/trident/test.dsk80.gz", App::servedT80Image() } });
  const std::string status = app.statusOnceSettled();
  const auto        packs  = app.requestsWhere([](const std::string& request) { return request.find("/disks/trident/") != std::string::npos; });
  JSON              got    = JSON::object({ { "status", status } });
  got.set("packs", JSON::parse(BrowserTests::json(packs)));
  report.check("app: a run that names Trident drives fetches the gzip-compressed image of each Trident pack it names, test.dsk80.gz from restricted/disks/trident/, and none for \"blank T-80\"",
               status == "Running." && BrowserTests::json(packs) == R"(["/app/restricted/disks/trident/test.dsk80.gz"])", got.stringify());
  const bool executive = app.page().waitedForFunction("cycles => Module.roomCycles(0) > cycles || window.interimHalts.length > 0", JSON(App::EXECUTIVE_CYCLE), App::EXECUTIVE_TIMEOUT_MILLIS);
  const JSON halt      = app.halt();
  report.check("app: with a Trident board, runs xmsmall.dsk past cycle " + std::to_string(App::EXECUTIVE_CYCLE) + ", the Alto Executive, with no halt", executive && halt.isNull(), halt.isNull() ? "undefined" : halt.stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppSaysItCannotFetchATridentPack(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "says it cannot fetch a Trident pack that is not on the server")) {
    return;
  }
  const App         app(_tests, "?room=runs/trident.json", { { "**/runs/trident.json", App::servedRun(tridentRun()) }, { "**/restricted/disks/trident/test.dsk80.gz", Route::notFound() } });
  const std::string status = app.statusOnceSettled();
  report.check("app: says it cannot fetch the compressed image of a Trident pack from its folder under restricted/ when it is not there", status.rfind("Not started: cannot fetch the pack restricted/disks/trident/test.dsk80.gz (", 0) == 0, JSON(status).stringify());
  report.check("app: says which script puts on the server the pack it cannot fetch", App::endsWith(status, "). Run ./fetch-resources.sh and then ./serve-wasm.sh again."), JSON(status).stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppAnswersTheKeysAfterAPackIsChosenInDrive1(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "answers the keys after a pack is chosen in drive 1")) {
    return;
  }
  const App app(_tests);
  app.runsPastTheExecutive();
  app.chooseThePack(1, _resources.file(Resources::GAMES));
  const bool goesOn = app.page().evaluate("() => Module.roomCycles(0)").asNumber() > App::EXECUTIVE_CYCLE;
  app.openTheCard();
  const JSON card      = app.page().evaluate("() => ({ packs: Array.from(document.querySelectorAll('#altoCard0 .drive .pack')).map(pack => pack.textContent), activity: document.querySelector('#altoCard0 .activity').textContent.includes('no pack'), startsFrom: Array.from(document.querySelectorAll('#altoCard0 .startFromPack')).some(button => button.checkVisibility()) })");
  report.check("app: a pack from the computer put in drive 1 leaves the Alto running, with its pack still in drive 0, its activity shows a pack in DP1, and there is no Start from it, as an Alto starts from drive 0",
               goesOn && card.stringify() == R"json({"packs":["contralto2/Disks/xmsmall.dsk","games.dsk (from your computer)"],"activity":false,"startsFrom":false})json", card.stringify());
  app.closeTheCard();
  const int before = app.blackPoints(App::ABOVE_PROMPT);
  app.page().click("#altoScreen0");
  app.typeShifted("Slash");
  App::waitForTheAnswerOf(app.page(), 0);
  const int after = app.blackPoints(App::ABOVE_PROMPT);
  report.check("app: the Alto with a new pack in drive 1 takes the keys: its Executive answers a ? typed on the canvas", before == 0 && after > 0, JSON::object({ { "before", before }, { "after", after } }).stringify());
  app.checkNoPageErrors(report);
}

void RunChecks::testAppTakesAScreenshotOfWhatItsScreenShows(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "takes a screenshot of what its screen shows")) {
    return;
  }
  const App app(_tests, App::XMSMALL_RUN, {}, { { RECORD_THE_BANNER_WHEN_A_SCREENSHOT_IS_TAKEN, JSON::array({ App::BANNER.top, App::BANNER.bottom }) } });
  app.runsPastTheExecutive();
  app.openTheCard();
  const Page::Download shot   = app.page().download("#altoCard0 .screenshot");
  const JSON           canvas = app.page().evaluate("() => window.interimBannerWhenScreenshotTaken");
  const int            png    = app.blackPointsOfThePNG(shot.bytes, App::BANNER);
  report.check("app: the screenshot, named after the run file, holds the screen: the black points of its banner rows are those of the canvas at the moment the PNG is taken from it",
               shot.name == "xmsmall.png" && png > 0 && canvas == JSON(png), JSON::object({ { "name", shot.name }, { "canvas", canvas }, { "png", png } }).stringify());
  app.checkNoPageErrors(report);
}
