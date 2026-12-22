#ifndef WebKitChecks_hpp
#define WebKitChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Resources.hpp"
#include "WebDriverSession.hpp"

#include <string>


class WebKitChecks {
private:
  static const int PROGRAM_TIMEOUT_MILLIS = 10000;
  static const int POLL_MILLIS            = 100;

  struct WebKitPage {
    std::string name;
    std::string url;
    std::string cycles;
    std::string halts;
  };

  const BrowserTests& _tests;
  const Resources     _resources;

  static WebKitPage app();

  static WebKitPage runInRoom();

  void testPagesInWebKit(Report& report) const;

  void checkInWebKit(Report& report, const WebDriverSession& webKit, const std::string& origin, const WebKitPage& page) const;

  static JSON evaluate(const WebDriverSession& webKit, const std::string& expression);

  static bool waitInWebKit(const WebDriverSession& webKit, const std::string& expression, int timeoutMillis);

public:
  explicit WebKitChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
