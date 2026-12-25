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


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK    = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("cholla.dsk");
static const long long   BOOT_CYCLES     = 60000000;
static const long long   SIGN_IN_CYCLES  = 30000000;
static const long long   START_CYCLES    = 560000000;
static const long long   PRESS_CYCLES    = 3000000;
static const long long   TYPING_CYCLES   = 40000000;
static const long long   COMMAND_CYCLES  = 200000000;
static const AltoKey     NEXT            = AltoKey::BLANK_MIDDLE;
static const ScreenPoint BULLETIN_BOARD  = { 302, 62 };
static const ScreenPoint STEP_LIST       = { 240, 74 };
static const ScreenPoint STEP            = { 80, 253 };
static const ScreenPoint START           = { 80, 517 };
static const ScreenPoint FINISH          = { 405, 517 };

static Room cholla() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("cholla.json", runs.text("cholla.json")));
}

static void press(CabledRoomRun* roomRun, AltoKey key) {
  roomRun->station(0).session()->input()->pacer()->keyDown(key);
  roomRun->runFor(PRESS_CYCLES);
  roomRun->station(0).session()->input()->pacer()->keyUp(key);
  roomRun->runFor(PRESS_CYCLES);
}

static void choose(CabledRoomRun* roomRun, const ScreenPoint& command, long long cycles) {
  CabledStation& alto = roomRun->station(0);
  alto.moveMouseTo(command);
  roomRun->runFor(PRESS_CYCLES);
  alto.press(MouseButton::RED);
  roomRun->runFor(PRESS_CYCLES);
  alto.release(MouseButton::RED);
  roomRun->runFor(cycles);
}

static void type(CabledRoomRun* roomRun, const std::string& text, long long cycles) {
  roomRun->station(0).type(text);
  roomRun->runFor(cycles);
}

static void start(CabledRoomRun* roomRun, const Room& room) {
  roomRun->runFor(BOOT_CYCLES);
  for (const char* command : { "Sign in", "User name", "Password" }) {
    type(roomRun, WebRooms::typedBy(room.machine(0), command), SIGN_IN_CYCLES);
  }
  type(roomRun, WebRooms::typedBy(room.machine(0), "Start Cholla"), START_CYCLES);
}

static void startTheOxidationOfLot1(CabledRoomRun* roomRun) {
  choose(roomRun, BULLETIN_BOARD, COMMAND_CYCLES);
  choose(roomRun, STEP_LIST, TYPING_CYCLES);
  type(roomRun, "Lot1", TYPING_CYCLES);
  press(roomRun, AltoKey::ESC);
  roomRun->runFor(COMMAND_CYCLES);
  choose(roomRun, STEP, COMMAND_CYCLES);
  choose(roomRun, START, COMMAND_CYCLES);
  press(roomRun, AltoKey::ESC);
  roomRun->runFor(COMMAND_CYCLES);
}

static std::string fileOf(CabledRoomRun* roomRun, const std::string& name) {
  return PackFileWords::bytesOf(roomRun->station(0).pack(), name);
}

static bool includes(const std::string& text, const std::string& part) {
  return text.find(part) != std::string::npos;
}

TEST_CASE("Cholla, in the run cholla.json, starts the oxidation of a lot, takes its measurements and finishes it, and the bulletin board says so, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = cholla();
  CabledRoomRun roomRun(room);
  start(&roomRun, room);
  startTheOxidationOfLot1(&roomRun);
  for (const char* measurement : { "3", "395", "402", "398", "12", "No broken wafers" }) {
    press(&roomRun, NEXT);
    type(&roomRun, measurement, TYPING_CYCLES);
  }
  choose(&roomRun, FINISH, COMMAND_CYCLES);
  roomRun.station(0).writeScreen("cholla-finished.png");
  choose(&roomRun, BULLETIN_BOARD, COMMAND_CYCLES);
  roomRun.station(0).writeScreen("cholla-bulletin-board.png");
  const std::string done = fileOf(&roomRun, "Lot1Done.chml");
  CHECK(includes(done, "Tube: 3\rFrontOxide: 395\rCenterOxide: 402\rRearOxide: 398\rQuantityOut: 12\rComment: No broken wafers\r"));
  CHECK(includes(done, "Status: Finished\rStarted-By: Alan\r"));
  CHECK(includes(fileOf(&roomRun, "ChollaBulletinBoard.chml"), "Lot1  (2/6)"));
  CHECK_FALSE(includes(fileOf(&roomRun, "ChollaUnsentMail.chml"), "Bogus"));
}

TEST_SUITE_END();
