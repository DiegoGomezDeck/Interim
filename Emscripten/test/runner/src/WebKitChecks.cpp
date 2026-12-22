#include "WebKitChecks.hpp"

#include "App.hpp"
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
  checks.add([this](Report& report) { testAppInWebKit(report); });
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

void WebKitChecks::testAppInWebKit(Report& report) const {
  BrowserDriver&    driver  = _tests.webKit();
  const std::string missing = driver.missing();
  if (!missing.empty()) {
    report.log("SKIP webkit: the page runs in WebKit, Safari's engine, with no errors and no JavaScript compiled at run time (" + missing + ")");
    return;
  }
  driver.start();
  const TemporaryFolder downloads;
  const TestSite        site(_tests.build().build(), _tests.build().resources());
  const auto            webKit = driver.openSession(SessionOptions(downloads.path(), "normal"));
  checkAppInWebKit(report, *webKit, site.origin());
}

void WebKitChecks::checkAppInWebKit(Report& report, const WebDriverSession& webKit, const std::string& origin) const {
  const bool boots = _resources.bootXMSMALL();
  webKit.command("POST", "/url", JSON::object({ { "url", origin + TestSite::WEBKIT_PAGE + App::XMSMALL_RUN } }));
  const bool started = waitInWebKit(webKit, "window.interimReady === true", PROGRAM_TIMEOUT_MILLIS);
  report.check("webkit: the page starts in WebKit, Safari's engine", started, started ? "true" : "false");
  if (boots && started) {
    const std::string past      = "Module.altoCycles() > " + std::to_string(App::EXECUTIVE_CYCLE) + " || window.interimHalt !== undefined";
    const bool        executive = waitInWebKit(webKit, past, App::EXECUTIVE_TIMEOUT_MILLIS);
    const JSON        state     = evaluate(webKit, "{ cycles: Module.altoCycles(), halt: window.interimHalt === undefined ? null : window.interimHalt }");
    report.check("webkit: runs xmsmall.dsk past cycle " + std::to_string(App::EXECUTIVE_CYCLE) + ", the Alto Executive, with no halt", executive && state["halt"].isNull(), state.stringify());
  }
  if (!boots) {
    report.log("SKIP webkit: boots xmsmall.dsk (no PROMs or xmsmall.dsk in " + _resources.folder() + "/restricted/contralto2)");
  }
  const JSON errors = evaluate(webKit, "window.interimErrors");
  report.check("webkit: no page errors", errors.size() == 0, errors.stringify());
  const JSON compiled = evaluate(webKit, "window.interimCompiled");
  report.check("webkit: the page compiles no JavaScript at run time, with new Function, eval or a string timer: all of it is in its files", compiled.size() == 0, compiled.stringify());
}
