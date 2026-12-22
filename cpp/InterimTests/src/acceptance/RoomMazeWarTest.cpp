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
#include "input/MouseButton.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool       WITHOUT_ALLGAMES_PACK    = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("allgames.dsk");
static const long long  EXECUTIVE_CYCLE          = 80000000;
static const long long  MAZE_WAR_CYCLE           = 130000000;
static const long long  DUKE_CYCLE               = 190000000;
static const long long  JOINED_CYCLE             = 290000000;
static const long long  FACED_CYCLE              = 310000000;
static const long long  SHOT_CYCLE               = 335000000;
static const ScreenArea OPPONENT_IN_THE_CORRIDOR = { 280, 276, 32, 34 };
static const ScreenArea PLAYERS_AND_SCORES       = { 170, 572, 200, 24 };

TEST_CASE("The web's network-maze-war room puts two Alto IIs on allgames.dsk on the room's cable as stations 101 and 102: MazeWar 2.0 on both, Alice starts a game on 101 and Bob on 102 joins it, both screens list the two players; Bob goes forward twice and turns back, and each one sees the other's eye in the corridor; Alice shoots, and both screens list the new score, ink for ink; written to build/InterimTests/network-maze-war-101.png and network-maze-war-102.png" * doctest::skip(WITHOUT_ALLGAMES_PACK) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room room = WebRooms::room("network-maze-war.json");
  REQUIRE(room.size() == 2);
  REQUIRE(room.lanes().size() == 1);
  REQUIRE(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().hostAddress() == 0101);
  CHECK(room.machine(1).run().hostAddress() == 0102);
  CabledRoomRun  roomRun(room);
  CabledStation& alice = roomRun.station(0);
  CabledStation& bob   = roomRun.station(1);
  roomRun.runUntil(EXECUTIVE_CYCLE);
  alice.type("mazewar\r");
  bob.type("mazewar\r");
  roomRun.runUntil(MAZE_WAR_CYCLE);
  alice.type("nAlice\r\r");
  bob.type("nBob\r");
  roomRun.runUntil(DUKE_CYCLE);
  bob.type("\r");
  roomRun.runUntil(JOINED_CYCLE);
  const std::string emptyCorridor = alice.ink(OPPONENT_IN_THE_CORRIDOR);
  const std::string noScore       = alice.ink(PLAYERS_AND_SCORES);
  CHECK(noScore.find('#') != std::string::npos);
  CHECK(bob.ink(PLAYERS_AND_SCORES) == noScore);
  bob.type("dda");
  roomRun.runUntil(FACED_CYCLE);
  const std::string bobsEye     = alice.ink(OPPONENT_IN_THE_CORRIDOR);
  const std::string aliceScreen = alice.writeScreen("network-maze-war-101.png");
  const std::string bobScreen   = bob.writeScreen("network-maze-war-102.png");
  INFO(aliceScreen);
  INFO(bobScreen);
  CHECK(bobsEye != emptyCorridor);
  CHECK(bob.ink(OPPONENT_IN_THE_CORRIDOR) == bobsEye);
  alice.click(MouseButton::YELLOW);
  roomRun.runUntil(SHOT_CYCLE);
  const std::string score = alice.ink(PLAYERS_AND_SCORES);
  CHECK(alice.ink(OPPONENT_IN_THE_CORRIDOR) == emptyCorridor);
  CHECK(score != noScore);
  CHECK(bob.ink(PLAYERS_AND_SCORES) == score);
}

TEST_SUITE_END();
