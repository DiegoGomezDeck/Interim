#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/PackFileWords.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/MouseButton.hpp"
#include "screen/ALFont.hpp"
#include "screen/ScreenText.hpp"

#include <map>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("games-alto-files.dsk");
static const long long   BOOT_CYCLES  = 60000000;
static const long long   START_CYCLES = 60000000;
static const long long   MOVE_CYCLES  = 3000000;
static const long long   PRESS_CYCLES = 1200000;
static const long long   KEY_CYCLES   = 5000000;
static const long long   TYPE_CYCLES  = 20000000;
static const long long   LEAVE_CYCLES = 60000000;
static const std::string RESULT_FONT  = "SysFont.Al";

static const std::map<std::string, ScreenPoint> KEYS = {
  {"sin", {236, 284}}, {"CLR", {458, 284}},
  {"INV", {162, 330}}, {"ln x", {310, 330}},
  {"square root", {310, 376}}, {"y^x", {458, 376}},
  {"STO", {162, 468}}, {"7", {236, 468}}, {"8", {310, 468}}, {"9", {384, 468}}, {"*", {458, 468}},
  {"RCL", {162, 514}}, {"5", {310, 514}},
  {"SUM", {162, 560}}, {"1", {236, 560}}, {"2", {310, 560}}, {"3", {384, 560}},
  {"0", {236, 606}}, {"=", {458, 606}},
  {"OFF", {425, 196}}
};

static Room ti55() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("ti-55.json", runs.text("ti-55.json")));
}

static void command(CabledRoomRun* roomRun, const Room& room, const std::string& label, long long cycles) {
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), label));
  roomRun->runFor(cycles);
}

static void start(CabledRoomRun* roomRun, const Room& room) {
  roomRun->runFor(BOOT_CYCLES);
  command(roomRun, room, "Start the calculator", START_CYCLES);
}

static void click(CabledRoomRun* roomRun, const std::vector<std::string>& keys) {
  CabledStation& alto = roomRun->station(0);
  for (const std::string& key : keys) {
    alto.moveMouseTo(KEYS.at(key));
    roomRun->runFor(MOVE_CYCLES);
    alto.press(MouseButton::RED);
    roomRun->runFor(PRESS_CYCLES);
    alto.release(MouseButton::RED);
    roomRun->runFor(KEY_CYCLES);
  }
}

static bool shows(CabledRoomRun* roomRun, const std::string& result) {
  CabledStation& alto = roomRun->station(0);
  const ALFont   font(PackFileWords::of(alto.pack(), RESULT_FONT));
  return ScreenText(alto.frameBuffer(), font).showsInverse(result);
}

TEST_CASE("The TI-55, in the run ti-55.json, multiplies, has the sine, the powers and the square root, and adds to its memory with clicks of RED on its keys, as its help says" * doctest::skip(WITHOUT_PACK)) {
  const Room    room = ti55();
  CabledRoomRun roomRun(room);
  start(&roomRun, room);
  click(&roomRun, { "7", "*", "8", "=" });
  CHECK(shows(&roomRun, "56."));
  click(&roomRun, { "3", "0", "sin" });
  CHECK(shows(&roomRun, "0.5"));
  click(&roomRun, { "2", "y^x", "1", "0", "=" });
  CHECK(shows(&roomRun, "1024."));
  click(&roomRun, { "2", "square root" });
  CHECK(shows(&roomRun, "1.414213562373"));
  roomRun.station(0).writeScreen("ti-55.png");
  click(&roomRun, { "CLR", "5", "STO", "3", "SUM", "RCL" });
  CHECK(shows(&roomRun, "8."));
}

TEST_CASE("The TI-55, in the run ti-55.json, takes a sum from the keyboard, turns the screen white with INV and goes back to the Executive with OFF, as its help says" * doctest::skip(WITHOUT_PACK)) {
  const Room    room = ti55();
  CabledRoomRun roomRun(room);
  start(&roomRun, room);
  command(&roomRun, room, "Add with the keyboard", TYPE_CYCLES);
  CHECK(shows(&roomRun, "42."));
  click(&roomRun, { "INV" });
  CHECK_FALSE(shows(&roomRun, "42."));
  click(&roomRun, { "OFF" });
  roomRun.runFor(LEAVE_CYCLES);
  roomRun.station(0).writeScreen("ti-55-left.png");
  const ALFont font(PackFileWords::of(roomRun.station(0).pack(), RESULT_FONT));
  CHECK(ScreenText(roomRun.station(0).frameBuffer(), font).shows("Executive"));
}

TEST_SUITE_END();
