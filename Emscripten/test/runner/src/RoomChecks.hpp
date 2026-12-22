#ifndef RoomChecks_hpp
#define RoomChecks_hpp

#include "App.hpp"
#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Resources.hpp"
#include "Room.hpp"

#include <string>


class RoomChecks {
private:
  static const std::string RECORD_MOUSE_UPS_AFTER_THE_PAGE;
  static const std::string PRESS_AND_RELEASE_IN_THE_MIDDLE_OF;
  static const std::string BLACK_POINTS_OF;
  static const std::string NO_SUCH_RUN_ROOM;
  static const std::string SCREEN_CORNERS;

  const BrowserTests& _tests;
  const Resources     _resources;

  void testRoomPageStartsEveryAltoOfTheRoomInTheOverview(Report& report) const;

  void testRoomPageFocusesTheAltoClickedAndGoesBackToTheOverview(Report& report) const;

  void testRoomPageFocusingClickOnlyFocuses(Report& report) const;

  void testRoomPageFetchesTheTridentPacksThatAreNotBlank(Report& report) const;

  void testRoomPageSaysWhatIsWrongWithTheRoom(Report& report) const;

  void testRoomPageRunsEachAltoInAWebWorkerOfItsOwn(Report& report) const;

  void testRoomPageTypesOnTheFocusedAlto(Report& report) const;

  void testRoomPageRunsTheAltosOnItsCableInOneWorker(Report& report) const;

  static JSON focusOf(const Room& room);

public:
  explicit RoomChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
