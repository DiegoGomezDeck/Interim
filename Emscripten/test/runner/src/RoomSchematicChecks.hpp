#ifndef RoomSchematicChecks_hpp
#define RoomSchematicChecks_hpp

#include "CheckList.hpp"
#include "Room.hpp"

#include <memory>
#include <string>


class RoomSchematicChecks {
private:
  static constexpr int MOVE_MILLIS = 400;

  static const std::string WIRED;
  static const std::string UNWIRED;
  static const std::string RUN;
  static const std::string BARE_RUN;
  static const std::string SHOWN;

  const BrowserTests& _tests;

  std::unique_ptr<Room> roomOf(const std::string& json, const Device& device) const;

  void toggleTheWiring(const Room& room) const;

  void testDrawsTheCableAndTheDevicesOfEachAlto(Report& report) const;

  void testDrawsTheBoxesOnWholePixels(Report& report) const;

  void testDrawsThemWithAnAltoFocusedToo(Report& report) const;

  void testDrawsTheDevicesOfTheOnlyAltoOfARun(Report& report) const;

  void testDrawsThemWithTheTitleBarsAndTheRoomButtonOffToo(Report& report) const;

  void testDrawsEachAltoAroundItsScreenAsChosen(Report& report) const;
  void testGoesToTheOverviewWhenADrawingIsChosen(Report& report) const;

  void testDrawsTheDevicesWithEachDrawnAlto(Report& report) const;

  void testNamesEachDrawnAltoOnItsMonitor(Report& report) const;

  void testOffersNothingWhereThereIsNothingToDraw(Report& report) const;

  void testDrawsEachDriveOnceItHasAPackFromTheComputer(Report& report) const;

  void testLightsEachDeviceAtWork(Report& report) const;

  void testLightsTheLampsOfTheDrawnDevicesWhileTheirAltoIsOn(Report& report) const;

  void testShowsTheSheetsOfTheDover(Report& report) const;

  void testCountsTheSheetsOfTheHyType(Report& report) const;

  void testShowsTheHyTypeTyping(Report& report) const;

  void testOpensTheHelpOfWhatIsDrawn(Report& report) const;

  void testOffersTheSheetsOrTheHelpOfAPrinter(Report& report) const;

  void testLightsTheTransceivers(Report& report) const;

public:
  explicit RoomSchematicChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
