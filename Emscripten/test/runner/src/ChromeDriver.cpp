#include "ChromeDriver.hpp"

#include <cstdlib>


const std::vector<std::string> ChromeDriver::SWITCHES = {
  "--headless=new",
  "--hide-scrollbars",
  "--window-size=1600,1200",
  "--mute-audio",
  "--blink-settings=primaryHoverType=2,availableHoverTypes=2,primaryPointerType=4,availablePointerTypes=4",
  "--no-sandbox",
  "--disable-field-trial-config",
  "--disable-background-networking",
  "--disable-background-timer-throttling",
  "--disable-backgrounding-occluded-windows",
  "--disable-back-forward-cache",
  "--disable-breakpad",
  "--disable-client-side-phishing-detection",
  "--disable-component-extensions-with-background-pages",
  "--disable-component-update",
  "--no-default-browser-check",
  "--disable-default-apps",
  "--disable-dev-shm-usage",
  "--disable-extensions",
  "--disable-features=AcceptCHFrame,AvoidUnnecessaryBeforeUnloadCheckSync,DestroyProfileOnBrowserClose,DialMediaRouteProvider,GlobalMediaControls,HttpsUpgrades,LensOverlay,MediaRouter,PaintHolding,ThirdPartyStoragePartitioning,Translate,AutoDeElevate,RenderDocument",
  "--allow-pre-commit-input",
  "--disable-hang-monitor",
  "--disable-ipc-flooding-protection",
  "--disable-popup-blocking",
  "--disable-prompt-on-repost",
  "--disable-renderer-backgrounding",
  "--force-color-profile=srgb",
  "--metrics-recording-only",
  "--no-first-run",
  "--password-store=basic",
  "--use-mock-keychain",
  "--no-service-autorun",
  "--disable-search-engine-choice-screen"
};

ChromeDriver::ChromeDriver(const std::string& driver, const std::string& browser) :
  _driver(driver),
  _browser(browser)
{
}

std::unique_ptr<ChromeDriver> ChromeDriver::fromTheEnvironment() {
  const char* const driver  = std::getenv("CHROMEDRIVER");
  const char* const browser = std::getenv("CHROMIUM_EXECUTABLE");
  return std::make_unique<ChromeDriver>(driver == nullptr ? "chromedriver" : driver, browser == nullptr ? "" : browser);
}

JSON ChromeDriver::capabilities(const SessionOptions& options) const {
  std::vector<JSON> switches(SWITCHES.begin(), SWITCHES.end());
  JSON              chromeOptions = JSON::object({
    { "args", JSON::array(switches) },
    { "prefs", JSON::object({ { "download.default_directory", options.downloadFolder() }, { "download.prompt_for_download", false } }) },
    { "perfLoggingPrefs", JSON::object({ { "enableNetwork", true }, { "enablePage", false } }) }
  });
  if (!_browser.empty()) {
    chromeOptions.set("binary", _browser);
  }
  return JSON::object({ { "browserName", "chrome" }, { "pageLoadStrategy", options.pageLoadStrategy() }, { "goog:loggingPrefs", JSON::object({ { "performance", "ALL" } }) }, { "goog:chromeOptions", chromeOptions } });
}

std::string ChromeDriver::missing() const {
  return ChildProcess::runs({ _driver, "--version" }) ? "" : "no " + _driver + "; set CHROMEDRIVER";
}

void ChromeDriver::start() {
  _server = std::make_unique<WebDriverServer>(_driver, ChildProcess::Environment());
}

std::unique_ptr<WebDriverSession> ChromeDriver::openSession(const SessionOptions& options) const {
  return std::make_unique<WebDriverSession>(_server->client(), capabilities(options));
}
