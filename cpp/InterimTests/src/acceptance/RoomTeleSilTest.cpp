#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "demos/WebRooms.hpp"
#include "input/AltoKey.hpp"
#include "input/InputPacer.hpp"
#include "input/MouseButton.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_TELESIL_PACK = !AltoIIPROMs::present() || !AltoIIDisks::builtDiabloPresent("telesil.dsk44");
static const long long   EXECUTIVE_CYCLES     = 80000000;
static const long long   PAGE_CYCLES          = 80000000;
static const long long   ANSWER_CYCLES        = 30000000;
static const long long   CONNECTION_CYCLES    = 80000000;
static const long long   KEY_CYCLES           = 2000000;
static const long long   MOUSE_CYCLES         = 12000000;
static const long long   TURN_CYCLES          = 15000000;
static const long long   DRAWING_CYCLES       = 25000000;
static const int         ALAN                 = 0;
static const int         ADELE                = 1;
static const ScreenPoint LINE_OF_ALAN_FROM    = { 96, 600 };
static const ScreenPoint LINE_OF_ALAN_TO      = { 240, 600 };
static const ScreenPoint LINE_OF_ADELE_FROM   = { 336, 600 };
static const ScreenPoint LINE_OF_ADELE_TO     = { 480, 600 };
static const ScreenArea  SPACE_OF_ALAN        = { 96, 592, 128, 16 };
static const ScreenArea  SPACE_OF_ADELE       = { 336, 592, 128, 16 };

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/network-telesil.snapshot";
}

static void typeAt(CabledRoomRun* roomRun, const Room& room, int station, const std::string& label, long long cycles) {
  roomRun->station(station).type(WebRooms::typedBy(room.machine(station), label));
  roomRun->runFor(cycles);
}

static void ethernet(CabledRoomRun* roomRun, int station, const std::string& action) {
  InputPacer* pacer = roomRun->station(station).session()->input()->pacer();
  pacer->keyDown(AltoKey::CTRL);
  roomRun->runFor(KEY_CYCLES);
  pacer->keyDown(AltoKey::E);
  roomRun->runFor(KEY_CYCLES);
  pacer->keyUp(AltoKey::E);
  pacer->keyUp(AltoKey::CTRL);
  roomRun->runFor(KEY_CYCLES);
  roomRun->station(station).type(action);
  roomRun->runFor(ANSWER_CYCLES);
}

static void connect(CabledRoomRun* roomRun, const Room& room) {
  roomRun->runUntil(EXECUTIVE_CYCLES);
  typeAt(roomRun, room, ALAN, "Start TeleSil", 0);
  typeAt(roomRun, room, ADELE, "Start TeleSil", PAGE_CYCLES);
  ethernet(roomRun, ALAN, "L");
  typeAt(roomRun, room, ALAN, "Your name", ANSWER_CYCLES);
  ethernet(roomRun, ADELE, "C");
  typeAt(roomRun, room, ADELE, "Address of 101", ANSWER_CYCLES);
  typeAt(roomRun, room, ADELE, "Your name", CONNECTION_CYCLES);
  roomRun->station(ALAN).type("y");
  roomRun->runFor(CONNECTION_CYCLES);
}

static void drawLine(CabledRoomRun* roomRun, int station, const ScreenPoint& from, const ScreenPoint& to) {
  CabledStation& drawer = roomRun->station(station);
  drawer.moveMouseTo(from);
  roomRun->runFor(MOUSE_CYCLES);
  drawer.press(MouseButton::YELLOW);
  roomRun->runFor(TURN_CYCLES);
  drawer.moveMouseTo(to);
  roomRun->runFor(MOUSE_CYCLES);
  drawer.release(MouseButton::YELLOW);
  roomRun->runFor(DRAWING_CYCLES);
}

static void drawOnOnePage(CabledRoomRun* roomRun) {
  CabledStation&    alan  = roomRun->station(ALAN);
  CabledStation&    adele = roomRun->station(ADELE);
  const std::string empty = alan.ink(SPACE_OF_ALAN);
  REQUIRE(adele.ink(SPACE_OF_ALAN) == empty);

  drawLine(roomRun, ALAN, LINE_OF_ALAN_FROM, LINE_OF_ALAN_TO);
  CHECK(alan.ink(SPACE_OF_ALAN) != empty);
  CHECK(adele.ink(SPACE_OF_ALAN) == alan.ink(SPACE_OF_ALAN));

  const std::string emptyOfAdele = alan.ink(SPACE_OF_ADELE);
  drawLine(roomRun, ADELE, LINE_OF_ADELE_FROM, LINE_OF_ADELE_TO);
  CHECK(adele.ink(SPACE_OF_ADELE) != emptyOfAdele);
  CHECK(alan.ink(SPACE_OF_ADELE) == adele.ink(SPACE_OF_ADELE));
}

TEST_CASE("The web's network-telesil room puts two Alto IIs on telesil.dsk44 on the room's cable: 101 listens as Alan, 102 connects to it as Adele, and once he lets her in, the line that each one draws shows on both, ink for ink; written to build/InterimTests/network-telesil-101.png and network-telesil-102.png" * doctest::skip(WITHOUT_TELESIL_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = WebRooms::twoStationsOnTheCable("network-telesil.json");
  CabledRoomRun roomRun(room);
  connect(&roomRun, room);
  drawOnOnePage(&roomRun);
  roomRun.station(ALAN).writeScreen("network-telesil-101.png");
  roomRun.station(ADELE).writeScreen("network-telesil-102.png");
}

TEST_CASE("The network-telesil room opened from its snapshot, with the two Altos connected, needs no command: the line that each one draws shows on both" * doctest::skip(!AltoIIPROMs::present() || !std::filesystem::exists(snapshotPath()) || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = WebRooms::twoStationsOnTheCable("network-telesil.json");
  CabledRoomRun roomRun(room, RoomSnapshot(snapshotPath()));
  drawOnOnePage(&roomRun);
}

TEST_SUITE_END();
