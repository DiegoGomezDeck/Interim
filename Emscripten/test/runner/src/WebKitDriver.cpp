#include "WebKitDriver.hpp"

#include <cstdlib>
#include <unistd.h>


const std::vector<std::string> WebKitDriver::MINIBROWSERS = {
  "/usr/lib/x86_64-linux-gnu/webkit2gtk-4.1/MiniBrowser",
  "/usr/lib/aarch64-linux-gnu/webkit2gtk-4.1/MiniBrowser",
  "/usr/libexec/webkit2gtk-4.1/MiniBrowser"
};

const std::string WebKitDriver::XVFB = "Xvfb";

WebKitDriver::WebKitDriver(const std::string& driver, const std::string& miniBrowser) :
  _driver(driver),
  _miniBrowser(miniBrowser)
{
}

std::unique_ptr<WebKitDriver> WebKitDriver::fromTheEnvironment() {
  const char* const driver      = std::getenv("WEBKIT_WEBDRIVER");
  const char* const miniBrowser = std::getenv("WEBKIT_MINIBROWSER");
  return std::make_unique<WebKitDriver>(driver == nullptr ? "WebKitWebDriver" : driver, miniBrowser == nullptr ? installedMiniBrowser() : miniBrowser);
}

std::string WebKitDriver::installedMiniBrowser() {
  for (const std::string& miniBrowser : MINIBROWSERS) {
    if (access(miniBrowser.c_str(), X_OK) == 0) {
      return miniBrowser;
    }
  }
  return "";
}

std::string WebKitDriver::display() {
  const char* const display = std::getenv("DISPLAY");
  return display == nullptr ? "" : display;
}

JSON WebKitDriver::capabilities() const {
  return JSON::object({ { "webkitgtk:browserOptions", JSON::object({ { "binary", _miniBrowser }, { "args", JSON::array({ "--automation" }) } }) } });
}

std::string WebKitDriver::missing() const {
  if (_miniBrowser.empty()) {
    return "no MiniBrowser of WebKitGTK; set WEBKIT_MINIBROWSER";
  }
  if (!ChildProcess::runs({ _driver, "--help" })) {
    return "no " + _driver + "; set WEBKIT_WEBDRIVER";
  }
  if (display().empty() && !ChildProcess::runs({ "sh", "-c", "command -v " + XVFB })) {
    return "no DISPLAY and no " + XVFB;
  }
  return "";
}

void WebKitDriver::start() {
  std::string shown = display();
  if (shown.empty()) {
    _xvfb = std::make_unique<ChildProcess>(ChildProcess::Command{ XVFB, "-displayfd", "1", "-screen", "0", "1280x1024x24" }, ChildProcess::Environment());
    shown = ":" + _xvfb->readLine();
  }
  _server = std::make_unique<WebDriverServer>(_driver, ChildProcess::Environment{ { "DISPLAY", shown } });
}

std::unique_ptr<WebDriverSession> WebKitDriver::openSession(const SessionOptions&) const {
  return std::make_unique<WebDriverSession>(_server->client(), capabilities());
}
