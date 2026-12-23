#ifndef RunChecks_hpp
#define RunChecks_hpp

#include "App.hpp"
#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Resources.hpp"

#include <string>
#include <vector>


class RunChecks {
private:
  static const std::string LONG_COMMANDS_KEPT_INSIDE;
  static const std::string RECORD_THE_BANNER_WHEN_A_SCREENSHOT_IS_TAKEN;

  const BrowserTests& _tests;
  const Resources     _resources;

  void testAppFetchesNothingForAWrongRun(Report& report) const;

  void testAppBootsTheRunOfTheURL(Report& report) const;

  void testAppWrapsTheLongCommandsOfARun(Report& report) const;

  void testAppBootsARunWithAPackInDrive1(Report& report) const;

  void testAppSaysItCannotFetchThePack(Report& report) const;

  void testAppConnectsATridentBoardForARunWithTridentDrives(Report& report) const;

  void testAppSaysItCannotFetchATridentPack(Report& report) const;

  void testAppAnswersTheKeysAfterAPackIsChosenInDrive1(Report& report) const;

  void testAppTakesAScreenshotOfWhatItsScreenShows(Report& report) const;

  static JSON runWith(const JSON& drive0, const JSON& drive1);

  static JSON tridentRun();

  static JSON longCommandsRun();

public:
  explicit RunChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
