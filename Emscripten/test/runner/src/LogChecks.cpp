#include "LogChecks.hpp"

#include "App.hpp"
#include "Room.hpp"
#include "Route.hpp"
#include "Waiting.hpp"

#include <algorithm>


const std::string LogChecks::LINE_START              = "Interim: ";
const std::string LogChecks::NO_PACKS                = R"json({"name":"No packs","machines":[{"label":"Alan","drive0":null},{"label":"Adele","drive0":null}]})json";
const std::string LogChecks::TWO_ALTOS               = R"json({"name":"Two Altos","machines":[{"label":"Alan","drive0":"contralto2/Disks/xmsmall.dsk"},{"label":"Adele","drive0":"contralto2/Disks/xmsmall.dsk"}]})json";
const std::string LogChecks::SLOW_FOR_TWELVE_SECONDS = R"js(() => {
  workers.forEach(worker => worker.terminate());
  const speed = { kind: 'speed', machine: 1, text: '4.6 Mcycles/s', belowRealTime: true, cycles: 4586400, millis: 1000 };
  let   told  = 0;
  const tell  = () => {
    WORKER_MESSAGES.speed(speed);
    told += 1;
    if (told < 13) {
      setTimeout(tell, 1000);
    }
    else {
      WORKER_MESSAGES.halted({ kind: 'halted', machine: 1, reason: 'the microcode jumped to 0', cycles: 1234567 });
    }
  };
  tell();
})js";

LogChecks::LogChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void LogChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testLobbyLogsTheVersion(report); });
  checks.add([this](Report& report) { testRoomLogsWhyItDoesNotStart(report); });
  checks.add([this](Report& report) { testRoomLogsItsStartAndEachAltoReady(report); });
  checks.add([this](Report& report) { testRoomLogsOnceThatItIsSlowAndThatAnAltoHalted(report); });
  checks.add([this](Report& report) { testRoomLogsTheSnapshotSavedAndTheOneRefused(report); });
}

std::vector<std::string> LogChecks::linesOf(const Page& page) {
  std::vector<std::string> lines;
  for (const JSON& line : page.console()) {
    const std::string text = line["text"].asString();
    if (text.compare(0, LINE_START.size(), LINE_START) == 0) {
      lines.push_back(text);
    }
  }
  return lines;
}

std::vector<std::string> LogChecks::linesOnce(const Page& page, const std::string& last) {
  Waiting::until([&page, &last]() { return holds(linesOf(page), last); }, LINES_TIMEOUT_MILLIS);
  return linesOf(page);
}

bool LogChecks::holds(const std::vector<std::string>& lines, const std::string& text) {
  return countOf(lines, text) > 0;
}

int LogChecks::countOf(const std::vector<std::string>& lines, const std::string& text) {
  return (int) std::count_if(lines.begin(), lines.end(), [&text](const std::string& line) { return line.find(text) != std::string::npos; });
}

void LogChecks::testLobbyLogsTheVersion(Report& report) const {
  const auto page = _tests.newPage();
  page->goTo("/app/index.html");
  const std::vector<std::string> lines = linesOnce(*page, "version ");
  report.check("log: the Lobby writes the version to the browser's console, once", lines.size() == 1 && lines[0].compare(0, 21, "Interim: version 1.0 ") == 0, BrowserTests::json(lines));
}

void LogChecks::testRoomLogsWhyItDoesNotStart(Report& report) const {
  const Room room(_tests, "?room=rooms/log.json", App::withoutPROMs({ { "**/rooms/log.json", Route::fulfill(200, "application/json", NO_PACKS) } }));
  room.statusOnceSettled();
  const std::vector<std::string> lines = linesOnce(room.page(), "not started");
  report.check("log: a room writes the version, its start and why it does not start",
               lines.size() == 3 && holds({ lines[0] }, "version 1.0") && lines[1] == "Interim: room \"No packs\" starts, 2 Altos, from scratch" && holds({ lines[2] }, "Interim: room not started: cannot fetch the Alto II XM PROMs"),
               BrowserTests::json(lines));
  room.checkNoPageErrors(report);
}

void LogChecks::testRoomLogsItsStartAndEachAltoReady(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "a room logs each Alto that is ready")) {
    return;
  }
  const Room room(_tests, "?room=rooms/log.json", App::Routes{ { "**/rooms/log.json", Route::fulfill(200, "application/json", TWO_ALTOS) } });
  room.statusOnceSettled();
  linesOnce(room.page(), "Alan is ready in ");
  const std::vector<std::string> lines = linesOnce(room.page(), "Adele is ready in ");
  report.check("log: a room writes a line for each Alto that is ready, with the time it took", countOf(lines, "Interim: Alan is ready in ") == 1 && countOf(lines, "Interim: Adele is ready in ") == 1, BrowserTests::json(lines));
  room.checkNoPageErrors(report);
}

void LogChecks::testRoomLogsOnceThatItIsSlowAndThatAnAltoHalted(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "a room logs once that it is slow")) {
    return;
  }
  const Room room(_tests, "?room=rooms/log.json", App::Routes{ { "**/rooms/log.json", Route::fulfill(200, "application/json", TWO_ALTOS) } });
  room.statusOnceSettled();
  room.page().evaluate(SLOW_FOR_TWELVE_SECONDS);
  const std::vector<std::string> lines = linesOnce(room.page(), "halted");
  report.check("log: a room below real time for more than 10 seconds writes it once, not once a second", countOf(lines, "Interim: room is slow: 0.78× real time") == 1 && countOf(lines, "room is slow") == 1, BrowserTests::json(lines));
  report.check("log: a room writes where an Alto halted and why", holds(lines, "Interim: Adele halted at cycle 1234567: the microcode jumped to 0"), BrowserTests::json(lines));
  room.checkNoPageErrors(report);
}

void LogChecks::testRoomLogsTheSnapshotSavedAndTheOneRefused(Report& report) const {
  if (App::skipsWithoutXMSMALL(report, _resources, "a room logs the snapshot it saves")) {
    return;
  }
  const Room room(_tests, "?room=rooms/log.json", App::Routes{ { "**/rooms/log.json", Route::fulfill(200, "application/json", TWO_ALTOS) } });
  room.statusOnceSettled();
  room.page().click("#roomSave");
  room.page().waitForFunction("() => !document.getElementById('saveDownload').disabled");
  room.page().evaluate("() => { document.getElementById('saveName').value = 'before printing'; }");
  room.page().download("#saveDownload");
  const std::vector<std::string> saved = linesOnce(room.page(), "saved");
  report.check("log: a room writes the name of the snapshot saved", countOf(saved, "Interim: snapshot \"before printing\" saved") == 1, BrowserTests::json(saved));
  room.page().evaluate("() => openTheSnapshot('old one.snapshot', Promise.resolve(new Uint8Array(100)))");
  const std::vector<std::string> refused = linesOnce(room.page(), "refused");
  report.check("log: a room writes the snapshot it refuses and why", countOf(refused, "Interim: snapshot \"old one\" refused: this is not a snapshot of Interim") == 1, BrowserTests::json(refused));
  room.checkNoPageErrors(report);
}
