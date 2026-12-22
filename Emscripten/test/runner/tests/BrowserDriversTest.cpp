#include "doctest.h"

#include "ChromeDriver.hpp"
#include "WebKitDriver.hpp"

#include <string>


TEST_CASE("ChromeDriver asks for headless Chrome, of a binary when it is given one, saving downloads in a folder, waiting for the page's load as told and logging the requests the page sends") {
  const ChromeDriver chrome("chromedriver", "/opt/chrome/chrome");
  const JSON         capabilities = chrome.capabilities(SessionOptions("/tmp/downloads", "none"));
  CHECK(capabilities["browserName"].asString() == "chrome");
  CHECK(capabilities["pageLoadStrategy"].asString() == "none");
  CHECK(capabilities["goog:chromeOptions"]["binary"].asString() == "/opt/chrome/chrome");
  CHECK(capabilities["goog:chromeOptions"]["args"][0].asString() == "--headless=new");
  CHECK(capabilities["goog:chromeOptions"]["prefs"]["download.default_directory"].asString() == "/tmp/downloads");
  CHECK_FALSE(capabilities["goog:chromeOptions"]["prefs"]["download.prompt_for_download"].asBoolean());
  CHECK(capabilities["goog:loggingPrefs"]["performance"].asString() == "ALL");
  CHECK(capabilities["goog:chromeOptions"]["perfLoggingPrefs"] == JSON::parse("{\"enableNetwork\":true,\"enablePage\":false}"));
  CHECK_FALSE(ChromeDriver("chromedriver", "").capabilities(SessionOptions("/tmp", "normal"))["goog:chromeOptions"].has("binary"));
}

TEST_CASE("ChromeDriver asks for a window bigger than every device a check emulates, so that a touch anywhere on the device's screen reaches the page as one the page may cancel") {
  const JSON args  = ChromeDriver("chromedriver", "").capabilities(SessionOptions("/tmp", "normal"))["goog:chromeOptions"]["args"];
  bool       asked = false;
  for (size_t i = 0; i < args.size(); i++) {
    asked = asked || args[i].asString() == "--window-size=1600,1200";
  }
  CHECK(asked);
}

TEST_CASE("ChromeDriver says what is missing when its driver does not run") {
  CHECK(ChromeDriver("no-such-chromedriver", "").missing() == "no no-such-chromedriver; set CHROMEDRIVER");
}

TEST_CASE("WebKitDriver asks WebKitWebDriver for its MiniBrowser in automation mode") {
  const WebKitDriver webKit("WebKitWebDriver", "/usr/lib/webkit2gtk-4.1/MiniBrowser");
  CHECK(webKit.capabilities() == JSON::parse("{\"webkitgtk:browserOptions\":{\"binary\":\"/usr/lib/webkit2gtk-4.1/MiniBrowser\",\"args\":[\"--automation\"]}}"));
}

TEST_CASE("WebKitDriver says what is missing: the MiniBrowser of WebKitGTK, then its driver") {
  CHECK(WebKitDriver("true", "").missing() == "no MiniBrowser of WebKitGTK; set WEBKIT_MINIBROWSER");
  CHECK(WebKitDriver("no-such-webdriver", "/bin/true").missing() == "no no-such-webdriver; set WEBKIT_WEBDRIVER");
}
