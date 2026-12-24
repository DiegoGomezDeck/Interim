#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/CommittedRuns.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "acceptance/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/MouseButton.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK    = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("griffin.dsk");
static const long long   BOOT_CYCLES     = 60000000;
static const long long   START_CYCLES    = 190000000;
static const long long   CLICK_CYCLES    = 3000000;
static const long long   MENU_CYCLES     = 25000000;
static const long long   STAR_CYCLES     = 200000000;
static const long long   CAT_CYCLES      = 900000000;
static const ScreenPoint EDIT            = { 110, 32 };
static const ScreenPoint CLOSE           = { 153, 501 };
static const ScreenPoint OBJECTS         = { 150, 32 };
static const ScreenPoint DELETE          = { 114, 601 };
static const ScreenPoint FILES           = { 227, 32 };
static const ScreenPoint CAT             = { 134, 204 };
static const ScreenPoint RESTORE         = { 134, 92 };
static const ScreenArea  TIP_OF_THE_STAR = { 325, 210, 20, 30 };
static const ScreenArea  STAR_MIDDLE     = { 320, 265, 30, 30 };
static const ScreenArea  BODY_OF_THE_CAT = { 250, 350, 100, 100 };

static Room griffin() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("griffin.json", runs.text("griffin.json")));
}

static void click(CabledRoomRun* roomRun, MouseButton button, const ScreenPoint& point) {
  CabledStation& alto = roomRun->station(0);
  alto.moveMouseTo(point);
  roomRun->runFor(CLICK_CYCLES);
  alto.press(button);
  roomRun->runFor(CLICK_CYCLES);
  alto.release(button);
  roomRun->runFor(CLICK_CYCLES);
}

static void choose(CabledRoomRun* roomRun, const ScreenPoint& entry) {
  click(roomRun, MouseButton::RED, entry);
  roomRun->runFor(MENU_CYCLES);
}

static void start(CabledRoomRun* roomRun, const Room& room) {
  roomRun->runFor(BOOT_CYCLES);
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), "Griffin"));
  roomRun->runFor(START_CYCLES);
}

static bool isAll(char dot, const std::string& ink) {
  return ink.find_first_not_of(dot) == std::string::npos;
}

TEST_CASE("Griffin, in the run griffin.json, joins five points into a star filled at its tips and hollow in the middle, and deletes it, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = griffin();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  start(&roomRun, room);
  choose(&roomRun, EDIT);
  for (const ScreenPoint& point : { ScreenPoint{ 330, 160 }, ScreenPoint{ 401, 377 }, ScreenPoint{ 216, 243 }, ScreenPoint{ 444, 243 }, ScreenPoint{ 259, 377 } }) {
    click(&roomRun, MouseButton::YELLOW, point);
  }
  roomRun.runFor(MENU_CYCLES);
  choose(&roomRun, CLOSE);
  roomRun.runFor(STAR_CYCLES);
  alto.writeScreen("griffin-star.png");
  CHECK_FALSE(isAll('.', alto.ink(TIP_OF_THE_STAR)));
  CHECK(isAll('.', alto.ink(STAR_MIDDLE)));
  choose(&roomRun, OBJECTS);
  choose(&roomRun, DELETE);
  alto.writeScreen("griffin-deleted.png");
  CHECK(isAll('.', alto.ink(TIP_OF_THE_STAR)));
}

TEST_CASE("Griffin, in the run griffin.json, restores the picture of the cat, chosen in Files before Restore, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = griffin();
  CabledRoomRun roomRun(room);
  start(&roomRun, room);
  choose(&roomRun, FILES);
  choose(&roomRun, CAT);
  choose(&roomRun, RESTORE);
  roomRun.runFor(CAT_CYCLES);
  roomRun.station(0).writeScreen("griffin-cat.png");
  CHECK(isAll('#', roomRun.station(0).ink(BODY_OF_THE_CAT)));
}

TEST_SUITE_END();
