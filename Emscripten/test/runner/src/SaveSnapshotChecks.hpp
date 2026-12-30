#ifndef SaveSnapshotChecks_hpp
#define SaveSnapshotChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "JSON.hpp"
#include "Page.hpp"
#include "Report.hpp"
#include "Resources.hpp"
#include "Room.hpp"

#include <string>


class SaveSnapshotChecks {
private:
  static const std::string THREE_ALTOS;
  static const std::string SHOWN_QUESTION;
  static const std::string WRITE_NOTES;
  static const std::string OPENED_NOTES;
  static const std::string OFFERED_NOTES;
  static const std::string CAN_DOWNLOAD;
  static const std::string OPENED;
  static const std::string IS_SETTLED;
  static const long long   SAVED_CYCLES = 20000000;

  const BrowserTests& _tests;
  const Resources     _resources;

  bool skipsWithoutXmsmall(Report& report, const std::string& what) const;

  static JSON question(const Room& room);

  static bool isTaken(const Room& room);

  static JSON openedFromTheLobby(const Page& page, const Page::Download& snapshot);

  static bool isRunningFrom(const Page& page, const JSON& cycles);

  Room threeAltosRunning() const;

  void testRoomPageDownloadsASnapshotThatOpensWithNothingOnTheServer(Report& report) const;

  void testRoomPageShowsTheNotesOfWhoeverSavedASnapshot(Report& report) const;

  void testRoomPageLeavesOutOfASnapshotTheDisksAndTheROMs(Report& report) const;

  void testSnapshotOfAltosWithROMsOfTheirOwnOpensWithThem(Report& report) const;

  void testRoomPageSaysWhyItSavesNoSnapshot(Report& report) const;

  void testRoomPageAsksWhatToSaveWholeOnAPhone(Report& report) const;

public:
  explicit SaveSnapshotChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
