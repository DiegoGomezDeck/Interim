#ifndef RoomChecks_hpp
#define RoomChecks_hpp

#include "App.hpp"
#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "CommittedFiles.hpp"
#include "Device.hpp"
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
  static const std::string SHIFT_DOWN_AND_LEAVE;
  static const std::string SHIFT_DOWN;
  static const std::string SLASH_WITH_SHIFT;
  static const std::string SLASH_WITHOUT_SHIFT;
  static const std::string NO_DRIVE_ROOM;
  static const std::string ALTOS_BEFORE_THEY_START;
  static const std::string SAY_THE_PACK_FILES;
  static const std::string ASK_THE_PACK_FILES;
  static const std::string GENERAL_HELP;
  static const std::string GENERAL_HELP_IS_SHOWN;
  static const std::string BROWSER_EVENTS_ON_THE_SCREEN;
  static const std::string BACKGROUND_PATH;
  static const std::string SHOWN_LOBBY_QUESTION;
  static const std::string SHOWN_BACKGROUND;
  static const std::string SHOWN_ORIGINS;
  static const std::string RECORD_PASTES_TO_THE_WORKERS;
  static const std::string ONE_ALTO;
  static const std::string TITLES_AND_SCREENS;
  static const std::string SHOWN_ROOM_PANEL;
  static const std::string PANEL_PLACE;
  static const std::string HELP_SCROLLED_TO_ITS_END;
  static const std::string HELPED_ROOM;
  static const std::string OPEN_CARDS;
  static const std::string WIDTHS_WHILE_THE_FOCUS_GOES_TO;
  static const std::string COMMAND_TOPS_AS_THE_SPEED_SHOWS;
  static const std::string COMMAND_CHOSEN_IN_THE_CARD;
  static const std::string RECORD_INPUT_TO_THE_WORKERS;
  static const int         JUST_ABOVE_THE_ALTO_HEIGHT = 870;
  static const int         NOT_FOCUSED                = -1;
  static const int         ANSWER_TIMEOUT_MILLIS      = 20000;
  static const int         TRACKPAD_REST_MILLIS       = 400;
  static const int         FTP_TIMEOUT_MILLIS         = 30000;

  const BrowserTests&  _tests;
  const Resources      _resources;
  const CommittedFiles _runs;
  const CommittedFiles _rooms;

  void testRoomPageStartsEveryAltoOfTheRoomInTheOverview(Report& report) const;

  void testRoomPageFocusesTheAltoClickedAndGoesBackToTheOverview(Report& report) const;

  void testRoomPageFocusingClickOnlyFocuses(Report& report) const;

  void testRoomPageFetchesTheTridentPacksThatAreNotBlank(Report& report) const;

  void testRoomPageShowsItsAltosWhileItFetchesTheirPROMs(Report& report) const;

  void testRoomPageForgetsThePackFilesOnceItsAltosHoldThem(Report& report) const;

  void testRoomPanelHasTheGeneralHelp(Report& report) const;

  void testRoomPageTakesFromTheBrowserOnlyWhatAnAltoTakes(Report& report) const;

  void testRoomPageStartsTheAltosWithNoOtherFileThanTheRoom(Report& report) const;

  void testRoomPageRefusesTheUDPCable(Report& report) const;

  void testRoomPageShowsTheScreensAtWholePixelsWhenThereIsRoomForLessThanATenthAboveThem(Report& report) const;

  void testRoomPageTakesAClickBeforeTheRuntimeIsReady(Report& report) const;

  void testRoomPageSaysWhichScriptMakesThePackItCannotFetch(Report& report) const;

  void testRoomPageSaysWhatIsWrongWithTheRoom(Report& report) const;

  void testRoomPanelSaysWhereThePacksAndPROMsOfTheRoomComeFrom(Report& report) const;

  void testRoomPageShowsTheBackgroundOfTheRoom(Report& report) const;

  void testRoomPageShowsNoBackgroundOfTheRunsOfARoomThatSaysNone(Report& report) const;

  void testRoomPageRunsEachAltoInAWebWorkerOfItsOwn(Report& report) const;

  void testRoomPageTypesOnTheFocusedAlto(Report& report) const;

  void testRoomPageReleasesTheKeysLetGoOutOfThePage(Report& report) const;

  void testRoomPageAsksBeforeGoingBackToTheLobby(Report& report) const;

  void testRoomPageAsksForTheOnlyAltoOfARun(Report& report) const;

  void testRoomPageReleasesTheKeysHeldWhenItAsksForTheLobby(Report& report) const;

  static double answerTo(const Room& room, const std::string& keys);

  void testRoomPageOpensTheCardOfAnAltoByItsTitle(Report& report) const;

  void testRoomPageTypesTheCommandOfACardOnItsAltoOnly(Report& report) const;

  void testRoomPageTypesTheCommandChosenInTheListOfACard(Report& report) const;

  void testRoomPageShowsOneAltoAlone(Report& report) const;

  void testRoomPageGoesAStopWithEachPinchOnTheTrackpad(Report& report) const;

  void testRoomPageMovesTheAltosWhenTheFocusChanges(Report& report) const;

  void testRoomPageKeepsTheInputOnTitlesAndCardsFromTheAlto(Report& report) const;

  void testRoomPageKeepsTheCommandsOfACardStillWhenItsSpeedShows(Report& report) const;

  void testRoomPageRunsTheAltosOnItsCableInOneWorker(Report& report) const;

  void testRoomPageStartsARunAsOneFocusedAlto(Report& report) const;

  void testRoomPageOffersTheOverviewInARoomOfTwo(Report& report) const;

  JSON shownBackgroundOf(const JSON& room, Report& report) const;

  void testRoomPageTitlesEachAltoWithTheLabelOfTheRoom(Report& report) const;

  void testRoomPageShowsTheHelpOfTheRoom(Report& report) const;

  void testRoomPanelTypesOnTheAltoOfTheStep(Report& report) const;

  void testRoomPanelShowsTheHelpOfARun(Report& report) const;

  void testRoomPanelShowsTheHelpOfARoomWithoutATextOfItsOwn(Report& report) const;

  void testRoomPanelLeavesTheRoomItsSpaceOrCoversIt(Report& report) const;

  void testRoomPageShowsTheHelpTheRoomGivesAnAlto(Report& report) const;

  bool skipsWithoutTheTwoStations(Report& report, const std::string& what) const;

  Device windowJustAboveTheAlto(int devicePixels) const;

  static bool areAtOnePointAPoint(const JSON& screens);

  static JSON openCards(const Room& room);

  static std::string withoutBackquotes(const std::string& marked);

  static JSON codesOf(const std::string& marked);

  static JSON labelsOfCommands(const JSON& commands);

  static bool isTheOnlyCard(const JSON& cards, int machine, const JSON& label, const JSON& given);

  static JSON focusOf(const Room& room);

  static JSON labelsOf(const JSON& room);

  static bool titlesAboveOrTurnedBesideTheirScreens(const JSON& shown, const JSON& labels);

  static bool hasBlackBorder(const JSON& screen);

  static JSON withHelpOnMachine(const JSON& room, size_t helped, const std::string& help);

public:
  explicit RoomChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
