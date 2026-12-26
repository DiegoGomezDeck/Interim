#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/AltoKey.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool       WITHOUT_PACK       = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("sil.dsk");
static const long long  BOOT_CYCLES        = 250000000;
static const long long  TYPING_CYCLES      = 20000000;
static const long long  LOGIN_CYCLES       = 170000000;
static const long long  DRAWING_CYCLES     = 300000000;
static const long long  KEY_CYCLES         = 3000000;
static const ScreenArea LEFT_SIDE_OF_CHIP  = { 332, 200, 2, 170 };
static const ScreenArea TOP_OF_THE_SQUARES = { 60, 104, 460, 1 };

static Room sil() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("sil.json", runs.text("sil.json")));
}

static void logIn(CabledRoomRun* roomRun) {
  roomRun->runFor(BOOT_CYCLES);
  roomRun->station(0).type("alan\r");
  roomRun->runFor(TYPING_CYCLES);
  roomRun->station(0).type("alan\r");
  roomRun->runFor(LOGIN_CYCLES);
}

static void strikeWithCTRL(CabledRoomRun* roomRun, AltoKey key) {
  InputPacer* const keyboard = roomRun->station(0).session()->input()->pacer();
  keyboard->keyDown(AltoKey::CTRL);
  roomRun->runFor(KEY_CYCLES);
  keyboard->keyDown(key);
  roomRun->runFor(KEY_CYCLES);
  keyboard->keyUp(key);
  roomRun->runFor(KEY_CYCLES);
  keyboard->keyUp(AltoKey::CTRL);
  roomRun->runFor(TYPING_CYCLES);
}

static bool isAll(char dot, const std::string& ink) {
  return ink.find_first_not_of(dot) == std::string::npos;
}

TEST_CASE("Sil, in the run sil.json, opens PARC's circuit of the optical mouse, clears the sheet and brings the 900 little squares of its chip, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = sil();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  logIn(&roomRun);
  alto.type(WebRooms::typedBy(room.machine(0), "Mouse: circuit"));
  roomRun.runFor(DRAWING_CYCLES);
  alto.writeScreen("sil-mouse-circuit.png");
  CHECK(isAll('#', alto.ink(LEFT_SIDE_OF_CHIP)));
  strikeWithCTRL(&roomRun, AltoKey::K);
  alto.writeScreen("sil-cleared.png");
  CHECK(isAll('.', alto.ink(LEFT_SIDE_OF_CHIP)));
  strikeWithCTRL(&roomRun, AltoKey::I);
  alto.type("om-fig10.sil\r");
  roomRun.runFor(DRAWING_CYCLES);
  alto.writeScreen("sil-mouse-squares.png");
  CHECK(isAll('#', alto.ink(TOP_OF_THE_SQUARES)));
}

TEST_SUITE_END();
