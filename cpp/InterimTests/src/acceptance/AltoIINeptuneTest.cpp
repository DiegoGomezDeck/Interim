#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/CommittedRuns.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/PackFileWords.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "acceptance/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/MouseButton.hpp"

#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK       = !AltoIIPROMs::present() || !AltoIIDisks::present("nonprog.dsk");
static const long long   BOOT_CYCLES        = 60000000;
static const long long   ANSWER_CYCLES      = 100000000;
static const long long   CLICK_CYCLES       = 3000000;
static const long long   TYPING_CYCLES      = 10000000;
static const ScreenPoint START              = { 110, 102 };
static const ScreenPoint LEFT_FILTER        = { 170, 222 };
static const ScreenPoint RIGHT_DISK         = { 338, 222 };
static const ScreenPoint DP0_FOR_RIGHT_SIDE = { 375, 254 };
static const ScreenPoint FIRST_FILE         = { 120, 254 };
static const ScreenPoint SECOND_FILE        = { 120, 266 };
static const std::string COMMAND_LINE_FILE  = "Com.cm";
static const std::string COPY               = "Demo.cm";

static Room nonprog() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("nonprog.json", runs.text("nonprog.json")));
}

static void click(CabledRoomRun* roomRun, MouseButton button, const ScreenPoint& point) {
  CabledStation& alto = roomRun->station(0);
  alto.moveMouseTo(point);
  roomRun->runFor(CLICK_CYCLES);
  alto.press(button);
  roomRun->runFor(CLICK_CYCLES);
  alto.release(button);
  roomRun->runFor(TYPING_CYCLES);
}

static void backspace(CabledRoomRun* roomRun) {
  InputPacer* pacer = roomRun->station(0).session()->input()->pacer();
  pacer->keyDown(AltoKey::BS);
  roomRun->runFor(CLICK_CYCLES);
  pacer->keyUp(AltoKey::BS);
  roomRun->runFor(CLICK_CYCLES);
}

static void type(CabledRoomRun* roomRun, const std::string& text) {
  roomRun->station(0).type(text);
  roomRun->runFor(TYPING_CYCLES);
}

static void clickStart(CabledRoomRun* roomRun) {
  click(roomRun, MouseButton::RED, START);
  roomRun->runFor(ANSWER_CYCLES);
}

TEST_CASE("Neptune, started by the command of nonprog.json, copies Com.cm as Demo.cm with YELLOW and deletes Demo.cm with BLUE, on the one disk of the run chosen on both sides, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = nonprog();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  roomRun.runFor(BOOT_CYCLES);
  alto.type(WebRooms::typedBy(room.machine(0), "Neptune"));
  roomRun.runFor(ANSWER_CYCLES);
  click(&roomRun, MouseButton::RED, LEFT_FILTER);
  backspace(&roomRun);
  type(&roomRun, "cm\r");
  click(&roomRun, MouseButton::RED, RIGHT_DISK);
  click(&roomRun, MouseButton::RED, DP0_FOR_RIGHT_SIDE);
  roomRun.runFor(ANSWER_CYCLES);
  click(&roomRun, MouseButton::YELLOW, FIRST_FILE);
  type(&roomRun, COPY + "\r");
  clickStart(&roomRun);
  const std::vector<unsigned short> original = PackFileWords::of(alto.pack(), COMMAND_LINE_FILE);
  CHECK_FALSE(original.empty());
  CHECK(PackFileWords::of(alto.pack(), COPY) == original);
  click(&roomRun, MouseButton::BLUE, SECOND_FILE);
  clickStart(&roomRun);
  CHECK(PackFileWords::of(alto.pack(), COPY).empty());
  CHECK(PackFileWords::of(alto.pack(), COMMAND_LINE_FILE) == original);
}

TEST_SUITE_END();
