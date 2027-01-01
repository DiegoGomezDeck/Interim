#include "WebKitChecks.hpp"

#include "App.hpp"
#include "Room.hpp"
#include "SessionOptions.hpp"
#include "TemporaryFolder.hpp"
#include "TestSite.hpp"

#include <chrono>
#include <thread>


WebKitChecks::WebKitChecks(const BrowserTests& tests) :
  _tests(tests),
  _resources(tests.build().resources())
{
}

void WebKitChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testRunInWebKit(report); });
}

WebKitChecks::WebKitPage WebKitChecks::runInRoom() {
  return { "a run in room.html", TestSite::WEBKIT_ROOM_PAGE + Room::XMSMALL_RUN, "Module.roomCycles(0)", "window.interimHalts" };
}

JSON WebKitChecks::evaluate(const WebDriverSession& webKit, const std::string& expression) {
  return webKit.command("POST", "/execute/sync", JSON::object({ { "script", "return " + expression }, { "args", JSON::array({}) } }));
}

bool WebKitChecks::waitInWebKit(const WebDriverSession& webKit, const std::string& expression, int timeoutMillis) {
  const auto start = std::chrono::steady_clock::now();
  while (!evaluate(webKit, expression).asBoolean()) {
    if (std::chrono::steady_clock::now() - start > std::chrono::milliseconds(timeoutMillis)) {
      return false;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(POLL_MILLIS));
  }
  return true;
}

void WebKitChecks::testRunInWebKit(Report& report) const {
  BrowserDriver&    driver  = _tests.webKit();
  const std::string missing = driver.missing();
  if (!missing.empty()) {
    report.log("SKIP webkit: a run in room.html runs in WebKit, Safari's engine, with no errors and no JavaScript compiled at run time (" + missing + ")");
    return;
  }
  driver.start();
  const TemporaryFolder downloads;
  const TestSite        site(_tests.build().build(), _tests.build().resources());
  checkInWebKit(report, *driver.openSession(SessionOptions(downloads.path(), "normal")), site.origin(), runInRoom());
}

void WebKitChecks::checkInWebKit(Report& report, const WebDriverSession& webKit, const std::string& origin, const WebKitPage& page) const {
  const bool boots = _resources.bootXMSMALL();
  webKit.command("POST", "/url", JSON::object({ { "url", origin + page.url } }));
  const bool asked = waitInWebKit(webKit, "document.getElementById('roomSetup') !== null && document.getElementById('roomSetup').checkVisibility()", PROGRAM_TIMEOUT_MILLIS);
  report.check("webkit: " + page.name + " asks for its Setup first", asked, asked ? "true" : "false");
  evaluate(webKit, "document.getElementById('setupGo').click()");
  const bool started = waitInWebKit(webKit, "window.interimReady === true", PROGRAM_TIMEOUT_MILLIS);
  report.check("webkit: " + page.name + " starts in WebKit, Safari's engine", started, started ? "true" : "false");
  if (boots && started) {
    const std::string past      = page.cycles + " > " + std::to_string(App::EXECUTIVE_CYCLE) + " || " + page.halts + ".length > 0";
    const bool        executive = waitInWebKit(webKit, past, App::EXECUTIVE_TIMEOUT_MILLIS);
    const JSON        state     = evaluate(webKit, "{ cycles: " + page.cycles + ", halts: " + page.halts + " }");
    report.check("webkit: " + page.name + " runs xmsmall.dsk past cycle " + std::to_string(App::EXECUTIVE_CYCLE) + ", the Alto Executive, with no halt", executive && state["halts"].size() == 0, state.stringify());
  }
  if (!boots) {
    report.log("SKIP webkit: " + page.name + " boots xmsmall.dsk (no PROMs or xmsmall.dsk in " + _resources.folder() + "/restricted/contralto2)");
  }
  const JSON errors = evaluate(webKit, "window.interimErrors");
  report.check("webkit: no page errors in " + page.name, errors == JSON::array({}), errors.stringify());
  const JSON compiled = evaluate(webKit, "window.interimCompiled");
  report.check("webkit: " + page.name + " compiles no JavaScript at run time, with new Function, eval or a string timer: all of it is in its files", compiled == JSON::array({}), compiled.stringify());
}
