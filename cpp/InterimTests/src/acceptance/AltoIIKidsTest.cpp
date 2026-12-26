#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/UprightSheet.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "session/PrintTray.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool      SKIPPED          = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("kids.dsk") || !LongAcceptanceTests::requested();
static const long long BOOT_CYCLES      = 90000000;
static const long long START_CYCLES     = 90000000;
static const long long ANSWER_CYCLES    = 15000000;
static const long long MAKE_CYCLES      = 250000000;
static const long long LEAVE_CYCLES     = 150000000;
static const long long PRINT_CYCLES     = 400000000;
static const int       BREAK_PAGE       = 1;
static const int       ACROSS_THE_MAZE  = 1500;
static const int       FEWEST_WALLS     = 5;
static const int       LINES_OF_LETTERS = 15;
static const int       LINES_OF_WORDS   = 9;
static const int       PAGES_OF_SUMS    = 3;

static Room kids() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("kids.json", runs.text("kids.json")));
}

static void typeAndWait(CabledRoomRun* roomRun, const std::string& text, long long cycles) {
  roomRun->station(0).type(text);
  roomRun->runFor(cycles);
}

static void runCommand(CabledRoomRun* roomRun, const Room& room, const std::string& label, long long cycles) {
  typeAndWait(roomRun, WebRooms::typedBy(room.machine(0), label), cycles);
}

TEST_CASE("The run kids.json makes a maze of 30 rows and 24 columns and its way out, and prints both on the Dover, as its help says; written to build/InterimTests/kids-maze-screen.png, kids-maze.png and kids-maze-solution.png" * doctest::skip(SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room       room = kids();
  CabledRoomRun    roomRun(room);
  const PrintTray& tray = roomRun.station(0).session()->printTray();
  roomRun.runFor(BOOT_CYCLES);
  runCommand(&roomRun, room, "Make a maze", START_CYCLES);
  typeAndWait(&roomRun, "y", ANSWER_CYCLES);
  typeAndWait(&roomRun, "y", ANSWER_CYCLES);
  typeAndWait(&roomRun, "1\r", ANSWER_CYCLES);
  typeAndWait(&roomRun, "30\r", ANSWER_CYCLES);
  typeAndWait(&roomRun, "24\r", ANSWER_CYCLES);
  typeAndWait(&roomRun, "1\r", ANSWER_CYCLES);
  typeAndWait(&roomRun, "n", MAKE_CYCLES);
  roomRun.station(0).writeScreen("kids-maze-screen.png");
  typeAndWait(&roomRun, "0\r", LEAVE_CYCLES);
  runCommand(&roomRun, room, "Print the maze", PRINT_CYCLES);
  REQUIRE(tray.pages() == 1 + BREAK_PAGE);
  const UprightSheet maze(tray.page(0));
  maze.writeTo("kids-maze.png");
  CHECK(maze.barsAcross(ACROSS_THE_MAZE) > FEWEST_WALLS);
  runCommand(&roomRun, room, "Print the way out", PRINT_CYCLES);
  REQUIRE(tray.pages() == 2 * (1 + BREAK_PAGE));
  UprightSheet(tray.page(1 + BREAK_PAGE)).writeTo("kids-maze-solution.png");
}

TEST_CASE("The run kids.json hides the animals of Zoo.words in a square of letters and prints it on the Dover with its list, as its help says; written to build/InterimTests/kids-puzzle-screen.png and kids-puzzle.png" * doctest::skip(SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room       room = kids();
  CabledRoomRun    roomRun(room);
  const PrintTray& tray = roomRun.station(0).session()->printTray();
  roomRun.runFor(BOOT_CYCLES);
  runCommand(&roomRun, room, "Make a word search", START_CYCLES);
  typeAndWait(&roomRun, "n", ANSWER_CYCLES);
  runCommand(&roomRun, room, "The list of animals", ANSWER_CYCLES);
  typeAndWait(&roomRun, "1\r", MAKE_CYCLES);
  roomRun.station(0).writeScreen("kids-puzzle-screen.png");
  typeAndWait(&roomRun, "\r", LEAVE_CYCLES);
  runCommand(&roomRun, room, "Print the word search", PRINT_CYCLES);
  REQUIRE(tray.pages() == 1 + BREAK_PAGE);
  const UprightSheet puzzle(tray.page(0));
  puzzle.writeTo("kids-puzzle.png");
  CHECK(puzzle.linesOfText() == LINES_OF_LETTERS + LINES_OF_WORDS);
}

TEST_CASE("The run kids.json makes three pages of sums and their answers and prints them on the Dover, as its help says; written to build/InterimTests/kids-sums-screen.png, kids-sums.png and kids-answers.png" * doctest::skip(SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room       room = kids();
  CabledRoomRun    roomRun(room);
  const PrintTray& tray = roomRun.station(0).session()->printTray();
  roomRun.runFor(BOOT_CYCLES);
  runCommand(&roomRun, room, "Make sums", START_CYCLES);
  typeAndWait(&roomRun, "1\r", ANSWER_CYCLES);
  typeAndWait(&roomRun, "10", ANSWER_CYCLES);
  roomRun.station(0).writeScreen("kids-sums-screen.png");
  typeAndWait(&roomRun, "\r", MAKE_CYCLES);
  runCommand(&roomRun, room, "Print the sums", PRINT_CYCLES);
  REQUIRE(tray.pages() == PAGES_OF_SUMS + BREAK_PAGE);
  UprightSheet(tray.page(PAGES_OF_SUMS - 1)).writeTo("kids-sums.png");
  runCommand(&roomRun, room, "Print the answers", PRINT_CYCLES);
  REQUIRE(tray.pages() == 2 * (PAGES_OF_SUMS + BREAK_PAGE));
  UprightSheet(tray.page(2 * PAGES_OF_SUMS + BREAK_PAGE - 1)).writeTo("kids-answers.png");
}

TEST_SUITE_END();
