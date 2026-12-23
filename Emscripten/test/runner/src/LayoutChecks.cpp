#include "LayoutChecks.hpp"

#include "App.hpp"


const std::string LayoutChecks::TOUCH_CONTROLS = R"((tapTargetPixels) => {
  const shown    = element => element.getClientRects().length > 0;
  const controls = Array.from(document.querySelectorAll('button, .button')).filter(shown);
  return {
    small:          controls.filter(control => control.getBoundingClientRect().height < tapTargetPixels).map(control => (control.id || control.textContent.trim()) + ' ' + Math.round(control.getBoundingClientRect().height)),
    textSizeAdjust: getComputedStyle(document.documentElement).webkitTextSizeAdjust
  };
})";

LayoutChecks::LayoutChecks(const BrowserTests& tests) :
  _tests(tests)
{
}

void LayoutChecks::addTo(CheckList& checks) const {
  checks.add([this](Report& report) { testLauncherGivesAPhoneTouchSizedControls(report); });
  checks.add([this](Report& report) { testAppLocksThePointerOnTheCanvas(report); });
}

bool LayoutChecks::touchFriendly(const JSON& controls) {
  return controls["small"].items().empty() && controls["textSizeAdjust"] == JSON("100%");
}

void LayoutChecks::testLauncherGivesAPhoneTouchSizedControls(Report& report) const {
  for (const Device& phone : Device::PHONES) {
    const auto page = _tests.newPage(phone);
    page->goTo("/app/");
    page->waitedForFunction("() => document.querySelectorAll('#runs > li').length > 0", JSON(), App::STATUS_TIMEOUT_MILLIS);
    const JSON launcher = page->evaluate(TOUCH_CONTROLS, Device::TAP_TARGET_PIXELS);
    report.check("app: on an " + phone.name() + " window every button and link button of the launcher is at least " + std::to_string(Device::TAP_TARGET_PIXELS) + " px tall, and the page asks for no text size adjustment",
                 touchFriendly(launcher), launcher.stringify());
    report.check("app: no page errors", page->errors().empty(), BrowserTests::json(page->errors()));
  }
}

void LayoutChecks::testAppLocksThePointerOnTheCanvas(Report& report) const {
  const App app(_tests, App::XMSMALL_RUN, {}, App::recordingCompiledFunctions({ { App::RECORD_POINTER_LOCK_REQUESTS, JSON() } }));
  app.page().click("#altoScreen0");
  const JSON requests = app.page().evaluate("() => window.interimPointerLockRequests");
  report.check("app: a click on the canvas locks the pointer to it, so the Alto cursor reaches every edge", requests.stringify() == "[\"altoScreen0\"]", requests.stringify());
  app.checkNoPageErrors(report);
}
