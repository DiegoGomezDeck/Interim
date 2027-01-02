#ifndef App_hpp
#define App_hpp

#include "BrowserTests.hpp"
#include "Device.hpp"
#include "JSON.hpp"
#include "Page.hpp"
#include "Report.hpp"
#include "Resources.hpp"
#include "Route.hpp"

#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>


class App {
public:
  using Routes      = std::vector<std::pair<std::string, std::shared_ptr<Route>>>;
  using InitScripts = std::vector<std::pair<std::string, JSON>>;

  struct Rows {
    int top;
    int bottom;
  };

  static const std::string APP_PAGE;
  static const std::string XMSMALL_RUN;
  static const std::string RECORD_COMPILED_FUNCTIONS;
  static const std::string RECORD_AUDIO_CONTEXTS;
  static const std::string RECORD_POINTER_LOCK_REQUESTS;
  static const std::string SPEED_TEXT;
  static const std::string LIGHT_RED;
  static const std::string SCREEN_CORNERS;
  static const Rows        BANNER;
  static const Rows        ABOVE_PROMPT;
  static const long long   RESET_CYCLE              = 5000000;
  static const long long   EXECUTIVE_CYCLE          = 60000000;
  static const int         EXECUTIVE_TIMEOUT_MILLIS = 180000;
  static const int         STATUS_TIMEOUT_MILLIS    = 5000;
  static const int         CYCLES_TIMEOUT_MILLIS    = 60000;
  static const int         SPEED_TIMEOUT_MILLIS     = 3000;

private:
  static const long long   ANSWER_CYCLES      = 12000000;
  static const std::string BANNER_MARK;
  static const std::string SHOWN_RATIO;
  static const std::string MONOSPACE;
  static const int         BANNER_WAIT_MILLIS = 2000;
  static const size_t      T80_IMAGE_BYTES    = 76063950;
  static const int         SCREEN_CORNER_ROWS = 4;

  std::unique_ptr<Page> _page;

public:
  static InitScripts recordingCompiledFunctions(const InitScripts& initScripts = {});

  App(const BrowserTests& tests, const std::string& query = XMSMALL_RUN, const Routes& routes = {}, const InitScripts& initScripts = recordingCompiledFunctions(), const Device& device = Device::window(1000, 1000));

  Page& page() const;

  std::string statusOnceSettled() const;

  std::string run() const;

  void openTheCard() const;

  void closeTheCard() const;

  void chooseThePack(int unit, const std::string& file) const;

  void startFromThePackOfDrive0() const;

  JSON scrolledAndFocused() const;

  int inkOnTheScreen() const;

  int inkOnTheScreenOnceDrawn() const;

  int blackPoints(const Rows& rows) const;

  int blackPointsOfThePNG(const std::string& bytes, const Rows& rows) const;

  std::string pointAt(int x, int y) const;

  JSON shownSpeed() const;

  void typeOnTheAlto(const std::vector<std::string>& codes) const;

  void typeShifted(const std::string& code) const;

  void saveTheScreen(const std::string& file) const;

  void saveThePage(const std::string& file) const;

  void checkBanner(Report& report) const;

  void checkNoPageErrors(Report& report) const;

  std::vector<std::string> requestsWhere(const std::function<bool(const std::string& request)>& wanted) const;

  bool runsPastTheExecutive() const;

  JSON halt() const;

  static void waitForTheAnswerOf(const Page& page, int machine);

  static JSON cyclesOf(const Page& page);

  static std::string withCycles(const std::string& got, const Page& page);

  static void waitForCycles(const Page& page, int machine, long long cycles, int timeoutMillis);

  static void write(const std::string& file, const std::string& bytes);

  static Routes withoutPROMs(const Routes& routes = {});

  static bool skipsWithoutXMSMALL(Report& report, const Resources& resources, const std::string& what);

  static bool endsWith(const std::string& text, const std::string& end);

  static std::shared_ptr<Route> servedRun(const JSON& run);

  static std::shared_ptr<Route> servedT80Image();

};


#endif
