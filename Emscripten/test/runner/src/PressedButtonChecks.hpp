#ifndef PressedButtonChecks_hpp
#define PressedButtonChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Device.hpp"
#include "JSON.hpp"
#include "Page.hpp"
#include "Report.hpp"
#include "Room.hpp"

#include <memory>
#include <string>


class PressedButtonChecks {
private:
  static const std::string TWO_ALTOS;
  static const std::string RECORD_THE_PRESSED_LOOKS;
  static const std::string LOOKS_THAT_ENDED;
  static const std::string HOLD_THE_TIMERS;
  static const std::string ENABLE_EVERY_BUTTON;
  static const std::string BUTTONS_THAT_LOOK_THE_SAME_WHILE_HELD;
  static const std::string LOOKS_PRESSED;
  static const int         SHORTEST_LOOK_MILLIS = 200;
  static const int         LONGEST_LOOK_MILLIS  = 600;

  const BrowserTests& _tests;

  std::unique_ptr<Page> openLobby(const Device& device) const;

  std::unique_ptr<Room> openRoom(const Device& device = Room::WINDOW) const;

  static JSON theLookThatEnded(const Page& page);

  static bool lastedAsAQuickTap(const JSON& looks);

  static void checkEveryButton(Report& report, const std::string& place, const Page& page);

  void testEveryButtonOfTheLobbyLooksPressedWhileHeld(Report& report) const;

  void testEveryButtonOfARoomLooksPressedWhileHeld(Report& report) const;

  void testTheButtonsOfTheEncyclopediaLookPressedWhileHeld(Report& report) const;

  void testAQuickClickActsAtOnceAndLooksPressedLongEnoughToBeSeen(Report& report) const;

  void testAButtonPressedWithTheKeyboardLooksPressed(Report& report) const;

  void testAQuickTapOnAMouseButtonLooksHeldLongEnoughToBeSeen(Report& report) const;

  void testAFingerThatScrollsTheLobbyPressesNoCard(Report& report) const;

  void testADisabledButtonDoesNotLookPressed(Report& report) const;

public:
  explicit PressedButtonChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
