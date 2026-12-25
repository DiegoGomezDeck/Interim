#include "doctest.h"

#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "acceptance/WebRooms.hpp"
#include "input/MouseButton.hpp"
#include "input/AltoKey.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const long long   TYPING_CYCLES = 40000000;
static const long long   HAND_CYCLES   = 10000000;
static const long long   ANSWER_CYCLES = 60000000;
static const ScreenPoint PANE          = { 200, 420 };
static const ScreenPoint DOIT          = { 200, 422 };
static const ScreenArea  AFTER_THE_SUM = { 84, 332, 12, 12 };
static const ScreenArea  TURTLE_PAPER  = { 200, 300, 200, 160 };

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/smalltalks.snapshot";
}

static bool isBlank(const std::string& ink) {
  return ink.find('#') == std::string::npos;
}

TEST_CASE("The room smalltalks opened from its snapshot has the three Smalltalks open: the turtle of Smalltalk-72 draws a square, and Smalltalk-80 answers the 3+4 it has selected, as the help of the snapshot says; written to build/InterimTests/smalltalks-72.png and smalltalks-80.png" * doctest::skip(!AltoIIPROMs::present() || !std::filesystem::exists(snapshotPath()) || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun  roomRun(WebRooms::room("smalltalks.json"), RoomSnapshot(snapshotPath()));
  CabledStation& smalltalk72 = roomRun.station(0);
  CabledStation& smalltalk80 = roomRun.station(2);
  CHECK(isBlank(smalltalk72.ink(TURTLE_PAPER)));
  CHECK(isBlank(smalltalk80.ink(AFTER_THE_SUM)));
  smalltalk72.type("for i to 4 (@ turn 90 go 100)");
  smalltalk80.moveMouseTo(PANE);
  roomRun.runFor(HAND_CYCLES);
  smalltalk80.press(MouseButton::YELLOW);
  roomRun.runFor(TYPING_CYCLES);
  smalltalk72.session()->input()->pacer()->keyDown(AltoKey::LF);
  smalltalk72.session()->input()->pacer()->keyUp(AltoKey::LF);
  smalltalk80.moveMouseTo(DOIT);
  roomRun.runFor(HAND_CYCLES);
  smalltalk80.release(MouseButton::YELLOW);
  roomRun.runFor(ANSWER_CYCLES);
  smalltalk72.writeScreen("smalltalks-72.png");
  smalltalk80.writeScreen("smalltalks-80.png");
  CHECK_FALSE(isBlank(smalltalk72.ink(TURTLE_PAPER)));
  CHECK_FALSE(isBlank(smalltalk80.ink(AFTER_THE_SUM)));
}

TEST_SUITE_END();
