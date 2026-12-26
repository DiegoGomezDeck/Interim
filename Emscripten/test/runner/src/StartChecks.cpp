#include "StartChecks.hpp"

#include "App.hpp"
#include "Route.hpp"
#include "Waiting.hpp"

#include <filesystem>
#include <regex>


const std::string StartChecks::UNIT_TESTS                               = "InterimEmscriptenUnitTests";
const std::string StartChecks::RUN_DOCTEST_UNCOLORED_WITH_THE_RESOURCES = R"(([resourcesPath, resources]) => {
  const preloadResources = () => {
    Module.ENV.INTERIM_RESOURCES = resourcesPath;
    for (const resource of resources) {
      const file   = resourcesPath + resource;
      const folder = file.substring(0, file.lastIndexOf('/'));
      Module.FS.mkdirTree(folder);
      Module.FS.createPreloadedFile(folder, file.substring(folder.length + 1), file, true, true);
    }
  };
  window.Module = { arguments: ['--no-colors'], preRun: [preloadResources], onExit: status => console.log('EXIT ' + status) };
})";
const std::string StartChecks::FIRST_FRAME_ACTIVITY = R"({"halted":false,"cycles":0,"tasks":[],"mpc":"0","pc":"0","pcMoving":false,"drives":[],"tridents":[],"dac":0})";
const std::string StartChecks::FETCH_THE_RUN_LATE   = R"(() => {
  const nativeFetch = window.fetch;
  window.fetch = async (url, options) => {
    if (String(url).endsWith('runs/xmsmall.json')) {
      await new Promise(resolve => setTimeout(resolve, 500));
    }
    return nativeFetch(url, options);
  };
})";

StartChecks::StartChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void StartChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testUnitTests(report); });
  checks.add([this](Report& report) { testAppShowsTheScreenAndTheBanner(report); });
  checks.add([this](Report& report) { testAppSaysItCannotFetchThePROMs(report); });
  checks.add([this](Report& report) { testAppShowsTheSplashWhileItLoads(report); });
  checks.add([this](Report& report) { testAppHidesTheSplashOnTheFirstFrame(report); });
  checks.add([this](Report& report) { testAppSaysItCannotFetchTheDispatchPROM(report); });
  checks.add([this](Report& report) { testAppSaysItCannotFetchTheAltoIPROMs(report); });
  checks.add([this](Report& report) { testAppBootsARunOfTheAltoI(report); });
}

void StartChecks::testUnitTests(Report& report) const {
  const bool built = std::filesystem::exists(_tests.build().test(UNIT_TESTS + ".js"));
  report.check("unit tests: the host's doctest suite is built for the browser (make tests)", built, built ? UNIT_TESTS + ".js" : "none");
  if (!built) {
    return;
  }
  const auto page = _tests.newPage();
  JSON resources = JSON::array({});
  for (const std::string& file : _resources.unitTestFiles()) {
    resources.add(file);
  }
  page->addInitScript(RUN_DOCTEST_UNCOLORED_WITH_THE_RESOURCES, JSON::array({ "/resources/", resources }));
  page->goTo("/" + UNIT_TESTS + ".html");
  const auto exitLine = [&page]() {
    for (const JSON& line : page->console()) {
      if (line["text"].asString().compare(0, 5, "EXIT ") == 0) {
        return line["text"].asString();
      }
    }
    return std::string();
  };
  Waiting::until([&page, &exitLine]() { return !exitLine().empty() || !page->errors().empty(); }, UNIT_TESTS_TIMEOUT_MILLIS);
  const std::string exited = exitLine();
  const JSON        status = exited.empty() ? JSON() : JSON(std::stod(exited.substr(5)));
  const std::regex  doctestSummary("^\\[doctest\\] (test cases|assertions):");
  const std::regex  spaces("\\s+");
  std::vector<std::string> summary;
  for (const JSON& line : page->console()) {
    if (std::regex_search(line["text"].asString(), doctestSummary)) {
      summary.push_back(std::regex_replace(line["text"].asString(), spaces, " "));
    }
  }
  const bool passed = !status.isNull() && status.asNumber() == 0;
  if (!passed) {
    for (const JSON& line : page->console()) {
      report.log("   " + line["text"].asString());
    }
  }
  JSON got = JSON::object({ { "status", status } });
  got.set("summary", JSON::parse(BrowserTests::json(summary)));
  report.check("unit tests: the host's doctest suite passes in Chrome", passed, got.stringify());
  checkNoUnitTestSkipped(report, summary);
  report.check("unit tests: no page errors", page->errors().empty(), BrowserTests::json(page->errors()));
}

void StartChecks::checkNoUnitTestSkipped(Report& report, const std::vector<std::string>& summary) const {
  if (!_resources.bootXMSMALL()) {
    report.log("SKIP unit tests: those that boot xmsmall.dsk run (no PROMs or xmsmall.dsk in " + _resources.folder() + "/restricted/contralto2)");
    return;
  }
  const std::regex skippedCount("(\\d+) skipped");
  std::vector<int> skipped;
  for (const std::string& line : summary) {
    std::smatch match;
    if (std::regex_search(line, match, skippedCount)) {
      skipped.push_back(std::stoi(match[1]));
    }
  }
  report.check("unit tests: every test case runs, those that boot xmsmall.dsk too, its PROMs and disk fetched into the MEMFS", skipped.size() == 1 && skipped[0] == 0, BrowserTests::json(summary));
}

void StartChecks::testAppShowsTheScreenAndTheBanner(Report& report) const {
  const App         app(_tests, App::XMSMALL_RUN, {}, { { FETCH_THE_RUN_LATE, JSON() } });
  const std::string size = app.page().waitForFunction("() => { const c = document.getElementById('altoScreen0'); return c === null ? null : c.width + 'x' + c.height; }").asString();
  report.check("app: the canvas is the Alto screen, 606x808", size == "606x808", size);
  app.checkBanner(report);
  app.checkNoPageErrors(report);
}

void StartChecks::testAppSaysItCannotFetchThePROMs(Report& report) const {
  const App         app(_tests, App::XMSMALL_RUN, { { "**/ROM/AltoII/*", Route::notFound() } });
  const std::string status = app.statusOnceSettled();
  report.check("app: says it cannot fetch the Alto II XM PROMs from restricted/contralto2/ROM/AltoII/ when they are not there", status.rfind("Not started: cannot fetch the Alto II XM PROMs from restricted/contralto2/ROM/AltoII/ (", 0) == 0, JSON(status).stringify());
  app.checkNoPageErrors(report);
}

void StartChecks::testAppShowsTheSplashWhileItLoads(Report& report) const {
  const App         app(_tests, App::XMSMALL_RUN, { { "**/ROM/AltoII/*", Route::neverAnswered() } });
  const int         ink    = app.inkOnTheScreenOnceDrawn();
  const std::string status = app.page().textContent("#roomStatus");
  report.check("app: shows the Interim splash on the Alto screen while it fetches the PROMs", ink > 0 && status.rfind("Fetching", 0) == 0, JSON::object({ { "ink", ink }, { "status", status } }).stringify());
  app.checkNoPageErrors(report);
}

void StartChecks::testAppHidesTheSplashOnTheFirstFrame(Report& report) const {
  const App         app(_tests, App::XMSMALL_RUN, { { "**/ROM/AltoII/*", Route::notFound() } });
  const std::string status = app.statusOnceSettled();
  const int         ink    = app.inkOnTheScreenOnceDrawn();
  report.check("app: keeps the Interim splash on the Alto screen when the Alto cannot start, the status saying why", ink > 0 && status.rfind("Not started: ", 0) == 0, JSON::object({ { "ink", ink }, { "status", status } }).stringify());
  app.page().evaluate("activity => Module.onAltoActivity(0, JSON.stringify(activity))", JSON::parse(FIRST_FRAME_ACTIVITY));
  const int drawn = app.inkOnTheScreen();
  report.check("app: hides the splash as soon as the Alto draws its first frame", ink > 0 && drawn == 0, JSON::object({ { "ink", ink }, { "drawn", drawn } }).stringify());
  app.checkNoPageErrors(report);
}

void StartChecks::testAppSaysItCannotFetchTheDispatchPROM(Report& report) const {
  const App         app(_tests, App::XMSMALL_RUN, { { "**/ROM/AltoII/*", Route::fulfill(200, "application/octet-stream", std::string(256, '\0')) }, { "**/ROM/ACSOURCE.OLD", Route::notFound() } });
  const std::string status = app.statusOnceSettled();
  report.check("app: says it cannot fetch the dispatch PROM ACSOURCE.OLD, the Alto II 2KCTL.U3, from restricted/contralto2/ROM/ when the Alto II PROMs are there and it is not", status.rfind("Not started: cannot fetch the Alto II XM PROMs from restricted/contralto2/ROM/AltoII/ (restricted/contralto2/ROM/ACSOURCE.OLD: 404", 0) == 0, JSON(status).stringify());
  app.checkNoPageErrors(report);
}

JSON StartChecks::altoIMusic() {
  return JSON::object({ { "name", "Music on an Alto I" }, { "system", "Alto I" }, { "controlRAM", "1K" }, { "drive0", "contralto2/Disks/music.dsk" }, { "drive1", JSON() } });
}

void StartChecks::testAppSaysItCannotFetchTheAltoIPROMs(Report& report) const {
  const App         app(_tests, "?room=runs/alto-i.json", { { "**/runs/alto-i.json", App::servedRun(altoIMusic()) }, { "**/ROM/AltoI/*", Route::notFound() } });
  const std::string status = app.statusOnceSettled();
  report.check("app: says it cannot fetch the Alto I PROMs from restricted/contralto2/ROM/AltoI/ for a run of the Alto I when they are not there", status.rfind("Not started: cannot fetch the Alto I PROMs from restricted/contralto2/ROM/AltoI/ (", 0) == 0, JSON(status).stringify());
  app.checkNoPageErrors(report);
}

void StartChecks::testAppBootsARunOfTheAltoI(Report& report) const {
  if (!_resources.bootTheAltoI()) {
    report.log("SKIP app: a run of the Alto I fetches the Alto I PROMs and boots music.dsk (no Alto I PROMs or no music.dsk in " + _resources.folder() + "/restricted/contralto2)");
    return;
  }
  const App         app(_tests, "?room=runs/alto-i.json", { { "**/runs/alto-i.json", App::servedRun(altoIMusic()) } });
  const std::string status = app.statusOnceSettled();
  const std::string run    = app.run();
  std::vector<std::string> fetched;
  for (const std::string& request : app.page().requests()) {
    if (request.find("/ROM/") != std::string::npos) {
      fetched.push_back(request);
    }
  }
  std::vector<std::string> wanted;
  for (const std::string& prom : Resources::ALTO_I_PROMS) {
    wanted.push_back("/app/restricted/contralto2/ROM/AltoI/" + prom);
  }
  wanted.push_back("/app/restricted/contralto2/ROM/ACSOURCE.NEW");
  JSON got = JSON::object({ { "run", run }, { "status", status } });
  got.set("fetched", JSON::parse(BrowserTests::json(fetched)));
  report.check("app: a run whose system is the Alto I shows it, and fetches the 36 Alto I PROMs of restricted/contralto2/ROM/AltoI/ and the dispatch PROM ACSOURCE.NEW, the Alto I's DP14, and no Alto II PROM",
               run == "Music on an Alto I, Alto I, 1K control RAM" && status == "Running." && fetched == wanted, got.stringify());
  app.page().waitedForFunction("cycles => Module.roomCycles(0) > cycles || window.interimHalts.length > 0", JSON(ALTO_I_DATE_PROMPT_CYCLE), EXECUTIVE_TIMEOUT_MILLIS);
  const JSON shown  = app.page().evaluate("() => ({ cycles: Module.roomCycles(0), halt: window.interimHalts.length === 0 ? null : window.interimHalts[0] })");
  const int  ink    = app.blackPoints({ 0, 808 });
  const bool booted = shown["cycles"].asNumber() > ALTO_I_DATE_PROMPT_CYCLE && shown["halt"].isNull() && ink > 0;
  report.check("app: the Alto I boots music.dsk past cycle " + std::to_string(ALTO_I_DATE_PROMPT_CYCLE) + " with no halt, its screen showing the OS's text (the date prompt)", booted, JSON::object({ { "shown", shown }, { "ink", ink } }).stringify());
  app.checkNoPageErrors(report);
}
