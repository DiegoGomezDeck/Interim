#include "doctest.h"

#include "Room.hpp"
#include "RoomLane.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/WebRooms.hpp"
#include "input/AltoKey.hpp"

#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool                 WITHOUT_NONPROG_PACK = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("nonprog.dsk");
static const long long            EXECUTIVE_CYCLE      = 75000000;
static const long long            TYPED_CYCLES         = 10000000;
static const long long            KEY_CYCLES           = 2000000;
static const long long            SWAT_CYCLES          = 35000000;
static const long long            ANSWER_CYCLES        = 25000000;
static const long long            RESUMED_CYCLES       = 50000000;
static const ScreenArea           REGISTERS            = { 0, 628, 606, 14 };
static const ScreenArea           TYPED_LINE           = { 0, 342, 124, 14 };
static const std::vector<AltoKey> ESC                  = { AltoKey::ESC };
static const std::vector<AltoKey> CALL_SWAT            = { AltoKey::CTRL, AltoKey::SHIFT_LEFT, AltoKey::BLANK_BOTTOM };
static const std::vector<AltoKey> CTRL_P               = { AltoKey::CTRL, AltoKey::P };
static const std::vector<AltoKey> CTRL_Y               = { AltoKey::CTRL, AltoKey::Y };
static const std::vector<AltoKey> CTRL_Z               = { AltoKey::CTRL, AltoKey::Z };

static void strike(CabledRoomRun& roomRun, CabledStation& station, const std::vector<AltoKey>& keys) {
  for (const AltoKey key : keys) {
    station.session()->input()->pacer()->keyDown(key);
  }
  roomRun.runFor(KEY_CYCLES);
  for (const AltoKey key : keys) {
    station.session()->input()->pacer()->keyUp(key);
  }
  roomRun.runFor(KEY_CYCLES);
}

TEST_CASE("The web's network-teleswat room puts two Alto IIs on nonprog.dsk on the room's cable as stations 101 and 102: Swat, called on both, is a TeleSwat server on 102 after ESC ESC CTRL-Y, and CTRL-Z [102#] on 101 shows there the registers of 102's Executive, ink for ink; CTRL-P and Yes on 101 let 102 go on, back at its Executive with the line it had typed; written to build/InterimTests/network-teleswat-101.png and network-teleswat-102.png (Swat, 4.12 Address Spaces, 7 TeleSwat)" * doctest::skip(WITHOUT_NONPROG_PACK) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room room = WebRooms::room("network-teleswat.json");
  REQUIRE(room.size() == 2);
  REQUIRE(room.lanes().size() == 1);
  REQUIRE(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().hostAddress() == 0101);
  CHECK(room.machine(1).run().hostAddress() == 0102);
  CabledRoomRun  roomRun(room);
  CabledStation& debugger = roomRun.station(0);
  CabledStation& debuggee = roomRun.station(1);
  roomRun.runUntil(EXECUTIVE_CYCLE);
  debuggee.type("Hello from 102");
  roomRun.runFor(TYPED_CYCLES);
  const std::string typedLine = debuggee.ink(TYPED_LINE);
  CHECK(typedLine.find('#') != std::string::npos);
  strike(roomRun, debugger, CALL_SWAT);
  strike(roomRun, debuggee, CALL_SWAT);
  roomRun.runFor(SWAT_CYCLES);
  const std::string registers = debuggee.ink(REGISTERS);
  CHECK(debuggee.ink(TYPED_LINE) != typedLine);
  CHECK(debugger.ink(REGISTERS) != registers);
  strike(roomRun, debuggee, ESC);
  strike(roomRun, debuggee, ESC);
  strike(roomRun, debuggee, CTRL_Y);
  strike(roomRun, debugger, CTRL_Z);
  debugger.type("[102#]\r");
  roomRun.runFor(ANSWER_CYCLES);
  const std::string debuggerScreen = debugger.writeScreen("network-teleswat-101.png");
  const std::string debuggeeScreen = debuggee.writeScreen("network-teleswat-102.png");
  INFO(debuggerScreen);
  INFO(debuggeeScreen);
  CHECK(debugger.ink(REGISTERS) == registers);
  strike(roomRun, debugger, CTRL_P);
  roomRun.runFor(ANSWER_CYCLES);
  debugger.type("y");
  roomRun.runFor(RESUMED_CYCLES);
  CHECK(debuggee.ink(TYPED_LINE) == typedLine);
}

TEST_SUITE_END();
