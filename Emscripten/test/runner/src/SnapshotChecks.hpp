#ifndef SnapshotChecks_hpp
#define SnapshotChecks_hpp

#include "App.hpp"
#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Resources.hpp"
#include "Room.hpp"
#include "Route.hpp"
#include "SnapshotFile.hpp"

#include <map>
#include <memory>
#include <string>


class SnapshotChecks {
private:
  struct Rectangle {
    int left;
    int top;
    int width;
    int height;
  };

  static const std::string TIME_SERVER_ROOM;
  static const std::string TIME_SERVER_FILE;
  static const std::string GATEWAY_PACK;
  static const std::string PYGMALION_ROOM;
  static const std::string PYGMALION_FACTORIAL;
  static const std::string PREPARED_ROOM;
  static const std::string PREPARED;
  static const std::string SHOWN_CHOICE;
  static const std::string SHOWN_SCRATCH;
  static const std::string IS_CHOOSING;
  static const std::string SECOND_START;
  static const std::string HAS_TWO_SCREENS;
  static const std::string THIRD_START;
  static const std::string IS_REFUSED;
  static const std::string SHOWN_SNAPSHOT_HELP;
  static const std::string STEPS_LEFT;
  static const std::string LAST_START_SCROLLED_TO;
  static const std::string INK;
  static const std::string SHOWN_SCREENS;
  static const std::string ARE_SCREENS_DRAWN;
  static const Rectangle   NET;
  static const Rectangle   FIRST_DIGIT_OF_THE_HOST;
  static const Rectangle   DATE_LINE;
  static const long long   SET_TIME_CYCLES         = 60000000;
  static const int         SET_TIME_TIMEOUT_MILLIS = 180000;

  const BrowserTests& _tests;
  const Resources     _resources;

  static App::Routes preparedRoom(const App::Routes& routes);

  static std::shared_ptr<Route> timeServerSaved();

  static JSON choiceOf(const Room& room);

  static std::string statusOnceNotFetching(const Room& room);

  static JSON fetchedOf(const Room& room);

  std::string bytesIn(const std::string& resource) const;

  SnapshotFile timeServerCarrying(const JSON& room) const;

  std::map<std::string, std::string> proms() const;

  static std::string inkOf(const Room& room, const Rectangle& rectangle);

  bool skipsWithoutTheTimeServerSnapshot(Report& report, const std::string& what) const;

  void testRoomPageOffersToStartFromScratchOrFromASnapshotOnTheServer(Report& report) const;

  void testRoomPageAsksNothingWithoutASnapshotOnTheServer(Report& report) const;

  void testRoomPageShowsTheScreenOfEveryAltoOfASnapshot(Report& report) const;

  void testRoomPageStartsFromScratchWhenTheUserChoosesIt(Report& report) const;

  void testRoomPageOpensTheSnapshotTheUserChooses(Report& report) const;

  void testRoomPageKeepsTheChoiceWhenASnapshotDoesNotOpen(Report& report) const;

  void testRoomPageRefusesTheSnapshotOfAnotherHardware(Report& report) const;

  void testRoomPageOpensASnapshotInTheRoomItCarries(Report& report) const;

  static JSON openedFromTheLobby(const Page& page, const std::string& file);

  void testLobbyOpensASnapshotFromTheComputerWithNothingOfItsOnTheServer(Report& report) const;

  void testRoomPageTakesFromTheServerTheDisksASnapshotDoesNotCarry(Report& report) const;

  void testLobbySaysWhyASnapshotFromTheComputerDoesNotOpen(Report& report) const;

  void testRoomPageTakesOneChoiceAtATime(Report& report) const;

  void testRoomPanelShowsTheHelpOfTheSnapshotAboveTheRooms(Report& report) const;

  bool skipsWithoutTheFactorialOfPygmalion(Report& report, const std::string& what) const;

  void testRoomPanelLeavesTheStepsASnapshotHasDone(Report& report) const;

  void testRoomPanelFoldsTheWholeHelpFromASnapshotOfTheUser(Report& report) const;

  void testRoomPageOffersTheStartsWholeOnAPhone(Report& report) const;

public:
  explicit SnapshotChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
