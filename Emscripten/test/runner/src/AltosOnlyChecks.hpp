#ifndef AltosOnlyChecks_hpp
#define AltosOnlyChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Device.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Room.hpp"

#include <memory>
#include <string>


class AltosOnlyChecks {
private:
  static const std::string TWO_ALTOS;
  static const std::string SHOWN;
  static const std::string LISTEN_TO_WHAT_THE_ALTO_GETS;
  static const std::string PRESS_THE_MOUSE_ON;
  static const std::string IS_ON;
  static constexpr int     HOLD_MILLIS = 2300;
  static constexpr int     MOVE_MILLIS = 500;

  const BrowserTests& _tests;

  std::unique_ptr<Room> roomOfTwo(const Device& device = Room::WINDOW) const;

  void enter(const Room& room) const;

  void testLeavesNothingOnThePageButTheAltos(Report& report) const;

  void testSaysHowToLeaveAndHidesThatToo(Report& report) const;

  void testGivesTheAltosTheRoomOfTheButton(Report& report) const;

  void testTheMouseHeldOnTheBackgroundLeavesItAndTheAltoGetsNothing(Report& report) const;

  void testTheMouseHeldOnAnAltoIsForTheAlto(Report& report) const;

  void testAFingerHeldAnywhereLeavesItAndAMovingOneDoesNot(Report& report) const;

  void testCommandReturnEntersAndLeavesIt(Report& report) const;

public:
  explicit AltosOnlyChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
