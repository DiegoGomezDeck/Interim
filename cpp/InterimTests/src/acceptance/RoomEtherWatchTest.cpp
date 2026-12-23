#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/WebRooms.hpp"
#include "input/MouseButton.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"
#include "snapshot/SnapshotCopy.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool       WITHOUT_ROOM_PACKS = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::present("diag.dsk") || !AltoIIDisks::goodDiabloPresent("allgames.dsk");
static const long long  EXECUTIVE_CYCLE    = 80000000;
static const long long  MAZE_WAR_CYCLE     = 130000000;
static const long long  DUKE_CYCLE         = 190000000;
static const long long  JOINED_CYCLE       = 250000000;
static const long long  KEY_CYCLES         = 10000000;
static const long long  SHOT_CYCLES        = 20000000;
static const ScreenArea PACKETS            = { 0, 92, 606, 576 };

static void playMazeWar(CabledRoomRun* roomRun, const Room& room) {
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), "Start Maze War"));
  roomRun->station(1).type(WebRooms::typedBy(room.machine(1), "Start Maze War"));
  roomRun->runUntil(MAZE_WAR_CYCLE);
  roomRun->station(0).type("n" + WebRooms::typedBy(room.machine(0), "Your name") + "\r");
  roomRun->station(1).type("n" + WebRooms::typedBy(room.machine(1), "Your name"));
  roomRun->runUntil(DUKE_CYCLE);
}

static std::string packetsAfter(CabledRoomRun* roomRun, const std::string& bobsKeys) {
  roomRun->station(1).type(bobsKeys);
  roomRun->runFor(KEY_CYCLES);
  return roomRun->station(2).ink(PACKETS);
}

TEST_CASE("The web's network-etherwatch room, with the commands it gives each Alto: EtherWatch on 103 lists the packets that Maze War on 101 sends to all as Alice looks for a game, a packet from 102 to 101 for each step and turn of Bob and none while nobody plays, and once Alice shoots him his -5 points, 177773 in octal; written to build/InterimTests/network-etherwatch-101.png, network-etherwatch-102.png and network-etherwatch-103.png" * doctest::skip(WITHOUT_ROOM_PACKS) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room       room    = WebRooms::room("network-etherwatch.json");
  const ALFont     gacha12 = ALFontFile::read(AltoFonts::gacha12VeryThin());
  CabledRoomRun    roomRun(room);
  CabledStation&   observer = roomRun.station(2);
  const ScreenText watched(observer.frameBuffer(), gacha12);
  roomRun.runUntil(EXECUTIVE_CYCLE);
  observer.type(WebRooms::typedBy(room.machine(2), "Start EtherWatch"));
  roomRun.runFor(KEY_CYCLES);
  observer.type("A");
  playMazeWar(&roomRun, room);
  CHECK(watched.shows("Watching Good and Bad Packets"));
  CHECK(watched.shows("  0  101"));
  roomRun.station(1).type("\r");
  roomRun.runUntil(JOINED_CYCLE);
  observer.type("F" + WebRooms::typedBy(room.machine(2), "First word: 12"));
  const std::string joined = packetsAfter(&roomRun, "");
  CHECK(watched.shows("First Word to Display: 12"));
  CHECK(watched.shows("101  102"));
  CHECK(packetsAfter(&roomRun, "") == joined);
  const std::string oneStep  = packetsAfter(&roomRun, "d");
  const std::string twoSteps = packetsAfter(&roomRun, "d");
  const std::string turned   = packetsAfter(&roomRun, "a");
  CHECK(oneStep != joined);
  CHECK(twoSteps != oneStep);
  CHECK(turned != twoSteps);
  CHECK_FALSE(watched.shows(" 177773 "));
  roomRun.station(0).click(MouseButton::YELLOW);
  roomRun.runFor(SHOT_CYCLES);
  const std::string aliceScreen    = roomRun.station(0).writeScreen("network-etherwatch-101.png");
  const std::string bobScreen      = roomRun.station(1).writeScreen("network-etherwatch-102.png");
  const std::string observerScreen = observer.writeScreen("network-etherwatch-103.png");
  INFO(aliceScreen);
  INFO(bobScreen);
  INFO(observerScreen);
  CHECK(watched.shows(" 177773 "));
}

TEST_CASE("The observer of the web's network-etherwatch room is silent: with EtherWatch watching on 103, the Altos of the two players are, bit for bit, as they are when 103 only waits at its Executive" * doctest::skip(WITHOUT_ROOM_PACKS) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = WebRooms::room("network-etherwatch.json");
  CabledRoomRun watchedRun(room);
  CabledRoomRun unwatchedRun(room);
  watchedRun.runUntil(EXECUTIVE_CYCLE);
  unwatchedRun.runUntil(EXECUTIVE_CYCLE);
  watchedRun.station(2).type(WebRooms::typedBy(room.machine(2), "Start EtherWatch"));
  playMazeWar(&watchedRun, room);
  playMazeWar(&unwatchedRun, room);
  CHECK_FALSE(SnapshotCopy::savesTheSame(*watchedRun.station(2).session(), *unwatchedRun.station(2).session()));
  CHECK(SnapshotCopy::savesTheSame(*watchedRun.station(0).session(), *unwatchedRun.station(0).session()));
  CHECK(SnapshotCopy::savesTheSame(*watchedRun.station(1).session(), *unwatchedRun.station(1).session()));
}

TEST_SUITE_END();
