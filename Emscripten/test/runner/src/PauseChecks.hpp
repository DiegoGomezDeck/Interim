#ifndef PauseChecks_hpp
#define PauseChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Device.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Resources.hpp"
#include "Room.hpp"

#include <memory>
#include <string>


class PauseChecks {
private:
  static const std::string TWO_ALTOS;
  static const std::string NO_PACKS;
  static const std::string SHOWN;
  static const std::string INK;
  static const std::string PLACE;
  static const long long   RUNNING_CYCLES = 60000000;
  static const int         PAUSED_MILLIS  = 2000;
  static const int         CURSOR_INK     = 200;
  static const int         SIGN_PIXELS    = 200;

  const BrowserTests& _tests;
  const Resources     _resources;

  std::unique_ptr<Room> twoAltos() const;

  bool skipsWithoutItsPacks(Report& report, const std::string& what) const;

  static void waitUntilBothRunPast(const Room& room, double cycles);

  static JSON cyclesOnceStill(const Room& room);

  static bool runsOnFrom(const Room& room, const JSON& before);

  void testPauseStopsEveryAltoAndResumeGoesOn(Report& report) const;

  void testPausedRoomTakesNoInput(Report& report) const;

  void testPackChangedKeepsThePause(Report& report) const;

  void testSnapshotOfAPausedRoom(Report& report) const;

  void testPauseFitsThePhones(Report& report) const;

  void testPanelNeverCoversTheSign(Report& report) const;

public:
  explicit PauseChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
