#ifndef PowerChecks_hpp
#define PowerChecks_hpp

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


class PowerChecks {
private:
  static const std::string THREE_POWERS;
  static const std::string NO_PACKS;
  static const std::string POWER_OF;
  static const std::string RECORD_MESSAGES_TO_THE_WORKERS;
  static const std::string MESSAGES;
  static const std::string FORGET_THE_MESSAGES;
  static const std::string IS_OFF;
  static const std::string QUESTION;
  static const std::string TYPE_A_LINE;
  static const std::string ACTIVITY_OF;
  static const int         BY_ITSELF      = 0;
  static const int         WITH_BUTTON    = 1;
  static const int         NO_BUTTON      = 2;
  static const long long   RUNNING_CYCLES = 10000000;

  const BrowserTests& _tests;
  const Resources     _resources;

  std::unique_ptr<Room> threePowers() const;

  std::unique_ptr<Room> notStarted(const Device& device = Room::WINDOW) const;

  bool skipsWithoutItsPacks(Report& report, const std::string& what) const;

  static std::string powerButtonInTheCardOf(int machine);

  static void powerOffFromTheCardOf(const Room& room, int machine);

  static std::string powerButtonOnTheScreenOf(int machine);

  static JSON powerOf(const Room& room, int machine);

  static bool isOffOnceTold(const Room& room, int machine, bool isOff);

  static void waitUntilTheyRun(const Room& room, const JSON& machines);

  static bool isBlackWithItsButtonInTheMiddle(const JSON& power);

  void testCardHasThePowerButtonOnlyWhereTheRunHasOne(Report& report) const;

  void testAltoWithTheButtonWaitsOffForIt(Report& report) const;

  void testPowerButtonOnTheScreenOnlyPowersTheAltoOn(Report& report) const;

  void testPowerButtonOnTheScreenTakesTheKeyboard(Report& report) const;

  void testCardPowersItsAltoOffAndOnWhileTheOthersOnItsCableGoOn(Report& report) const;

  void testCardAsksBeforeItPowersItsAltoOff(Report& report) const;

  void testAltoThatIsOffTakesNoInput(Report& report) const;

  void testPowerTakesAwayTheHaltOfItsAlto(Report& report) const;

  void testAltoWithoutAButtonThatASnapshotLeftOffIsPoweredOnFromItsScreen(Report& report) const;

  void testPackChangedKeepsThePowerOfTheAltosOnTheCable(Report& report) const;

  void testPowerButtonFitsThePhones(Report& report) const;

public:
  explicit PowerChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
