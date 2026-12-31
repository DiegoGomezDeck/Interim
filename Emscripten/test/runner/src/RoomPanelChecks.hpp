#ifndef RoomPanelChecks_hpp
#define RoomPanelChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Device.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Room.hpp"

#include <memory>
#include <string>


class RoomPanelChecks {
private:
  static const std::string TWO_ALTOS;
  static const std::string ONE_ALTO;
  static const std::string COVERED_BY_THE_BUTTON;
  static const std::string PANEL;
  static const std::string HELP_ONCE_SCROLLED;
  static const std::string BUTTON;
  static const std::string TOGGLE;
  static const std::string END_OF_THE_PANEL;
  static const std::string SHOWN_CARDS;
  static const std::string NOTICE;
  static const std::string START_THE_CLOCK_OF_THE_NOTICE;
  static const std::string DRAW_ON_THE_SCREEN;
  static const std::string WHILE_IT_FOLDS;

  const BrowserTests& _tests;

  std::unique_ptr<Room> roomOfTwo(const Device& device = Room::WINDOW) const;

  void testPanelHasTheNameTheButtonsAndTheParts(Report& report) const;

  void testInfoStartsFoldedOnASmallPage(Report& report) const;

  void testBackgroundAndBorderUnfoldAtTheEndOfTheAppearance(Report& report) const;

  void testHelpIsReachedUnderTheAppearanceOnAPhone(Report& report) const;

  void testHeaderStaysInSightInALowPanel(Report& report) const;

  void testButtonOpensThePanelAndItsCloseGivesItBack(Report& report) const;

  void testButtonStaysOverThePanelAndClosesIt(Report& report) const;

  void testEndOfThePanelRisesOverTheButton(Report& report) const;

  void testButtonGoesWithAnAltoAloneOverThePanel(Report& report) const;

  void testCardClosesWhenItsAltoLosesTheFocus(Report& report) const;

  void testCommandGoesToTheAltoOfItsCardWhicheverHasTheFocus(Report& report) const;

  void testAltosMakeRoomForTheButton(Report& report) const;

  void testPageWithNoRoomLeadsToTheLobby(Report& report) const;

  void testNoticeThatItRunsPassesAndAnErrorStays(Report& report) const;

  void testScreenshotOfTheCardHasThePointsOfTheAlto(Report& report) const;

  void testCardStaysUnderTheTitleOfItsAlto(Report& report) const;

  void testPartsFoldAndUnfoldStepByStep(Report& report) const;

  void testPartsFoldAtOnceWithReducedMotion(Report& report) const;

  void testPartTurnsBackFromWhereItIs(Report& report) const;

public:
  explicit RoomPanelChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
