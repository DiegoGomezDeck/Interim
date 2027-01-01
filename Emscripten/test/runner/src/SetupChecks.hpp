#ifndef SetupChecks_hpp
#define SetupChecks_hpp

#include "App.hpp"
#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Device.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Resources.hpp"
#include "Room.hpp"

#include <memory>
#include <string>


class SetupChecks {
private:
  static const int         FILL_MILLIS = 10000;
  static const std::string TWO_ALTOS;
  static const std::string PROPOSING;
  static const std::string LOUD;
  static const std::string PREPARED;
  static const std::string SETUP;
  static const std::string IS_OPEN;
  static const std::string IS_CLOSED;
  static const std::string KEPT;
  static const std::string LAYOUT;
  static const std::string IS_CHOOSING;
  static const std::string OWN_SETUP_BUTTON;

  const BrowserTests& _tests;
  const Resources     _resources;

  static App::InitScripts asking(const std::string& kept = "", const std::string& last = "");

  std::unique_ptr<Room> roomOf(const std::string& json, const App::InitScripts& initScripts, const Device& device = Room::WINDOW) const;

  std::unique_ptr<Room> openedOn(const std::string& json, const App::InitScripts& initScripts, const Device& device = Room::WINDOW) const;

  std::unique_ptr<Room> preparedRoom(const App::InitScripts& initScripts) const;

  static JSON setupOf(const Room& room);

  static JSON keptOf(const Room& room);

  static bool hasStartedNothing(const Room& room);

  static void openAgain(const Room& room);

  void testFirstTimeAsksAndNothingRunsUntilSTART(Report& report) const;

  void testReturnStarts(Report& report) const;

  void testRoomNotSkippedAsksEachTime(Report& report) const;

  void testARoomStartsAsTheLastDemo(Report& report) const;

  void testProposalIsAskedOnceAndMarked(Report& report) const;

  void testProposalIsTakenAndGivenBack(Report& report) const;

  void testSoundOfTheLastDemoStaysOff(Report& report) const;

  void testBackReturnsToTheStartsAndLosesWhatWasTouched(Report& report) const;

  void testStartsHaveSetupOnlyWhereItIsSkipped(Report& report) const;

  void testChangesWhileRunningAreSeenAndKept(Report& report) const;

  void testSetupLeavesTheAltosInSight(Report& report) const;

  void testSetupCoversAnUprightPhoneToStart(Report& report) const;

  void testSnapshotCarriesTheSetup(Report& report) const;

  void testSnapshotShowsItsScreensBehindSetup(Report& report) const;

  void testPageOfOneDemoDoesNotAsk(Report& report) const;

public:
  explicit SetupChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
