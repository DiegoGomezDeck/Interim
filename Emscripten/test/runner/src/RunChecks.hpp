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
  struct WrongRun {
    std::string file;
    std::string body;
    std::string status;
    std::string what;
  };

  static const std::vector<WrongRun> WRONG_RUNS;
  static const std::string           SHOWN_COMMANDS;
  static const std::string           LONG_COMMANDS_KEPT_INSIDE;
  static const std::string           TWO_COMMANDS;
  static const std::string           PRINTER_PANEL;
  static const std::string           PRINTED_PAGE;
  static const std::string           PACK_FILES_IN_THE_WASM;
  static const size_t                T80_IMAGE_BYTES = 76063950;

  const BrowserTests& _tests;
  const Resources     _resources;

  void testAppSaysWhatIsWrongWithARun(Report& report) const;

  void testAppShowsThePrinterOnlyForARunThatPrintsOnTheDover(Report& report) const;

  void testAppShowsEachPagePrintedInThePrinterPanel(Report& report) const;

  void testAppBootsTheRunOfTheURL(Report& report) const;

  void testAppShowsTheDescriptionAndHelpOfTheRun(Report& report) const;

  void testAppShowsTheCommandsOfTheRun(Report& report) const;

  void testAppTypesTheTextOfTheCommandChosen(Report& report) const;

  void testAppWrapsTheLongCommandsOfARun(Report& report) const;

  void testAppTypesTheCommandOnTheAlto(Report& report) const;

  void testAppIgnoresTheOldDiskParameters(Report& report) const;

  void testAppBootsARunWithAPackInDrive1(Report& report) const;

  void testAppSaysItBootsNothingWithNoPackInDrive0(Report& report) const;

  void testAppSaysItCannotFetchThePack(Report& report) const;

  void testAppConnectsATridentBoardForARunWithTridentDrives(Report& report) const;

  void testAppReadsWhichTridentPacksOfARunAreBlank(Report& report) const;

  void testAppSaysItCannotFetchATridentPack(Report& report) const;

  App openPrinterRun() const;

  static JSON runWith(const JSON& drive0, const JSON& drive1);

  static JSON tridentRun();

  static JSON longCommandsRun();

  static std::string sheetPNG();

  static std::string gzipped(const std::string& bytes);

  static std::string pngChunk(const std::string& type, const std::string& data);

public:
  explicit RunChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
