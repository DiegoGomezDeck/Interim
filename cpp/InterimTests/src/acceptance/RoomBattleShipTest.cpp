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

struct Square {
  const int column;
  const int row;
};

static const bool        WITHOUT_GAMES_PACK = !AltoIIPROMs::present() || !AltoIIDisks::present("games.dsk");
static const long long   EXECUTIVE_CYCLE    = 80000000;
static const long long   GAME_CYCLES        = 90000000;
static const long long   MOUSE_CYCLES       = 10000000;
static const long long   CLICK_CYCLES       = 2000000;
static const long long   NAME_CYCLES        = 20000000;
static const long long   FLEETS_CYCLES      = 60000000;
static const long long   TURN_CYCLES        = 30000000;
static const long long   MESSAGE_CYCLES     = 40000000;
static const int         SQUARE_SIDE        = 25;
static const int         GRID_TOP           = 298;
static const int         OPPONENT_GRID_LEFT = 38;
static const int         PLAYER_GRID_LEFT   = 312;
static const ScreenPoint OPPONENT_NAME      = { 163, 280 };
static const ScreenPoint MESSAGE_TO_SEND    = { 80, 70 };
static const ScreenPoint START              = { 60, 704 };
static const ScreenPoint OPEN_FIRE          = { 197, 682 };
static const ScreenArea  MESSAGE_SENT       = { 200, 60, 200, 24 };
static const ScreenArea  MESSAGE_RECEIVED   = { 200, 140, 200, 24 };
static const ScreenArea  OPPONENT_GRID      = { OPPONENT_GRID_LEFT, GRID_TOP, 10 * SQUARE_SIDE, 10 * SQUARE_SIDE };
static const ScreenArea  PLAYER_GRID        = { PLAYER_GRID_LEFT, GRID_TOP, 10 * SQUARE_SIDE, 10 * SQUARE_SIDE };

static void click(CabledRoomRun* roomRun, int station, const ScreenPoint& point) {
  roomRun->station(station).moveMouseTo(point);
  roomRun->runFor(MOUSE_CYCLES);
  roomRun->station(station).press(MouseButton::RED);
  roomRun->runFor(CLICK_CYCLES);
  roomRun->station(station).release(MouseButton::RED);
  roomRun->runFor(CLICK_CYCLES);
}

static void openTheConnection(CabledRoomRun* roomRun, const Room& room, int station, const std::string& command) {
  click(roomRun, station, OPPONENT_NAME);
  roomRun->station(station).type(WebRooms::typedBy(room.machine(station), command));
  roomRun->runFor(NAME_CYCLES);
}

static void fire(CabledRoomRun* roomRun, int station, const Square& target) {
  click(roomRun, station, { OPPONENT_GRID_LEFT + target.column * SQUARE_SIDE + SQUARE_SIDE / 2, GRID_TOP + target.row * SQUARE_SIDE + SQUARE_SIDE / 2 });
  click(roomRun, station, OPEN_FIRE);
  roomRun->runFor(TURN_CYCLES);
}

static std::string fleetSquare(CabledStation* station, const Square& square) {
  return station->ink({ PLAYER_GRID_LEFT + square.column * SQUARE_SIDE + 2, GRID_TOP + square.row * SQUARE_SIDE + 2, SQUARE_SIDE - 4, SQUARE_SIDE - 4 });
}

static void playUntilBothFleetsAreAtSea(CabledRoomRun* roomRun, const Room& room) {
  roomRun->runUntil(EXECUTIVE_CYCLE);
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), "Start BattleShip"));
  roomRun->station(1).type(WebRooms::typedBy(room.machine(1), "Start BattleShip"));
  roomRun->runFor(GAME_CYCLES);
  openTheConnection(roomRun, room, 0, "The opponent, 102");
  openTheConnection(roomRun, room, 1, "The opponent, 101");
  roomRun->runFor(FLEETS_CYCLES);
}

TEST_CASE("The web's network-battleship room puts two Alto IIs on games.dsk on the room's cable as stations 101 and 102: with the address of the other typed as the Opponent on each, with no name server, BattleShip opens the connection and places a fleet on each; the message typed on 101 reaches 102, ink for ink, and once both start, the shots of each, in turns, mark the fleet of the other; written to build/InterimTests/network-battleship-101.png and network-battleship-102.png" * doctest::skip(WITHOUT_GAMES_PACK) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = WebRooms::twoStationsOnTheCable("network-battleship.json");
  CabledRoomRun  roomRun(room);
  CabledStation& first  = roomRun.station(0);
  CabledStation& second = roomRun.station(1);
  playUntilBothFleetsAreAtSea(&roomRun, room);
  CHECK((first.ink(PLAYER_GRID) != first.ink(OPPONENT_GRID)));
  CHECK((second.ink(PLAYER_GRID) != second.ink(OPPONENT_GRID)));

  const std::string silence = second.ink(MESSAGE_RECEIVED);
  click(&roomRun, 0, MESSAGE_TO_SEND);
  first.type(WebRooms::typedBy(room.machine(0), "Send a message"));
  roomRun.runFor(MESSAGE_CYCLES);
  CHECK((second.ink(MESSAGE_RECEIVED) != silence));
  CHECK((second.ink(MESSAGE_RECEIVED) == first.ink(MESSAGE_SENT)));

  const Square      shotOfTheSecond = { 0, 0 };
  const Square      shotOfTheFirst  = { 9, 9 };
  const std::string firstUnharmed   = fleetSquare(&first, shotOfTheSecond);
  const std::string secondUnharmed  = fleetSquare(&second, shotOfTheFirst);
  click(&roomRun, 0, START);
  click(&roomRun, 1, START);
  roomRun.runFor(TURN_CYCLES);
  fire(&roomRun, 0, shotOfTheFirst);
  fire(&roomRun, 1, shotOfTheSecond);
  fire(&roomRun, 0, shotOfTheFirst);
  const std::string firstScreen  = first.writeScreen("network-battleship-101.png");
  const std::string secondScreen = second.writeScreen("network-battleship-102.png");
  INFO(firstScreen);
  INFO(secondScreen);
  CHECK((fleetSquare(&first, shotOfTheSecond) != firstUnharmed));
  CHECK((fleetSquare(&second, shotOfTheFirst) != secondUnharmed));
}

TEST_SUITE_END();
