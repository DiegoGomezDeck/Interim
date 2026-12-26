#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/MouseButton.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK     = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("laurel-jam.dsk");
static const long long   BOOT_CYCLES      = 60000000;
static const long long   LAUREL_CYCLES    = 500000000;
static const long long   PRESS_CYCLES     = 6000000;
static const long long   DISPLAY_CYCLES   = 40000000;
static const long long   JAM_CYCLES       = 200000000;
static const long long   DRAWING_CYCLES   = 200000000;
static const long long   SMALL_CYCLES     = 80000000;
static const int         APPROACHES       = 3;
static const ScreenPoint DISPLAY          = { 85, 249 };
static const ScreenPoint RUN              = { 411, 513 };
static const ScreenPoint START_OF_PICTURE = { 66, 346 };
static const ScreenPoint END_OF_PICTURE   = { 98, 430 };
static const ScreenArea  SECOND_ROW       = { 100, 616, 17, 5 };
static const ScreenArea  ROW_OF_OTHERS    = { 79, 667, 16, 6 };
static const ScreenArea  MESSAGE_LINE     = { 64, 736, 200, 24 };
static const std::string TWO_ASTERISKS    = "..#...........#.."
                                            "#.#.#.......#.#.#"
                                            ".###.........###."
                                            "#.#.#.......#.#.#"
                                            "..#...........#..";
static const std::string TWO_LETTERS_O    = ".###........###."
                                            "#...#......#...#"
                                            "#...#......#...#"
                                            "#...#......#...#"
                                            "#...#......#...#"
                                            ".###........###.";

static Room laurelJaM() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("laurel-jam.json", runs.text("laurel-jam.json")));
}

static void command(CabledRoomRun* roomRun, const Room& room, const std::string& label, long long cycles) {
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), label));
  roomRun->runFor(cycles);
}

static void pointAt(CabledRoomRun* roomRun, const ScreenPoint& point) {
  for (int approach = 0; approach < APPROACHES; approach++) {
    roomRun->station(0).moveMouseTo(point);
    roomRun->runFor(PRESS_CYCLES);
  }
}

static void click(CabledRoomRun* roomRun, const ScreenPoint& point, MouseButton button, long long cycles) {
  CabledStation& alto = roomRun->station(0);
  pointAt(roomRun, point);
  alto.press(button);
  roomRun->runFor(PRESS_CYCLES);
  alto.release(button);
  roomRun->runFor(cycles);
}

static void giveThePictureToJaM(CabledRoomRun* roomRun) {
  InputPacer* pacer = roomRun->station(0).session()->input()->pacer();
  pacer->keyDown(AltoKey::SHIFT_LEFT);
  click(roomRun, START_OF_PICTURE, MouseButton::RED, PRESS_CYCLES);
  click(roomRun, END_OF_PICTURE, MouseButton::BLUE, PRESS_CYCLES);
  pacer->keyUp(AltoKey::SHIFT_LEFT);
  roomRun->runFor(DRAWING_CYCLES);
}

TEST_CASE("JaM, run inside Laurel 6 by the commands of laurel-jam.json, draws the tree that a letter describes when the letter is given to it with Shift and the mouse, and another made of letters o, and leaves without a complaint, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = laurelJaM();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  roomRun.runFor(BOOT_CYCLES);
  command(&roomRun, room, "Open Laurel", LAUREL_CYCLES);
  click(&roomRun, DISPLAY, MouseButton::RED, DISPLAY_CYCLES);
  click(&roomRun, RUN, MouseButton::RED, PRESS_CYCLES);
  command(&roomRun, room, "Run JaM", JAM_CYCLES);
  giveThePictureToJaM(&roomRun);
  alto.writeScreen("laurel-jam-tree.png");
  CHECK(alto.ink(SECOND_ROW) == TWO_ASTERISKS);
  command(&roomRun, room, "Draw a small tree", SMALL_CYCLES);
  command(&roomRun, room, "Change the star", SMALL_CYCLES);
  command(&roomRun, room, "Draw a small tree", SMALL_CYCLES);
  alto.writeScreen("laurel-jam-other-stars.png");
  CHECK(alto.ink(ROW_OF_OTHERS) == TWO_LETTERS_O);
  command(&roomRun, room, "Leave JaM", SMALL_CYCLES);
  alto.writeScreen("laurel-jam-left.png");
  CHECK(alto.ink(MESSAGE_LINE).find('#') == std::string::npos);
}

TEST_SUITE_END();
