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
#include "input/KeyboardCharacters.hpp"
#include "input/MouseButton.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

struct ChessSquare {
  const int file;
  const int rank;
};

static const bool        WITHOUT_GAMES_PACK = !AltoIIPROMs::present() || !AltoIIDisks::present("games.dsk");
static const long long   EXECUTIVE_CYCLE    = 60000000;
static const long long   CHESS_CYCLES       = 420000000;
static const long long   MOUSE_CYCLES       = 15000000;
static const long long   CLICK_CYCLES       = 2000000;
static const long long   KEY_CYCLES         = 4000000;
static const long long   CONNECTION_CYCLES  = 60000000;
static const long long   MOVE_CYCLES        = 40000000;
static const int         SQUARE_SIDE        = 60;
static const int         PIECE_SIDE         = 48;
static const ScreenPoint A8                 = { 67, 291 };
static const ScreenPoint OPPONENT           = { 50, 216 };
static const ScreenPoint MESSAGES           = { 50, 232 };
static const ScreenPoint OPEN               = { 436, 216 };
static const ScreenArea  ANSWER             = { 18, 176, 300, 14 };
static const ScreenArea  MOVES              = { 30, 60, 400, 60 };
static const ChessSquare E2                 = { 4, 2 };
static const ChessSquare E4                 = { 4, 4 };
static const ChessSquare E5                 = { 4, 5 };
static const ChessSquare E7                 = { 4, 7 };

static ScreenPoint centerOf(const ChessSquare& square) {
  return { A8.x + square.file * SQUARE_SIDE, A8.y + (8 - square.rank) * SQUARE_SIDE };
}

static std::string pieceOn(CabledStation* station, const ChessSquare& square) {
  const ScreenPoint center = centerOf(square);
  return station->ink({ center.x - PIECE_SIDE / 2, center.y - PIECE_SIDE / 2, PIECE_SIDE, PIECE_SIDE });
}

static void click(CabledRoomRun* roomRun, int station, const ScreenPoint& point, MouseButton button) {
  roomRun->station(station).moveMouseTo(point);
  roomRun->runFor(MOUSE_CYCLES);
  roomRun->station(station).press(button);
  roomRun->runFor(CLICK_CYCLES);
  roomRun->station(station).release(button);
  roomRun->runFor(MOUSE_CYCLES);
}

static void strike(CabledRoomRun* roomRun, int station, AltoKey key) {
  InputPacer* const pacer = roomRun->station(station).session()->input()->pacer();
  pacer->keyDown(key);
  roomRun->runFor(KEY_CYCLES);
  pacer->keyUp(key);
  roomRun->runFor(KEY_CYCLES);
}

static void typeByHand(CabledRoomRun* roomRun, int station, const std::string& text) {
  const KeyboardCharacters characters;
  InputPacer* const        pacer = roomRun->station(station).session()->input()->pacer();
  for (const char character : text) {
    if (characters.isShifted(character)) {
      pacer->keyDown(AltoKey::SHIFT_LEFT);
      roomRun->runFor(KEY_CYCLES);
    }
    strike(roomRun, station, characters.keyOf(character));
    pacer->keyUp(AltoKey::SHIFT_LEFT);
    roomRun->runFor(KEY_CYCLES);
  }
}

static void movePiece(CabledRoomRun* roomRun, int station, const ChessSquare& from, const ChessSquare& to) {
  click(roomRun, station, centerOf(from), MouseButton::BLUE);
  click(roomRun, station, centerOf(to), MouseButton::RED);
  roomRun->station(station).moveMouseTo(OPEN);
  roomRun->runFor(MOVE_CYCLES);
}

TEST_CASE("The web's network-chess room puts two Alto IIs on games.dsk on the room's cable as stations 101 and 102: with 102's address typed as the Opponent on 101, Open connects them with no name server; the pawn 101 moves to e4 stands there on 102 too, and the one 102 answers with at e5 on 101, both screens list the two moves, ink for ink, and a message typed on 101 shows on 102; written to build/InterimTests/network-chess-101.png and network-chess-102.png" * doctest::skip(WITHOUT_GAMES_PACK) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = WebRooms::twoStationsOnTheCable("network-chess.json");
  CabledRoomRun  roomRun(room);
  CabledStation& white = roomRun.station(0);
  CabledStation& black = roomRun.station(1);
  roomRun.runUntil(EXECUTIVE_CYCLE);
  white.type(WebRooms::typedBy(room.machine(0), "Start Chess"));
  black.type(WebRooms::typedBy(room.machine(1), "Start Chess"));
  roomRun.runFor(CHESS_CYCLES);
  click(&roomRun, 0, OPPONENT, MouseButton::RED);
  typeByHand(&roomRun, 0, "102#");
  click(&roomRun, 0, OPEN, MouseButton::RED);
  roomRun.runFor(CONNECTION_CYCLES);
  const std::string emptyE4 = pieceOn(&black, E4);
  const std::string emptyE5 = pieceOn(&white, E5);

  movePiece(&roomRun, 0, E2, E4);
  CHECK(pieceOn(&black, E4) != emptyE4);
  CHECK(pieceOn(&black, E4) == pieceOn(&white, E4));
  movePiece(&roomRun, 1, E7, E5);
  CHECK(pieceOn(&white, E5) != emptyE5);
  CHECK(pieceOn(&white, E5) == pieceOn(&black, E5));
  CHECK(white.ink(MOVES).find('#') != std::string::npos);
  CHECK(white.ink(MOVES) == black.ink(MOVES));

  const std::string silence = black.ink(ANSWER);
  click(&roomRun, 0, MESSAGES, MouseButton::RED);
  typeByHand(&roomRun, 0, "good");
  strike(&roomRun, 0, AltoKey::RETURN);
  roomRun.runFor(MOVE_CYCLES);
  const std::string whiteScreen = white.writeScreen("network-chess-101.png");
  const std::string blackScreen = black.writeScreen("network-chess-102.png");
  INFO(whiteScreen);
  INFO(blackScreen);
  CHECK(black.ink(ANSWER) != silence);
}

TEST_SUITE_END();
