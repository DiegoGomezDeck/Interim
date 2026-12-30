#ifndef ROMChecks_hpp
#define ROMChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Report.hpp"


class ROMChecks {
private:
  const BrowserTests& _tests;

  void testRoomPageRunsEachAltoWithTheROMsItNames(Report& report) const;

  void testRoomPageGivesEachAltoOfACableItsOwnROMs(Report& report) const;

  void testRoomPageSaysWhichROMsItCannotFetch(Report& report) const;

  void testRoomPageHidesWherePacksAndPROMsComeFromWhenThereAreNone(Report& report) const;

  void testRoomPageOfOneDemoOpensItAndOffersNothingElse(Report& report) const;

public:
  explicit ROMChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
