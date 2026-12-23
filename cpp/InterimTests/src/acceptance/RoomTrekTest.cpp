#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/WebRooms.hpp"
#include "display/FrameBuffer.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshots/RoomSnapshot.hpp"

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

static void runUntilBothShipsAreInSight(CabledRoomRun* roomRun, const Room& room) {
  roomRun->runUntil(EXECUTIVE_CYCLE);
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), "A Terran ship"));
  roomRun->runFor(TERRAN_ALONE_CYCLES);
  roomRun->station(1).type(WebRooms::typedBy(room.machine(1), "A Klingon ship"));
  roomRun->runFor(SIGHTED_CYCLES);
}

TEST_CASE("The web's network-trek room puts two Alto IIs on allgames.dsk on the room's cable as stations 101 and 102: Trek/B on 101 and Trek/KB on 102 start a Terran and a Klingon in the stellar system Sol of one galaxy, each short range scan shows both ships, and the message typed on each one reaches the other's communications area, ink for ink; written to build/InterimTests/network-trek-101.png and network-trek-102.png (Documentation for Trek 2.1, Starting the Game, Communications)" * doctest::skip(WITHOUT_ALLGAMES_PACK) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = WebRooms::twoStationsOnTheCable("network-trek.json");
  CabledRoomRun  roomRun(room);
  CabledStation& terran  = roomRun.station(0);
  CabledStation& klingon = roomRun.station(1);
  runUntilBothShipsAreInSight(&roomRun, room);
  const std::string terranShip  = terran.ink(OWN_TERRAN);
  const std::string klingonShip = klingon.ink(OWN_KLINGON);
  CHECK(terranShip.find('.') != std::string::npos);
  CHECK(klingonShip.find('.') != std::string::npos);
  CHECK(klingon.ink(SIGHTED_TERRAN) == terranShip);
  CHECK(terran.ink(SIGHTED_KLINGON) == klingonShip);
  const std::string silence = klingon.ink(MESSAGE_FROM_THE_TERRAN);
  terran.type(WebRooms::typedBy(room.machine(0), "Send a message"));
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

static void sayHello(CabledRoomRun* roomRun) {
  roomRun->station(0).type("Hello\r");
  roomRun->runFor(MESSAGE_CYCLES);
  roomRun->station(1).type("Hello\r");
  roomRun->runFor(MESSAGE_CYCLES);
}

static void checkTheSame(CabledStation* saved, CabledStation* opened) {
  const ScreenArea screen = { 0, 0, FrameBuffer::WIDTH, FrameBuffer::HEIGHT };
  CHECK(opened->session()->cycles() == saved->session()->cycles());
  CHECK(SnapshotCopy::savesTheSame(*opened->session(), *saved->session()));
  CHECK((opened->ink(screen) == saved->ink(screen)));
  CHECK((opened->pack().bytes() == saved->pack().bytes()));
}

TEST_CASE("The web's network-trek room, saved with the Terran and the Klingon in sight of each other and opened from the bytes in a new room, goes on as the one saved: after a message each way both Altos have the same state, screen and pack in one room as in the other" * doctest::skip(WITHOUT_ALLGAMES_PACK) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = WebRooms::room("network-trek.json");
  CabledRoomRun saved(room);
  runUntilBothShipsAreInSight(&saved, room);
  const RoomSnapshot snapshot(saved.snapshot().bytes());
  CabledRoomRun      opened(room, snapshot);
  CHECK(opened.station(0).ink(SIGHTED_KLINGON) == saved.station(1).ink(OWN_KLINGON));
  CHECK(opened.station(1).ink(SIGHTED_TERRAN) == saved.station(0).ink(OWN_TERRAN));
  sayHello(&saved);
  sayHello(&opened);
  CHECK(opened.station(0).ink(MESSAGE_FROM_THE_KLINGON) == opened.station(1).ink(MESSAGE_FROM_THE_TERRAN));
  checkTheSame(&saved.station(0), &opened.station(0));
  checkTheSame(&saved.station(1), &opened.station(1));
}

TEST_SUITE_END();
