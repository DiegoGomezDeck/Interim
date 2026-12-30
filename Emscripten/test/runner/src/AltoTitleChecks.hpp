#ifndef AltoTitleChecks_hpp
#define AltoTitleChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "Resources.hpp"
#include "Room.hpp"

#include <memory>
#include <string>


class AltoTitleChecks {
private:
  static const std::string READ_TITLES;
  static const std::string TOLD_TITLE;
  static const std::string TOLD_FORTY;
  static const std::string ONE_ALTO;
  static const std::string LONG_NAME;
  static const std::string SHORT_NAME;
  static const std::string LONG_TITLE;
  static const std::string SHORT_TITLE;
  static const std::string NO_SPEED_TITLE;
  static const std::string TITLE_OF_SIX;
  static const std::string TURNED_OF_SIX;
  static const std::string THUMBNAIL;
  static const std::string THUMBNAIL_AS_HIGH;
  static const std::string SHORT_TURNED;
  static const std::string MIDDLE;
  static const std::string TURNED;
  static const std::string ACCENT;
  static const Device      LARGE_WINDOW;

  const BrowserTests& _tests;
  const Resources     _resources;

  std::unique_ptr<Room> roomOfOne() const;

  std::unique_ptr<Room> roomOf(const std::string& altos) const;

  void testTitleShowsTheSpeedOfEveryAltoFocusedOrNot(Report& report) const;

  void testTitleDrawsABarForEachSecondAndDotsAtTheirAverage(Report& report) const;

  void testTitleTurnsItsSpeedWithItsName(Report& report) const;

  void testTitleIsAsLongAsTheShortSideOfItsScreen(Report& report) const;

  void testTitleShowsTheBarsThatFit(Report& report) const;

  void testTitleInARoomOfSixShowsTheSpeed(Report& report) const;

  void testShortTitleKeepsOnlyTheName(Report& report) const;

  void testShortTitleGivesALongNameTwoLines(Report& report) const;

  void testTitleSetsTheNameApartFromTheSpeed(Report& report) const;

  void testTitleNamesTheSnapshotUnderTheAlto(Report& report) const;

  void testSpeedInTheTitleOpensTheCard(Report& report) const;

  static JSON told(const Room& room, const std::string& place);

  static bool isNear(const JSON& pixels, double expected);

  static double rightOf(const JSON& box);

  static double bottomOf(const JSON& box);

public:
  explicit AltoTitleChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
