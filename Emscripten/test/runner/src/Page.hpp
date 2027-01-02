#ifndef Page_hpp
#define Page_hpp

#include "BrowserDriver.hpp"
#include "ChosenFiles.hpp"
#include "Device.hpp"
#include "JSON.hpp"
#include "RequestLog.hpp"
#include "Route.hpp"
#include "TemporaryFolder.hpp"
#include "TestBuild.hpp"
#include "TestSite.hpp"
#include "WebDriverSession.hpp"

#include <memory>
#include <string>
#include <vector>


class Page {
public:
  struct Download {
    std::string name;
    std::string file;
    std::string bytes;
  };

  struct FileChooser {
    bool        multiple;
    std::string accept;
  };

  static const int         DEFAULT_TIMEOUT_MILLIS = 30000;
  static const std::string ASK_FOR_THE_SETUP;

private:
  static const std::string PAGE_HOOKS;
  static const std::string SKIP_SETUP;
  static const std::string LANES;
  static const std::string CLICK_POINT;
  static const int         POLL_MILLIS          = 100;
  static const int         SLICE_MILLIS         = 2000;
  static const int         NETWORK_IDLE_MILLIS  = 500;
  static const int         FILE_CHOOSER_MILLIS  = 5000;
  static const int         DOWNLOAD_MILLIS      = 5000;
  static const int         PAGE_LOAD_MILLIS     = 300000;
  static const int         BETWEEN_LOOKS_MILLIS = 1000;

  TestSite                          _site;
  TemporaryFolder                   _downloads;
  mutable int                       _downloadCount;
  ChosenFiles                       _chosenFiles;
  std::unique_ptr<WebDriverSession> _session;
  mutable RequestLog                _requestLog;

  JSON devTools(const std::string& command, const JSON& parameters) const;

  JSON execute(const std::string& script, const JSON& arguments) const;

  JSON poll(const std::string& function, const JSON& argument, int timeoutMillis) const;

  std::string twoLooksAtTheLanes() const;

  void waitUntilActionable(const std::string& selector) const;

  bool landed() const;

  void performKey(const std::string& type, const std::string& code) const;

  static bool isNavigating(const std::string& error);

public:
  Page(const BrowserDriver& chrome, const TestBuild& build, const Device& device, const std::string& pageLoadStrategy = "normal");

  Page(const Page&) = delete;

  Page& operator=(const Page&) = delete;

  TestSite& site();

  std::string origin() const;

  void route(const std::string& glob, const std::shared_ptr<Route>& route);

  void addInitScript(const std::string& function, const JSON& argument = JSON());

  void goTo(const std::string& pathAndQuery) const;

  JSON evaluate(const std::string& function, const JSON& argument = JSON()) const;

  JSON waitForFunction(const std::string& function, const JSON& argument = JSON(), int timeoutMillis = DEFAULT_TIMEOUT_MILLIS) const;

  bool waitedForFunction(const std::string& function, const JSON& argument, int timeoutMillis) const;

  void waitForTimeout(int millis) const;

  void waitForLoad() const;

  void waitForNetworkIdle() const;

  std::string textContent(const std::string& selector) const;

  JSON boundingBox(const std::string& selector) const;

  void click(const std::string& selector) const;

  void mouseClick(double x, double y) const;

  void dispatchTouch(const std::string& type, const JSON& touchPoints) const;

  void pinchOnTheTrackpad(double x, double y, double delta) const;

  void showMotion(bool shown) const;

  void keyDown(const std::string& code) const;

  void keyUp(const std::string& code) const;

  void focus(const std::string& selector) const;

  void selectOption(const std::string& selector, int index) const;

  std::string title() const;

  std::string screenshot(const JSON& clip) const;

  std::string screenshotOf(const std::string& selector) const;

  std::string fullPageScreenshot() const;

  FileChooser chooseFile(const std::string& selector, const std::string& file) const;

  Download download(const std::string& selector) const;

  void grantClipboard() const;

  std::vector<std::string> workers() const;

  std::vector<std::string> errors() const;

  std::vector<JSON> console() const;

  std::vector<std::string> requests() const;

};


#endif
