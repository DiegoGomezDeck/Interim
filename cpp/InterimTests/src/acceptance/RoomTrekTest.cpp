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

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool       WITHOUT_ALLGAMES_PACK    = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("allgames.dsk");
static const long long  EXECUTIVE_CYCLE          = 80000000;
static const long long  TERRAN_ALONE_CYCLES      = 28000000;
static const long long  SIGHTED_CYCLES           = 50000000;
static const long long  MESSAGE_CYCLES           = 40000000;
static const ScreenArea OWN_TERRAN               = { 284, 537, 8, 16 };
static const ScreenArea SIGHTED_TERRAN           = { 240, 507, 8, 16 };
static const ScreenArea OWN_KLINGON              = { 282, 537, 11, 15 };
static const ScreenArea SIGHTED_KLINGON          = { 312, 556, 11, 15 };
static const ScreenArea MESSAGE_FROM_THE_TERRAN  = { 138, 274, 80, 10 };
static const ScreenArea MESSAGE_FROM_THE_KLINGON = { 144, 274, 80, 10 };

TEST_CASE("The web's network-trek room puts two Alto IIs on allgames.dsk on the room's cable as stations 101 and 102: Trek/B on 101 and Trek/KB on 102 start a Terran and a Klingon in the stellar system Sol of one galaxy, each short range scan shows both ships, and the message typed on each one reaches the other's communications area, ink for ink; written to build/InterimTests/network-trek-101.png and network-trek-102.png (Documentation for Trek 2.1, Starting the Game, Communications)" * doctest::skip(WITHOUT_ALLGAMES_PACK) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room room = WebRooms::room("network-trek.json");
  REQUIRE(room.size() == 2);
  REQUIRE(room.lanes().size() == 1);
  REQUIRE(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().hostAddress() == 0101);
  CHECK(room.machine(1).run().hostAddress() == 0102);
  CabledRoomRun  roomRun(room);
  CabledStation& terran  = roomRun.station(0);
  CabledStation& klingon = roomRun.station(1);
  roomRun.runUntil(EXECUTIVE_CYCLE);
  terran.type("Trek/B\r");
  roomRun.runFor(TERRAN_ALONE_CYCLES);
  klingon.type("Trek/KB\r");
  roomRun.runFor(SIGHTED_CYCLES);
  const std::string terranShip  = terran.ink(OWN_TERRAN);
  const std::string klingonShip = klingon.ink(OWN_KLINGON);
  CHECK(terranShip.find('.') != std::string::npos);
  CHECK(klingonShip.find('.') != std::string::npos);
  CHECK(klingon.ink(SIGHTED_TERRAN) == terranShip);
  CHECK(terran.ink(SIGHTED_KLINGON) == klingonShip);
  const std::string silence = klingon.ink(MESSAGE_FROM_THE_TERRAN);
  terran.type("Hello\r");
  roomRun.runFor(MESSAGE_CYCLES);
  const std::string hello = klingon.ink(MESSAGE_FROM_THE_TERRAN);
  CHECK(hello != silence);
  klingon.type("Hello\r");
  roomRun.runFor(MESSAGE_CYCLES);
  const std::string terranScreen  = terran.writeScreen("network-trek-101.png");
  const std::string klingonScreen = klingon.writeScreen("network-trek-102.png");
  INFO(terranScreen);
  INFO(klingonScreen);
  CHECK(terran.ink(MESSAGE_FROM_THE_KLINGON) == hello);
}

TEST_SUITE_END();
