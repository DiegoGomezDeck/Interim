#ifndef LayoutChecks_hpp
#define LayoutChecks_hpp

#include "App.hpp"
#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Device.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Resources.hpp"

#include <string>


class LayoutChecks {
private:
  static const Device      SHORT_WINDOW;
  static const int         UNZOOMED_FONT_PIXELS = 16;
  static const std::string CONTROL_PLACES;
  static const std::string SCREEN_FIT;
  static const std::string MASTHEAD_LINE;
  static const std::string HELP_SHOWN;
  static const std::string TOUCH_CONTROLS;
  static const std::string DRIVES;
  static const std::string DRIVES_DISABLED;
  static const std::string RECORD_POINTER_LOCK_REQUESTS;
  static const std::string HELPED_RUN_NAME;

  const BrowserTests& _tests;
  const Resources     _resources;

  void testAppShowsThePackOfEachDrive(Report& report) const;

  void testAppGroupsItsControls(Report& report) const;

  void testAppFitsTheScreenInAPhoneWindow(Report& report) const;

  void testAppShowsTheScreenAtItsFullSizeOnTheDesktop(Report& report) const;

  void testAppKeepsTheMastheadInViewWhenTheAltoTakesTheKeyboard(Report& report) const;

  void testAppShowsAOneLineMastheadOnAPhone(Report& report) const;

  void testAppShowsTheWholeRunNameOnTheDesktop(Report& report) const;

  void testAppFoldsTheHelpOfTheRunOnAPhone(Report& report) const;

  void testAppShowsTheHelpOfTheRunUnfoldedOnTheDesktop(Report& report) const;

  void testEveryPageGivesAPhoneTouchSizedControls(Report& report) const;

  void testAppAlwaysShowsTheMouseHelp(Report& report) const;

  void testAppDisablesTheDrivesUntilTheRuntimeIsReady(Report& report) const;

  void testAppLocksThePointerOnTheCanvas(Report& report) const;

  void testAppShowsAnIdleActivityPanel(Report& report) const;

  void testAppCannotDownloadAPackWithNoAltoRunning(Report& report) const;

  void testAppCannotTakeAScreenshotWithNoAltoRunning(Report& report) const;

  App openAppOn(const Device& device, const std::string& query, const App::Routes& routes) const;

  App openHelpedRunOn(const Device& device) const;

  static App::Routes withoutPROMs(const App::Routes& routes = {});

  static JSON helpedRun();

  static bool fitsThePhone(const JSON& fit);

  static bool touchFriendly(const JSON& controls);

public:
  explicit LayoutChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
