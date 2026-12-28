#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/MouseButton.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <algorithm>
#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const long long   BOOT_CYCLES          = 60000000;
static const long long   OPENING_CYCLES       = 200000000;
static const long long   HAND_CYCLES          = 20000000;
static const long long   PRESS_CYCLES         = 40000000;
static const long long   SELECTING_CYCLES     = 70000000;
static const long long   WAKE_CYCLES          = 120000000;
static const long long   DOIT_CYCLES          = 200000000;
static const long long   ARTICLE_CYCLES       = 400000000;
static const ScreenPoint TEXT                 = { 300, 240 };
static const ScreenPoint CLEARSCREEN          = { 33, 105 };
static const ScreenPoint CLEARSCREEN_END      = { 86, 105 };
static const ScreenPoint BROKEN_DO_IT         = { 397, 216 };
static const ScreenPoint DO_IT_BELOW_UNDO     = { 300, 296 };
static const ScreenPoint NOTES                = { 500, 50 };
static const ScreenPoint LETTER               = { 208, 730 };
static const ScreenPoint WHITE_OF_THE_LETTER  = { 208, 745 };
static const ScreenArea  FIRST_LINES          = { 30, 40, 100, 40 };
static const ScreenArea  ANSWER               = { 156, 35, 6, 10 };
static const ScreenArea  UNDER_THE_CHEQUE     = { 170, 560, 100, 50 };
static const ScreenArea  TURTLE_PAPER         = { 160, 350, 280, 200 };
static const ScreenArea  ARTICLE_HEADING      = { 330, 160, 230, 40 };
static const ScreenArea  AM_OF_THE_NOTES      = { 438, 112, 24, 16 };

static const std::string SEVEN =
  ".#####"
  "######"
  "...##."
  "...##."
  "..##.."
  "..##.."
  ".##..."
  ".##..."
  "##...."
  "##....";

static Room smalltalk74() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("smalltalk-74.json", runs.text("smalltalk-74.json")));
}

static bool withoutPack() {
  return !AltoIIPROMs::present() || !std::filesystem::exists(InterimResources::folder() + "/restricted/disks/diablo/repaired/st76boot.dsk");
}

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/smalltalk-74-repaired.snapshot";
}

static bool withoutSnapshot() {
  return !AltoIIPROMs::present() || !std::filesystem::exists(snapshotPath());
}

static long dots(CabledStation* alto, const ScreenArea& area) {
  const std::string ink = alto->ink(area);
  return std::count(ink.begin(), ink.end(), '#');
}

static void type(CabledRoomRun* roomRun, const std::string& label) {
  roomRun->station(0).type(WebRooms::typedBy(smalltalk74().machine(0), label));
  roomRun->runUntilTyped(0);
}

static void drag(CabledRoomRun* roomRun, MouseButton button, const ScreenPoint& from, const ScreenPoint& to, long long cycles) {
  CabledStation& alto = roomRun->station(0);
  alto.moveMouseTo(from);
  roomRun->runFor(HAND_CYCLES);
  alto.press(button);
  roomRun->runFor(PRESS_CYCLES);
  alto.moveMouseTo(to);
  roomRun->runFor(HAND_CYCLES);
  alto.release(button);
  roomRun->runFor(cycles);
}

static void click(CabledRoomRun* roomRun, const ScreenPoint& point) {
  drag(roomRun, MouseButton::RED, point, point, WAKE_CYCLES);
}

static void writeAndSelect(CabledRoomRun* roomRun, const std::string& label) {
  type(roomRun, label);
  roomRun->runFor(SELECTING_CYCLES);
  roomRun->station(0).session()->input()->pacer()->keyDown(AltoKey::ESC);
  roomRun->station(0).session()->input()->pacer()->keyUp(AltoKey::ESC);
  roomRun->runFor(SELECTING_CYCLES);
}

static void repairTheMenu(CabledRoomRun* roomRun) {
  click(roomRun, TEXT);
  drag(roomRun, MouseButton::RED, CLEARSCREEN, CLEARSCREEN_END, SELECTING_CYCLES);
  writeAndSelect(roomRun, "Repair the menu");
  drag(roomRun, MouseButton::YELLOW, TEXT, BROKEN_DO_IT, DOIT_CYCLES);
}

static void doIt(CabledRoomRun* roomRun, const std::string& label, const ScreenPoint& doIt, long long cycles) {
  writeAndSelect(roomRun, label);
  drag(roomRun, MouseButton::YELLOW, TEXT, doIt, cycles);
}

static void checkThatTheTurtleDraws(CabledRoomRun* roomRun, const ScreenPoint& doItInTheMenu) {
  CabledStation& alto   = roomRun->station(0);
  const long     before = dots(&alto, TURTLE_PAPER);
  doIt(roomRun, "Draw with the turtle", doItInTheMenu, DOIT_CYCLES);
  CHECK(dots(&alto, TURTLE_PAPER) > before + 2000);
}

static void checkThatTheArticleShows(CabledRoomRun* roomRun) {
  CabledStation& alto = roomRun->station(0);
  doIt(roomRun, "Show the screen of the article", TEXT, ARTICLE_CYCLES);
  CHECK(dots(&alto, FIRST_LINES) == 0);
  CHECK(dots(&alto, ARTICLE_HEADING) > 0);
  CHECK(dots(&alto, UNDER_THE_CHEQUE) > 0);
}

TEST_CASE("Smalltalk-74, in the run smalltalk-74.json, repairs its menu as Dan Ingalls did, adds, draws with a turtle and shows the screen of the article of Scientific American, as its help says; written to build/InterimTests/smalltalk-74.png and smalltalk-74-article.png" * doctest::skip(withoutPack() || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun  roomRun(smalltalk74());
  CabledStation& alto = roomRun.station(0);
  roomRun.runFor(BOOT_CYCLES);
  type(&roomRun, "Start Smalltalk-74");
  roomRun.runFor(OPENING_CYCLES);
  alto.writeScreen("smalltalk-74.png");
  repairTheMenu(&roomRun);
  doIt(&roomRun, "Add 3 and 4", DO_IT_BELOW_UNDO, DOIT_CYCLES);
  CHECK(alto.ink(ANSWER) == SEVEN);
  checkThatTheTurtleDraws(&roomRun, TEXT);
  checkThatTheArticleShows(&roomRun);
  alto.writeScreen("smalltalk-74-article.png");
}

TEST_CASE("The run smalltalk-74 opened from its snapshot has its menu repaired: do it, in the YELLOW menu, makes the turtle draw" * doctest::skip(withoutSnapshot())) {
  CabledRoomRun roomRun(smalltalk74(), RoomSnapshot(snapshotPath()));
  roomRun.station(0).moveMouseTo(TEXT);
  roomRun.runFor(HAND_CYCLES);
  checkThatTheTurtleDraws(&roomRun, DO_IT_BELOW_UNDO);
}

TEST_CASE("The run smalltalk-74 opened from its snapshot shows the screen of the article after the spiral, the order that its help asks for" * doctest::skip(withoutSnapshot() || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun roomRun(smalltalk74(), RoomSnapshot(snapshotPath()));
  roomRun.station(0).moveMouseTo(TEXT);
  roomRun.runFor(HAND_CYCLES);
  checkThatTheTurtleDraws(&roomRun, DO_IT_BELOW_UNDO);
  checkThatTheArticleShows(&roomRun);
}

TEST_CASE("In the run smalltalk-74 a dot added to the big A, the font editor, shows in the A of the notes, as every window uses that font" * doctest::skip(withoutSnapshot() || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun  roomRun(smalltalk74(), RoomSnapshot(snapshotPath()));
  CabledStation& alto = roomRun.station(0);
  click(&roomRun, NOTES);
  const long before = dots(&alto, AM_OF_THE_NOTES);
  click(&roomRun, LETTER);
  click(&roomRun, WHITE_OF_THE_LETTER);
  click(&roomRun, NOTES);
  CHECK(dots(&alto, AM_OF_THE_NOTES) == before + 1);
}

TEST_SUITE_END();
