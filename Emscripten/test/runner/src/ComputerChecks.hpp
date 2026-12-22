#ifndef ComputerChecks_hpp
#define ComputerChecks_hpp

#include "App.hpp"
#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "JSON.hpp"
#include "Page.hpp"
#include "Report.hpp"
#include "Resources.hpp"

#include <string>
#include <vector>


class ComputerChecks {
private:
  struct Screenshot {
    std::string name;
    std::string size;
    std::string bytes;
  };

  static const std::vector<std::string> COMMAND_KEYS;
  static const std::string              COMMAND_LINE;
  static const std::string              URL_PARAMETERS;
  static const std::string              DOWNLOAD_BUTTONS;
  static const std::string              RECORD_THE_BANNER_WHEN_A_SCREENSHOT_IS_TAKEN;
  static const std::string              PNG_SIGNATURE;
  static const std::string              BACKGROUND_PATH;
  static const std::string              PAGE_IMAGE;
  static const std::string              PANEL_BORDERS;

  const BrowserTests& _tests;
  const Resources     _resources;

  void testAppSaysWhatIsWrongWithARunFromTheUsersComputer(Report& report) const;

  void testAppSaysWhatIsWrongWithTheHostAddressOfARun(Report& report) const;

  void testAppShowsTheBackgroundColorOfARun(Report& report) const;

  void testAppShowsTheBackgroundImageOfARun(Report& report) const;

  void testAppSetsThePanelsApartFromABackgroundImage(Report& report) const;

  void testAppRefusesARunOnTheUDPCable(Report& report) const;

  void testAppStartsTheAltoWithItsWholeRun(Report& report) const;

  void testAppResetsTheAltoWhenADriveChanges(Report& report) const;

  void testAppBootsAPackFromTheUsersComputer(Report& report) const;

  void testAppDownloadsThePackOfADrive(Report& report) const;

  void testAppDownloadsAScreenshotNamedAfterTheRun(Report& report) const;

  void testAppOpensARunFromTheUsersComputer(Report& report) const;

  App openAppWithTheBackgroundImage() const;

  static Page::FileChooser openARunFromMyComputer(const App& app, const std::string& file);

  static JSON pageColorAroundTheAltoOf(const App& app, const JSON& run);

  static JSON pageImageAroundTheAltoOf(const App& app, const JSON& run);

  static bool showsTheBackgroundImage(const JSON& shown, const std::string& size, const std::string& repeat);

  static JSON runStarted(const App& app, const JSON& run);

  static Page::Download downloadedPack(const App& app, int unit);

  static Screenshot downloadedScreenshot(const App& app);

  static std::string pngSize(const std::string& bytes);

  static std::string packText(const std::string& bytes);

public:
  explicit ComputerChecks(const BrowserTests& tests);

  void addTheRunsOpenedTo(CheckList& checks) const;

  void addTheBootsTo(CheckList& checks) const;

};


#endif
