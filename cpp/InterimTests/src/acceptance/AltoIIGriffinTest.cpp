#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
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
#include "input/MouseButton.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK    = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("griffin.dsk");
static const long long   BOOT_CYCLES     = 60000000;
static const long long   START_CYCLES    = 190000000;
static const long long   CLICK_CYCLES    = 3000000;
static const long long   MENU_CYCLES     = 60000000;
static const long long   STAR_CYCLES     = 300000000;
static const long long   REDRAW_CYCLES   = 400000000;
static const long long   CAT_CYCLES      = 900000000;
static const long long   PENGUIN_CYCLES  = 1500000000;
static const ScreenPoint EDIT            = { 110, 32 };
static const ScreenPoint CLOSE           = { 153, 501 };
static const ScreenPoint OBJECTS         = { 150, 32 };
static const ScreenPoint DELETE          = { 114, 601 };
static const ScreenPoint FILES           = { 227, 32 };
static const ScreenPoint CAT             = { 134, 204 };
static const ScreenPoint ROCKHOPPER      = { 134, 268 };
static const ScreenPoint RESTORE         = { 134, 92 };
static const ScreenArea  TIP_OF_THE_STAR = { 325, 210, 20, 30 };
static const ScreenArea  STAR_MIDDLE     = { 320, 265, 30, 30 };
static const ScreenArea  BODY_OF_THE_CAT = { 250, 350, 100, 100 };
static const ScreenArea  PENGUIN_BACK    = { 340, 250, 30, 30 };

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/griffin-three-altos.snapshot";
}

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

static void drawTheStar(CabledRoomRun* roomRun) {
  choose(roomRun, EDIT);
  for (const ScreenPoint& point : { ScreenPoint{ 330, 160 }, ScreenPoint{ 401, 377 }, ScreenPoint{ 216, 243 }, ScreenPoint{ 444, 243 }, ScreenPoint{ 259, 377 } }) {
    click(roomRun, MouseButton::YELLOW, point);
  }
  roomRun->runFor(MENU_CYCLES);
  choose(roomRun, CLOSE);
  roomRun->runFor(STAR_CYCLES);
}

static bool isAll(char dot, const std::string& ink) {
  return ink.find_first_not_of(dot) == std::string::npos;
}

TEST_CASE("Griffin, in the run griffin.json, joins five points into a star filled at its tips and hollow in the middle, and deletes it, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = griffin();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  start(&roomRun, room);
  drawTheStar(&roomRun);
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

TEST_CASE("Griffin, in the run griffin.json, restores the rockhopper penguin that was drawn with it at PARC, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = griffin();
  CabledRoomRun roomRun(room);
  start(&roomRun, room);
  choose(&roomRun, FILES);
  choose(&roomRun, ROCKHOPPER);
  choose(&roomRun, RESTORE);
  roomRun.runFor(PENGUIN_CYCLES);
  roomRun.station(0).writeScreen("griffin-rockhopper.png");
  CHECK(isAll('#', roomRun.station(0).ink(PENGUIN_BACK)));
}

TEST_CASE("The run griffin opened from its snapshot has the three Altos of AltoCover drawn, and Griffin draws a star on top of them and deletes it, as the help of the snapshot says; written to build/InterimTests/griffin-snapshot.png" * doctest::skip(!AltoIIPROMs::present() || !std::filesystem::exists(snapshotPath()) || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun     roomRun(griffin(), RoomSnapshot(snapshotPath()));
  CabledStation&    alto      = roomRun.station(0);
  const std::string altoCover = alto.ink(TIP_OF_THE_STAR);
  drawTheStar(&roomRun);
  alto.writeScreen("griffin-snapshot.png");
  CHECK(alto.ink(TIP_OF_THE_STAR) != altoCover);
  CHECK(isAll('.', alto.ink(STAR_MIDDLE)));
  choose(&roomRun, OBJECTS);
  choose(&roomRun, DELETE);
  roomRun.runFor(REDRAW_CYCLES);
  CHECK(alto.ink(TIP_OF_THE_STAR) == altoCover);
}

TEST_SUITE_END();
