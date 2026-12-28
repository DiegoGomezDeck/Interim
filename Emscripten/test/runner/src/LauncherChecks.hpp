#ifndef LauncherChecks_hpp
#define LauncherChecks_hpp

#include "App.hpp"
#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "CommittedFiles.hpp"
#include "JSON.hpp"
#include "Page.hpp"
#include "Report.hpp"

#include <memory>
#include <string>
#include <vector>


class LauncherChecks {
private:
  struct Thumbnails {
    JSON                     shown;
    std::vector<std::string> fetched;
    std::vector<std::string> errors;
  };

  struct RoomThumbnails {
    JSON                     shown;
    JSON                     sizes;
    std::vector<std::string> fetched;
    std::vector<std::string> errors;
  };

  struct Boxes {
    JSON                     boxes;
    bool                     laidOut;
    std::vector<std::string> errors;
  };

  static const std::vector<std::string> SITE_PAGES;
  static const std::vector<double>      DEVICE_PIXEL_RATIOS;
  static const std::string              LAUNCHER_CARDS;
  static const std::string              EXPECTED_LAUNCHER_CARDS;
  static const std::string              FILTERS;
  static const std::string              FOUND;
  static const std::string              SEARCH;
  static const std::string              ALL;
  static const std::string              LAUNCHER_ROOM_CARDS;
  static const std::string              ALTO_COUNTS;
  static const std::string              LAUNCHER_SECTION_TITLES;
  static const std::string              SHOWN_LINES_OF_THE_FIRST_CARD;
  static const std::string              SHOWN_MARKED_TEXT;
  static const std::string              EXPECTED_MARKED_TEXT;
  static const std::string              MARKED_HELP;
  static const std::string              LAUNCHER_THUMBNAILS;
  static const std::string              LAUNCHER_ROOM_THUMBNAILS;
  static const std::string              ROOM_AND_RUN_THUMBNAIL_SIZES;
  static const std::string              NO_SCREENSHOT_CARD;
  static const std::string              CARD_BOXES;
  static const std::string              GRID_OF_CARDS;
  static const std::string              PANEL_OVER_THE_SCREENSHOT;
  static const std::string              LIST_OF_ROWS;
  static const std::string              ICON_LINKS;
  static const std::string              HELP_IS_SHOWN;
  static const std::string              HELP_PANEL;
  static const std::string              ABOUT_INTERIM_IS_READY;
  static const std::string              ABOUT_INTERIM;
  static const std::string              ABOUT_IS_SHOWN;
  static const std::string              ABOUT;
  static const std::string              ICON_LINKS_OF;
  static const std::string              PIXELS_OF_ANOTHER_GRAY;
  static const std::string              COLORS_OF_A_PICTURE;
  static const std::string              SECTION_TITLE_LOOK;
  static const std::string              TEXTS_ON_THE_DESKTOP;
  static const std::string              GROUNDS_OF_THE_ICONS;
  static const std::string              BEIGE;
  static const std::string              WHITE;
  static const std::string              LIGHT_BLUE;
  static const std::string              CREDITS;
  static const std::string              ORIGINS;
  static const std::string              FOLLOW_ANOTHER_LINK_TO_THE_CREDITS;
  static const std::string              FOLDS;
  static const std::string              CREDITS_AND_HEADER_LINKS;
  static const std::string              LONG_NAME;
  static const std::string              PNG;
  static const std::string              CARD_COLORS;
  static const std::string              CARD_ICONS;
  static const std::string              CARD_ICON_DRAWINGS;
  static const std::string              CARD_BACKPORT_LABELS;
  static const JSON                     DESKTOP_CORNER;
  static const int                      SMALL_THUMBNAIL_PIXELS = 96;
  static const int                      PLAIN_GRAY             = 0x80;

  const BrowserTests&  _tests;
  const CommittedFiles _runs;
  const CommittedFiles _rooms;

  void testLauncherListsTheRuns(Report& report) const;

  void testLauncherListsTheRoomsBeforeTheRuns(Report& report) const;

  void testLauncherTitlesTheRoomsAndTheRunsWithAShortHelp(Report& report) const;
  void testLauncherPutsTheTitlesOfAWideWindowOnStripsAsWideAsTheCards(Report& report) const;

  void testLauncherSaysWhatIsWrongWithARoom(Report& report) const;

  void testLauncherShowsTheDescriptionButNotTheHelpOfARun(Report& report) const;

  void testLauncherClampsTheTitleAndDescriptionOfACardToTwoLines(Report& report) const;

  void testLauncherStartsOnTheHighlightsAndFiltersByIcon(Report& report) const;

  void testLauncherFindsATextInTheCommandsToo(Report& report) const;

  void testLauncherKeepsItsFiltersInThePhone(Report& report) const;

  void testLauncherShowsTheBackgroundColorOfARunOnItsCard(Report& report) const;

  void testLauncherShowsTheBackgroundColorOfARoomOnItsCard(Report& report) const;

  void testLauncherShowsTheNumberOfAltosOfARoomInACircle(Report& report) const;

  void testLauncherShowsWhatADemoHasAsIconsOnItsCard(Report& report) const;

  void testLauncherLabelsTheBackports(Report& report) const;

  void testLauncherSaysWhatIsWrongWithAFeatured(Report& report) const;

  void testLauncherLeavesOutTheRunsOnTheUDPCable(Report& report) const;

  void testLauncherShowsTheScreenshotOfARun(Report& report) const;

  void testLauncherShowsOnARoomTheScreenshotOfItsFirstAlto(Report& report) const;

  void testLauncherShowsOnARoomTheScreenshotTheRoomSays(Report& report) const;

  void testLauncherShowsTheRunsAsAGridOfCards(Report& report) const;

  void testLauncherShowsTheCommandsOfARunInMonospace(Report& report) const;

  void testAppShowsTheCommandsOfTheRunInMonospace(Report& report) const;

  static JSON folds(bool creditsShown, bool originsShown);

  void testLauncherFoldsTheCreditsAndTheOrigins(Report& report) const;

  void testLauncherUnfoldsTheCreditsItIsLinkedTo(Report& report) const;

  void testLauncherShowsTheCredits(Report& report) const;

  void testLauncherShowsWhereEachPackAndPROMComesFrom(Report& report) const;

  void testLauncherShowsTheCreditsOnAPhone(Report& report) const;

  void testLauncherShowsTheGeneralHelp(Report& report) const;

  void testLauncherTellsWhatInterimIsFromItsIcon(Report& report) const;

  void testTheDoorsOfTheTextAboutInterimLeadToTheMuseumTheHelpAndTheCredits(Report& report) const;

  void testLauncherTellsWhatTheAltoWas(Report& report) const;

  void testLauncherOpensAFileFromTheComputer(Report& report) const;

  void testAltoPageGoesToTheRunInTheRoomPage(Report& report) const;

  void testAppLinksToTheLauncher(Report& report) const;

  void testEveryPageLinksTheInterimIcons(Report& report) const;

  void testTheIconHasNoLightBlue(Report& report) const;

  void testTheSplashHasTheBeigeOfTheAlto(Report& report) const;

  void testLauncherShowsTheBeigeOfTheAlto(Report& report) const;

  void testAppShowsPlainGrayAroundTheAltoScreen(Report& report) const;

  void testEveryPageKeepsItsTextsOffTheDesktop(Report& report) const;

  std::unique_ptr<Page> openLauncher(const App::Routes& routes, const Device& device = Device::window(1280, 720)) const;

  std::unique_ptr<Page> openLauncherWithRuns(const std::vector<std::pair<std::string, JSON>>& runs, const Device& device = Device::window(1280, 720)) const;

  JSON launcherTitlesWith(const App::Routes& routes, std::vector<std::string>& errors) const;

  Thumbnails launcherThumbnails(const std::vector<JSON>& runs, const App::Routes& routes) const;

  RoomThumbnails launcherRoomThumbnails(const std::vector<JSON>& runs, const std::vector<std::pair<std::string, JSON>>& rooms, const App::Routes& routes) const;

  static std::pair<std::string, JSON> roomOf(const std::string& file, const std::vector<JSON>& runs);

  static std::pair<std::string, JSON> roomShownBy(const std::string& file, const std::string& screenshot, const std::vector<JSON>& runs);

  static std::vector<std::string> screenshotsAskedFor(const Page& page);

  Boxes launcherBoxesAt(int width, const App::Routes& routes, const std::string& layout) const;

  JSON servedIcon(Page& page, const std::string& url) const;

  static void showAll(const Page& page);

  std::unique_ptr<Page> openLauncherWithAMailRoomAndTwoRuns(const Device& device = Device::window(1280, 720)) const;

  std::unique_ptr<Page> openLauncherWithARun(const Device& device = Device::window(1280, 720)) const;

  static bool saysWhatItGaveInATabOfItsOwn(const JSON& credit);

  static JSON launcherNames(const Page& page);

  static JSON namesAndFilters(const Page& page);

  static std::vector<CommittedFiles::File> webRunsOf(const std::vector<CommittedFiles::File>& runs);

  static std::string iconSizes(const std::string& bytes);

  static std::shared_ptr<Route> servedJSON(const std::string& json);

  static std::shared_ptr<Route> servedPNG();

  static JSON colorsOfTheEdgesBeside(const JSON& title, const Page& page, int width);

  static void checkNoPageErrors(Report& report, const std::vector<std::string>& errors);

public:
  explicit LauncherChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif
