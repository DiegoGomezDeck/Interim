#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/CommittedRuns.hpp"
#include "acceptance/LaurelUser.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "acceptance/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"

#include <algorithm>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK     = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("laurel-programs.dsk");
static const long long   BOOT_CYCLES      = 60000000;
static const long long   LAUREL_CYCLES    = 500000000;
static const long long   MOVE_CYCLES      = 6000000;
static const long long   PROMPT_CYCLES    = 10000000;
static const long long   PROGRAM_CYCLES   = 200000000;
static const long long   LINE_CYCLES      = 40000000;
static const long long   CURVE_CYCLES     = 80000000;
static const long long   FIGURE_CYCLES    = 170000000;
static const ScreenPoint RUN              = { 411, 512 };
static const ScreenPoint OUTSIDE          = { 580, 780 };
static const int         STAR_SIZE        = 5;
static const ScreenArea  STAR_AT_0        = { 215, 556, STAR_SIZE, STAR_SIZE };
static const ScreenArea  STAR_AT_90       = { 340, 592, STAR_SIZE, STAR_SIZE };
static const ScreenArea  STAR_AT_270      = { 90, 664, STAR_SIZE, STAR_SIZE };
static const int         FIGURE_SIZE      = 480;
static const ScreenArea  FIGURE           = { 64, 124, FIGURE_SIZE, FIGURE_SIZE };
static const ScreenArea  MARGIN           = { 10, 300, 40, 40 };
static const int         DOTS_BEING_DRAWN = 16;

static Room roomOf(const std::string& file) {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read(file, runs.text(file)));
}

static void command(CabledRoomRun* roomRun, const Room& room, const std::string& label, long long cycles) {
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), label));
  roomRun->runFor(cycles);
}

static void press(CabledRoomRun* roomRun, const std::string& key, long long cycles) {
  roomRun->station(0).type(key);
  roomRun->runFor(cycles);
}

static void open(CabledRoomRun* roomRun, const Room& room, const std::string& program) {
  roomRun->runFor(BOOT_CYCLES);
  command(roomRun, room, "Open Laurel", LAUREL_CYCLES);
  roomRun->station(0).moveMouseTo(RUN);
  roomRun->runFor(MOVE_CYCLES);
  LaurelUser(roomRun, &roomRun->station(0)).invoke(RUN.x, RUN.y);
  roomRun->runFor(PROMPT_CYCLES);
  command(roomRun, room, program, PROGRAM_CYCLES);
}

static bool isAll(char dot, const std::string& ink) {
  return ink.find_first_not_of(dot) == std::string::npos;
}

static int dotsUnlikeTheirMirrorImage(const std::string& figure) {
  int unlike = 0;
  for (int y = 0; y < FIGURE_SIZE; y++) {
    for (int x = 0; x < FIGURE_SIZE / 2; x++) {
      const size_t row = (size_t) (y * FIGURE_SIZE);
      unlike += figure[row + (size_t) x] == figure[row + (size_t) (FIGURE_SIZE - 1 - x)] ? 0 : 1;
    }
  }
  return unlike;
}

TEST_CASE("BASIC, opened in Laurel by the commands of basic.json, draws a sine with asterisks: the one of 90 degrees as far to the right of the first as the one of 270 is to the left" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = roomOf("basic.json");
  CabledRoomRun roomRun(room);
  open(&roomRun, room, "Open BASIC");
  command(&roomRun, room, "Angles in degrees", LINE_CYCLES);
  command(&roomRun, room, "Line 10", LINE_CYCLES);
  command(&roomRun, room, "Line 20", LINE_CYCLES);
  command(&roomRun, room, "Line 30", LINE_CYCLES);
  command(&roomRun, room, "Run the program", CURVE_CYCLES);
  roomRun.station(0).writeScreen("laurel-basic.png");
  const std::string star = roomRun.station(0).ink(STAR_AT_0);
  CHECK_FALSE(isAll('.', star));
  CHECK(roomRun.station(0).ink(STAR_AT_90) == star);
  CHECK(roomRun.station(0).ink(STAR_AT_270) == star);
}

TEST_CASE("Kal, opened in Laurel by the commands of kal.json, draws in black and white a figure equal to its mirror image, another one for other numbers, and gives Laurel its white screen back when it is left" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = roomOf("kal.json");
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  open(&roomRun, room, "Open Kal");
  alto.moveMouseTo(OUTSIDE);
  press(&roomRun, " ", PROMPT_CYCLES);
  command(&roomRun, room, "Draw a star", FIGURE_CYCLES);
  alto.writeScreen("laurel-kal.png");
  const std::string star = alto.ink(FIGURE);
  CHECK(std::count(star.begin(), star.end(), '.') > FIGURE_SIZE);
  CHECK(dotsUnlikeTheirMirrorImage(star) < DOTS_BEING_DRAWN);
  CHECK(isAll('#', alto.ink(MARGIN)));
  press(&roomRun, " ", PROMPT_CYCLES);
  command(&roomRun, room, "Draw moving lines", FIGURE_CYCLES);
  const std::string lines = alto.ink(FIGURE);
  CHECK(lines != star);
  CHECK(dotsUnlikeTheirMirrorImage(lines) < DOTS_BEING_DRAWN);
  command(&roomRun, room, "Leave Kal", PROMPT_CYCLES);
  press(&roomRun, "n", LINE_CYCLES);
  CHECK(isAll('.', alto.ink(MARGIN)));
}

TEST_SUITE_END();
