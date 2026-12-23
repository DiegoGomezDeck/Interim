#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "acceptance/WebRooms.hpp"
#include "input/MouseButton.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

struct Crossing {
  const int column;
  const int row;
};

static const bool        WITHOUT_GAMES_PACK = !AltoIIPROMs::present() || !AltoIIDisks::present("games.dsk");
static const long long   EXECUTIVE_CYCLE    = 60000000;
static const long long   GO_CYCLES          = 120000000;
static const long long   MOUSE_CYCLES       = 15000000;
static const long long   CLICK_CYCLES       = 2000000;
static const long long   PLAY_CYCLES        = 50000000;
static const int         COLUMN_STEP        = 28;
static const int         ROW_STEP           = 30;
static const int         STONE_SIDE         = 20;
static const ScreenPoint TOP_LEFT           = { 55, 83 };
static const ScreenPoint CONNECT            = { 248, 442 };
static const ScreenPoint NEW_GAME           = { 72, 409 };
static const ScreenPoint NO_HANDICAP        = { 36, 409 };
static const ScreenPoint AWAY               = { 500, 600 };
static const ScreenArea  MESSAGE            = { 18, 16, 300, 14 };
static const Crossing    BLACK_STONE        = { 2, 2 };
static const Crossing    WHITE_STONE        = { 4, 4 };

static ScreenPoint placeOf(const Crossing& crossing) {
  return { TOP_LEFT.x + crossing.column * COLUMN_STEP, TOP_LEFT.y + crossing.row * ROW_STEP };
}

static std::string stoneOn(CabledStation* station, const Crossing& crossing) {
  const ScreenPoint place = placeOf(crossing);
  return station->ink({ place.x - STONE_SIDE / 2, place.y - STONE_SIDE / 2, STONE_SIDE, STONE_SIDE });
}

static void click(CabledRoomRun* roomRun, int station, const ScreenPoint& point) {
  roomRun->station(station).moveMouseTo(point);
  roomRun->runFor(MOUSE_CYCLES);
  roomRun->station(station).press(MouseButton::RED);
  roomRun->runFor(CLICK_CYCLES);
  roomRun->station(station).release(MouseButton::RED);
  roomRun->runFor(PLAY_CYCLES);
}

static void play(CabledRoomRun* roomRun, int station, const Crossing& crossing) {
  click(roomRun, station, placeOf(crossing));
  roomRun->station(station).moveMouseTo(AWAY);
  roomRun->runFor(MOUSE_CYCLES);
}

TEST_CASE("The web's network-go room puts two Alto IIs on games.dsk on the room's cable as stations 101 and 102: 101 connects to the address of 102, which accepts with Return, with no name server; the stone 101 plays in a new game shows on 102 too, and the one 102 answers with on 101, ink for ink, and a message typed on 101 shows on 102; written to build/InterimTests/network-go-101.png and network-go-102.png" * doctest::skip(WITHOUT_GAMES_PACK) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = WebRooms::twoStationsOnTheCable("network-go.json");
  CabledRoomRun  roomRun(room);
  CabledStation& black = roomRun.station(0);
  CabledStation& white = roomRun.station(1);
  roomRun.runUntil(EXECUTIVE_CYCLE);
  black.type(WebRooms::typedBy(room.machine(0), "Start Go"));
  white.type(WebRooms::typedBy(room.machine(1), "Start Go"));
  roomRun.runFor(GO_CYCLES);
  click(&roomRun, 0, CONNECT);
  black.type(WebRooms::typedBy(room.machine(0), "The opponent, 102"));
  roomRun.runFor(PLAY_CYCLES);
  white.type("\r");
  roomRun.runFor(PLAY_CYCLES);
  click(&roomRun, 0, NEW_GAME);
  click(&roomRun, 0, NO_HANDICAP);
  const std::string noBlackStone = stoneOn(&white, BLACK_STONE);
  const std::string noWhiteStone = stoneOn(&black, WHITE_STONE);

  play(&roomRun, 0, BLACK_STONE);
  CHECK(stoneOn(&white, BLACK_STONE) != noBlackStone);
  CHECK(stoneOn(&white, BLACK_STONE) == stoneOn(&black, BLACK_STONE));
  play(&roomRun, 1, WHITE_STONE);
  CHECK(stoneOn(&black, WHITE_STONE) != noWhiteStone);
  CHECK(stoneOn(&black, WHITE_STONE) == stoneOn(&white, WHITE_STONE));

  const std::string silence = white.ink(MESSAGE);
  black.type(WebRooms::typedBy(room.machine(0), "Send a message"));
  roomRun.runFor(PLAY_CYCLES);
  const std::string blackScreen = black.writeScreen("network-go-101.png");
  const std::string whiteScreen = white.writeScreen("network-go-102.png");
  INFO(blackScreen);
  INFO(whiteScreen);
  CHECK(white.ink(MESSAGE) != silence);
}

TEST_SUITE_END();
