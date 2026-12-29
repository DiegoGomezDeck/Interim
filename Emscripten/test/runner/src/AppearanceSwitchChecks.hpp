#ifndef AppearanceSwitchChecks_hpp
#define AppearanceSwitchChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Device.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Room.hpp"

#include <memory>
#include <string>
#include <vector>


class AppearanceSwitchChecks {
private:
  static const std::string TWO_ALTOS;
  static const std::string SHOWN;
  static const std::string LISTEN_TO_WHAT_THE_ALTO_GETS;
  static const std::string PRESS_THE_MOUSE_ON;
  static const std::string IS_SHOWN;
  static constexpr int     HOLD_MILLIS = 2300;
  static constexpr int     MOVE_MILLIS = 500;

  const BrowserTests& _tests;

  std::unique_ptr<Room> roomOfTwo(const Device& device = Room::WINDOW) const;

  void turnOff(const Room& room, const std::vector<std::string>& switches) const;

  void hideTheRoomButton(const Room& room) const;

  void testAllOffLeavesNothingOnThePageButTheAltos(Report& report) const;

  void testTheTitleBarsHideAloneAndTheirPlaceBringsOneUnderThePointer(Report& report) const;

  void testTheRoomButtonHidesAlone(Report& report) const;

  void testSaysHowToBringTheRoomButtonBackOnceThePanelIsClosed(Report& report) const;

  void testGivesTheAltosTheRoomOfTheRoomButton(Report& report) const;

  void testTheMouseHeldOnTheBackgroundBringsTheRoomButtonBackAndTheAltoGetsNothing(Report& report) const;

  void testTheMouseHeldOnAnAltoIsForTheAlto(Report& report) const;

  void testAFingerHeldAnywhereBringsTheRoomButtonBackAndAMovingOneDoesNot(Report& report) const;

  void testCommandReturnHidesTheRoomButtonAndBringsItBack(Report& report) const;

  void testAHaltIsToldWithTheRoomButtonHidden(Report& report) const;

  void testCommandReturnDoesNothingBehindAQuestionNorWhenHeld(Report& report) const;

  void testTheMouseHeldOnACardIsForTheCard(Report& report) const;

  void testTheSwitchesWaitForTheRoom(Report& report) const;

public:
  explicit AppearanceSwitchChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
