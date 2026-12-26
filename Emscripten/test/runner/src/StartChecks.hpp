#ifndef StartChecks_hpp
#define StartChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Resources.hpp"

#include <string>
#include <vector>


class StartChecks {
private:
  static const std::string UNIT_TESTS;
  static const int         UNIT_TESTS_TIMEOUT_MILLIS  = 600000;
  static const int         EXECUTIVE_TIMEOUT_MILLIS   = 180000;
  static const long long   ALTO_I_DATE_PROMPT_CYCLE   = 30000000;
  static const std::string RUN_DOCTEST_UNCOLORED_WITH_THE_RESOURCES;
  static const std::string FIRST_FRAME_ACTIVITY;
  static const std::string FETCH_THE_RUN_LATE;

  const BrowserTests& _tests;
  const Resources     _resources;

  void testUnitTests(Report& report) const;

  void checkNoUnitTestSkipped(Report& report, const std::vector<std::string>& summary) const;

  void testAppShowsTheScreenAndTheBanner(Report& report) const;

  void testAppSaysItCannotFetchThePROMs(Report& report) const;

  void testAppShowsTheSplashWhileItLoads(Report& report) const;

  void testAppHidesTheSplashOnTheFirstFrame(Report& report) const;

  void testAppSaysItCannotFetchTheDispatchPROM(Report& report) const;

  void testAppSaysItCannotFetchTheAltoIPROMs(Report& report) const;

  void testAppBootsARunOfTheAltoI(Report& report) const;

  static JSON altoIMusic();

public:
  explicit StartChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
