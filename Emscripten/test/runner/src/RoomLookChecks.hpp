#ifndef RoomLookChecks_hpp
#define RoomLookChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Room.hpp"

#include <memory>
#include <string>


class RoomLookChecks {
private:
  static const std::string TWO_ALTOS_ON_A_PICTURE;
  static const std::string TWO_ALTOS;
  static const std::string PICTURE_PATH;
  static const std::string GROUND;
  static const std::string BORDERS;
  static const std::string TITLE_BORDERS;
  static const std::string STRAY_CHOICES;
  static constexpr int     MOVE_MILLIS = 500;

  const BrowserTests& _tests;

  std::unique_ptr<Room> room() const;

  std::unique_ptr<Room> roomOf(const std::string& json) const;

  static JSON groundAfter(const Room& room, const std::string& choice);

  static JSON bordersAfter(const Room& room, const std::string& choice);

  static bool touches(const JSON& titles);

  static bool isBordered(const JSON& titles);

  void testRoomOpensOnItsOwnBackgroundWithABlackBorder(Report& report) const;

  void testRoomThatSaysNoBackgroundOpensOnGray(Report& report) const;

  void testPanelPaintsTheBackgroundAndGivesBackTheOneOfTheRoom(Report& report) const;

  void testPanelPaintsTheBackgroundOfAnAltoAlone(Report& report) const;

  void testPanelPutsABorderAroundEveryAltoAndTakesItAway(Report& report) const;

  void testChoicesStayOnTheirSwatchesWhenThePanelScrolls(Report& report) const;

public:
  explicit RoomLookChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
