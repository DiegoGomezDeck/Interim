#ifndef RoomDriveChecks_hpp
#define RoomDriveChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Resources.hpp"
#include "Room.hpp"

#include <string>


class RoomDriveChecks {
private:
  static const std::string DRIVES_OF;
  static const std::string HARDWARE_OF;
  static const std::string PRINTER_OF;
  static const std::string OFFERS_TO_START;
  static const std::string HAS_GAMES;
  static const std::string RECORD_LOWEST_CYCLES;
  static const std::string CYCLES_NOW_AND_LATER;
  static const std::string PRINT_TWO_SHEETS;
  static const std::string RECORD_TABS_OPENED;
  static const std::string PDF_OF_THE_TAB;
  static const std::string COMMAND_LINE;
  static const int         RUNNING_CYCLES  = 10000000;
  static const int         COMMAND_CYCLES  = 60000000;
  static const int         DIABLO_44_BYTES = 406 * 2 * 12 * 534;

  const BrowserTests& _tests;
  const Resources     _resources;

  void testCardTellsTheDevicesOfItsAlto(Report& report) const;

  void testCardDownloadsThePackOfADrive(Report& report) const;

  void testCardChangesAPackAndStartsFromIt(Report& report) const;

  void testCardStartsOnlyItsAltoAgain(Report& report) const;

  void testCardTakesAPackOfADiablo44(Report& report) const;

  void testCardKeepsItsPackWhenTheNewOneIsNotAPack(Report& report) const;

  void testCardShowsTheSheetsItsAltoPrints(Report& report) const;

  void checkASheetOpensThePDF(Report& report, const Room& room) const;

public:
  explicit RoomDriveChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
