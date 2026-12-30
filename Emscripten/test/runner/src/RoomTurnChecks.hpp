#ifndef RoomTurnChecks_hpp
#define RoomTurnChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Device.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Room.hpp"

#include <memory>
#include <string>


class RoomTurnChecks {
private:
  static const std::string TWO_ALTOS;
  static const std::string ONE_ALTO;
  static const std::string HELP_OF_THE_ROOM;
  static const std::string HELP_OF_THE_RUN;
  static const std::string TURNS_IN_THE_PANEL;
  static const std::string OPEN_CARD;
  static const std::string TURN_BUTTONS;
  static const std::string LONG_RUN;
  static const std::string HELP_OF_LONG_RUN;
  static const std::string TYPE_BUTTONS;
  static const std::string LOOKS_OF_THE_CARD;

  const BrowserTests& _tests;

  std::unique_ptr<Room> roomOfTwo(const Device& device = Room::WINDOW) const;

  std::unique_ptr<Room> roomOf(const std::string& name, const std::string& altos, const std::string& help, const Device& device) const;

  static JSON cardAfterTheTurn(const Room& room, const std::string& button);

  void testPanelHasAButtonForEachTurnOfTheRoom(Report& report) const;

  void testButtonsOfTheTurnsAreAsWideAsTheLongestName(Report& report) const;

  void testTurnFocusesItsAltoAndOpensItsCardOnItsSteps(Report& report) const;

  void testTitleOpensTheCardOnTheNextTurnOfItsAlto(Report& report) const;

  void testCardHasTheHelpAndTheCommandsThatNoStepTypes(Report& report) const;

  void testCardOfTheOnlyAltoHasItsStepsAndCommandsAsThePanel(Report& report) const;

  void testTurnOnAPhoneClosesThePanelOverItsCard(Report& report) const;

  void testButtonThatTypesSetsTypeApartFromItsCommand(Report& report) const;

  void testNextLooksAsTheButtonsThatType(Report& report) const;

  void testButtonThatTypesFadesWholeWhileItIsDisabled(Report& report) const;

public:
  explicit RoomTurnChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
