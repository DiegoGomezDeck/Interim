#include "ProgramChecks.hpp"

#include "ProgramLine.hpp"
#include "Waiting.hpp"


const std::vector<std::string> ProgramChecks::PROGRAM_TESTS = { "display-test", "input-test", "audio-test", "alto-test", "printer-test" };

ProgramChecks::ProgramChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void ProgramChecks::addTo(CheckList& checks) const {
  for (const std::string& name : PROGRAM_TESTS) {
    checks.add([this, name](Report& report) { runProgramTest(report, name); });
  }
}

void ProgramChecks::runProgramTest(Report& report, const std::string& name) const {
  const auto page   = _tests.newPage();
  const auto isDone = [&page]() {
    for (const JSON& line : page->console()) {
      if (line["text"].asString().compare(0, 5, "DONE ") == 0) {
        return true;
      }
    }
    return false;
  };
  page->goTo("/" + name + ".html");
  const bool done = Waiting::until([&page, &isDone]() { return isDone() || !page->errors().empty(); }, PROGRAM_TIMEOUT_MILLIS);
  for (const JSON& line : page->console()) {
    const ProgramLine checked(line["text"].asString());
    if (checked.isCheck()) {
      report.check(name + ": " + checked.name(), checked.passed(), checked.got());
    }
  }
  report.check(name + ": reaches DONE", done && isDone(), done ? "DONE" : "timeout");
  report.check(name + ": no page errors", page->errors().empty(), BrowserTests::json(page->errors()));
}
