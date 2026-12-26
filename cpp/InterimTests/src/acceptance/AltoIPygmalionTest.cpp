#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/PackFileWords.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/MouseButton.hpp"
#include "screen/ALFont.hpp"
#include "screen/ScreenImages.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK        = !AltoIPROMs::present() || !AltoIIDisks::goodDiabloPresent("pygmalion.dsk");
static const long long   BOOT_CYCLES         = 60000000;
static const long long   ANSWER_CYCLES       = 100000000;
static const long long   DEFINITIONS_CYCLES  = 700000000;
static const long long   PYGMALION_CYCLES    = 3500000000;
static const long long   MOVE_CYCLES         = 10000000;
static const long long   CLICK_CYCLES        = 5000000;
static const long long   ICON_CYCLES         = 60000000;
static const long long   FACTORIAL_CYCLES    = 2800000000;
static const long long   PLACE_CYCLES        = 300000000;
static const long long   DOUBLE_CYCLES       = 500000000;
static const ScreenPoint CREATE              = { 106, 27 };
static const ScreenPoint SHOW                = { 337, 27 };
static const ScreenPoint NAME                = { 383, 27 };
static const ScreenPoint BODY                = { 62, 41 };
static const ScreenPoint PLUS                = { 153, 41 };
static const ScreenPoint EVAL                = { 505, 41 };
static const ScreenPoint REMEMBER            = { 350, 55 };
static const ScreenPoint CONSTANT            = { 70, 69 };
static const ScreenPoint CORNER              = { 68, 108 };
static const ScreenPoint OTHER_CORNER        = { 112, 136 };
static const ScreenPoint ICON                = { 90, 125 };
static const ScreenPoint FREE_PLACE          = { 200, 200 };
static const ScreenPoint PLACE_OF_SUM        = { 290, 120 };
static const ScreenPoint FIRST_BOX           = { 330, 150 };
static const ScreenPoint SECOND_BOX          = { 425, 150 };
static const ScreenPoint EDGE_OF_SUM         = { 380, 185 };
static const ScreenPoint RESULT_OF_FACTORIAL = { 72, 114 };
static const ScreenPoint RESULT_OF_DOUBLE    = { 84, 122 };

static std::string snapshotPath(const std::string& name) {
  return InterimResources::folder() + "/restricted/snapshots/" + name;
}

static bool cannotOpen(const std::string& name) {
  return !AltoIPROMs::present() || !std::filesystem::exists(snapshotPath(name)) || !LongAcceptanceTests::requested();
}

static Room pygmalion() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("pygmalion.json", runs.text("pygmalion.json")));
}

static void typeText(CabledRoomRun* roomRun, const std::string& text, long long cycles) {
  roomRun->station(0).type(text);
  roomRun->runUntilTyped(0);
  roomRun->runFor(cycles);
}

static void type(CabledRoomRun* roomRun, const std::string& label, long long cycles) {
  typeText(roomRun, WebRooms::typedBy(pygmalion().machine(0), label), cycles);
}

static void click(CabledRoomRun* roomRun, MouseButton button, const ScreenPoint& point, long long cycles = ICON_CYCLES) {
  CabledStation& alto = roomRun->station(0);
  alto.moveMouseTo(point);
  roomRun->runFor(MOVE_CYCLES);
  alto.press(button);
  roomRun->runFor(CLICK_CYCLES);
  alto.release(button);
  roomRun->runFor(cycles);
}

static void store(CabledRoomRun* roomRun, const std::string& constant, const ScreenPoint& box) {
  click(roomRun, MouseButton::RED, CONSTANT);
  typeText(roomRun, constant, ICON_CYCLES);
  click(roomRun, MouseButton::YELLOW, box);
}

static bool showsAt(CabledStation* alto, const ScreenPoint& place, const std::string& text) {
  const ALFont       font(PackFileWords::of(alto->pack(), "st8.al"));
  const ScreenImages screen(alto->frameBuffer());
  return screen.showsAt(font.imageOf(text), place.x, place.y, true);
}

static void makeIconDouble(CabledRoomRun* roomRun) {
  click(roomRun, MouseButton::RED, CREATE);
  click(roomRun, MouseButton::RED, CORNER);
  click(roomRun, MouseButton::RED, OTHER_CORNER);
  click(roomRun, MouseButton::BLUE, FREE_PLACE);
  click(roomRun, MouseButton::RED, CONSTANT);
  typeText(roomRun, "'double'`", ICON_CYCLES);
  click(roomRun, MouseButton::RED, NAME);
  click(roomRun, MouseButton::YELLOW, ICON);
  click(roomRun, MouseButton::BLUE, FREE_PLACE);
  store(roomRun, "5`", ICON);
  click(roomRun, MouseButton::RED, SHOW);
  click(roomRun, MouseButton::YELLOW, ICON);
}

static void teachItToDouble(CabledRoomRun* roomRun) {
  click(roomRun, MouseButton::RED, BODY);
  click(roomRun, MouseButton::RED, ICON);
  typeText(roomRun, "n`", ICON_CYCLES);
  click(roomRun, MouseButton::RED, PLUS);
  click(roomRun, MouseButton::RED, PLACE_OF_SUM, PLACE_CYCLES);
  click(roomRun, MouseButton::RED, ICON);
  click(roomRun, MouseButton::YELLOW, FIRST_BOX);
  click(roomRun, MouseButton::YELLOW, SECOND_BOX);
  click(roomRun, MouseButton::RED, EVAL);
  click(roomRun, MouseButton::RED, EDGE_OF_SUM, ANSWER_CYCLES);
  click(roomRun, MouseButton::YELLOW, ICON);
  click(roomRun, MouseButton::RED, REMEMBER);
  click(roomRun, MouseButton::RED, FREE_PLACE);
}

static void checkThatItLearnsToDouble(CabledRoomRun* roomRun) {
  makeIconDouble(roomRun);
  teachItToDouble(roomRun);
  store(roomRun, "21`", ICON);
  click(roomRun, MouseButton::RED, EVAL);
  click(roomRun, MouseButton::RED, ICON, DOUBLE_CYCLES);
  roomRun->station(0).moveMouseTo(FREE_PLACE);
  roomRun->runFor(ICON_CYCLES);
  roomRun->station(0).writeScreen("pygmalion-double.png");
  CHECK(showsAt(&roomRun->station(0), RESULT_OF_DOUBLE, "42"));
}

TEST_CASE("Pygmalion, in the run pygmalion.json, loads in Smalltalk-72 and, taught with the mouse to double a 5, doubles a 21 by itself, as its help says; written to build/InterimTests/pygmalion-double.png" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun roomRun(pygmalion());
  roomRun.runFor(BOOT_CYCLES);
  type(&roomRun, "Answer the date", ANSWER_CYCLES);
  type(&roomRun, "Start Smalltalk-72", ANSWER_CYCLES);
  type(&roomRun, "Load the rest of Smalltalk", DEFINITIONS_CYCLES);
  type(&roomRun, "Take the memory of the system", ICON_CYCLES);
  type(&roomRun, "Free the memory kept for animations", ICON_CYCLES);
  type(&roomRun, "Free that of 200 lines of the screen", ICON_CYCLES);
  type(&roomRun, "Load Pygmalion", PYGMALION_CYCLES);
  type(&roomRun, "Draw Pygmalion's screen", ANSWER_CYCLES);
  checkThatItLearnsToDouble(&roomRun);
}

TEST_CASE("The run pygmalion opened from the snapshot to teach it learns to double; written to build/InterimTests/pygmalion-double.png" * doctest::skip(cannotOpen("pygmalion-to-teach.snapshot")) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun roomRun(pygmalion(), RoomSnapshot(snapshotPath("pygmalion-to-teach.snapshot")));
  checkThatItLearnsToDouble(&roomRun);
}

TEST_CASE("The run pygmalion opened from the snapshot of the factorial works out that of 3, as its help says; written to build/InterimTests/pygmalion-factorial.png" * doctest::skip(cannotOpen("pygmalion-factorial.snapshot")) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun roomRun(pygmalion(), RoomSnapshot(snapshotPath("pygmalion-factorial.snapshot")));
  type(&roomRun, "Evaluate the icon", FACTORIAL_CYCLES);
  roomRun.station(0).writeScreen("pygmalion-factorial.png");
  CHECK(showsAt(&roomRun.station(0), RESULT_OF_FACTORIAL, "6"));
}

TEST_SUITE_END();
