#ifndef BootChecks_hpp
#define BootChecks_hpp

#include "App.hpp"
#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "JSON.hpp"
#include "JavaScriptCore.hpp"
#include "Report.hpp"
#include "Resources.hpp"

#include <string>
#include <utility>
#include <vector>


class BootChecks {
private:
  static const std::string                               RECORD_ACTIVITY_PANEL;
  static const std::string                               SCRIPTS_THE_PAGE_COMPILED;
  static const std::string                               SPEED_TEXT;
  static const std::string                               SHOWN_RATIO;
  static const std::string                               LIGHT_RED;
  static const std::string                               BLACK;
  static const std::string                               WHITE;
  static const std::string                               PASTED_TEXT;
  static const std::vector<std::pair<std::string, bool>> PASTED_TEXT_KEYS;
  static const App::Rows                                 BANNER;
  static const App::Rows                                 ABOVE_PROMPT;
  static const App::Rows                                 PASTED_LINES;
  static const App::Rows                                 TYPED_LINES;
  static const int                                       ACTIVITY_SAMPLE_MILLIS = 20;
  static const int                                       SPEED_TIMEOUT_MILLIS   = 3000;
  static const int                                       ANSWER_MILLIS          = 2000;
  static const int                                       AUDIO_MILLIS           = 500;
  static const int                                       PASTE_TIMEOUT_MILLIS   = 30000;
  static const int                                       CURSOR_TOP             = 0;

  const BrowserTests&  _tests;
  const Resources      _resources;
  const JavaScriptCore _javaScriptCore;

  void testAppBootsXMSMALL(Report& report) const;

  void testAppAnswersAKeyTypedBetweenTwoFrames(Report& report) const;

  void testAppTypesTheTextPastedWithTheShortcut(Report& report) const;

  void testAppWithNoRunBootsNothing(Report& report) const;

  void testAppSaysItCannotFetchTheRun(Report& report) const;

  void checkSpeedColourAgreesWithItsRatio(Report& report, const App& app) const;

  void checkActivityPanel(Report& report, const App& app) const;

  void checkAudio(Report& report, const App& app) const;

  void checkScriptsParseInJavaScriptCore(Report& report, const App& app) const;

  void typeKeys(const App& app, const std::vector<std::pair<std::string, bool>>& keys) const;

  int differingPoints(const App& app, const App::Rows& rows, const App::Rows& expectedRows) const;

  int differingPointsOnceSettled(const App& app, const App::Rows& rows, const App::Rows& expectedRows, int timeoutMillis) const;

  bool skipsWithoutXMSMALL(Report& report, const std::string& what) const;

public:
  explicit BootChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
