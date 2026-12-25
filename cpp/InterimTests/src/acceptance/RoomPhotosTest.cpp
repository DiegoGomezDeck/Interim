#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/WebRooms.hpp"
#include "input/MouseButton.hpp"

#include <algorithm>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_ROOM_PACKS    = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("alto-boots.dsk44") || !AltoIIDisks::goodDiabloPresent("IFS.dsk") || !AltoIIDisks::tridentPresent("ivy.dsk300");
static const long long   KEY_CYCLES            = 6000000;
static const long long   ANSWER_CYCLES         = 30000000;
static const long long   EXECUTIVE_CYCLES      = 60000000;
static const long long   IFS_START_CYCLES      = 700000000;
static const long long   OPEN_CYCLES           = 60000000;
static const long long   SMALL_PICTURE_CYCLES  = 90000000;
static const long long   LARGE_PICTURE_CYCLES  = 240000000;
static const int         IVY                   = 0;
static const int         ALAN                  = 1;
static const ScreenArea  SKY                   = { 10, 230, 45, 45 };
static const ScreenArea  GRASS                 = { 400, 500, 45, 45 };
static const ScreenArea  WINDOWS_LARGE         = { 440, 220, 50, 150 };
static const ScreenPoint ABOVE_THE_WINDOWS     = { 330, 130 };
static const ScreenPoint BELOW_THE_WINDOWS     = { 520, 320 };
static const ScreenArea  CHEEK_OF_THE_MANDRILL = { 200, 200, 45, 45 };
static const ScreenArea  NOSE_OF_THE_MANDRILL  = { 270, 180, 30, 30 };

static void type(CabledRoomRun* roomRun, const Room& room, int machine, const std::string& label, long long cycles) {
  roomRun->station(machine).type(WebRooms::typedBy(room.machine(machine), label));
  roomRun->runFor(cycles);
}

static void press(CabledRoomRun* roomRun, const std::string& key, long long cycles) {
  roomRun->station(ALAN).type(key);
  roomRun->runFor(cycles);
}

static double blackness(CabledRoomRun* roomRun, const ScreenArea& area) {
  const std::string ink = roomRun->station(ALAN).ink(area);
  return (double) std::count(ink.begin(), ink.end(), '#') / (double) ink.size();
}

static void dragOverTheWindows(CabledRoomRun* roomRun) {
  CabledStation& alto = roomRun->station(ALAN);
  alto.moveMouseTo(ABOVE_THE_WINDOWS);
  roomRun->runFor(KEY_CYCLES);
  alto.press(MouseButton::RED);
  roomRun->runFor(KEY_CYCLES);
  alto.moveMouseTo(BELOW_THE_WINDOWS);
  roomRun->runFor(KEY_CYCLES);
  alto.release(MouseButton::RED);
  roomRun->runFor(SMALL_PICTURE_CYCLES);
}

static void startIvyAndShowAIS(CabledRoomRun* roomRun, const Room& room) {
  roomRun->runFor(EXECUTIVE_CYCLES);
  type(roomRun, room, IVY, "Set the date", ANSWER_CYCLES);
  type(roomRun, room, IVY, "A date near 1984", ANSWER_CYCLES);
  type(roomRun, room, IVY, "Time zone", EXECUTIVE_CYCLES);
  type(roomRun, room, IVY, "Start IFS", KEY_CYCLES);
  type(roomRun, room, ALAN, "Start ShowAIS", IFS_START_CYCLES);
  type(roomRun, room, ALAN, "Address of Ivy", ANSWER_CYCLES);
  type(roomRun, room, ALAN, "User name", ANSWER_CYCLES);
  type(roomRun, room, ALAN, "Password", ANSWER_CYCLES);
}

TEST_CASE("The web's network-photos room, with the commands it gives each Alto, shows with ShowAIS the photographs of the IFS file server Ivy: the building of PARC under a light sky, its windows closer when marked with the mouse, its negative, and then a mandrill; written to build/InterimTests/network-photos-parc.png, network-photos-windows.png and network-photos-mandrill.png" * doctest::skip(WITHOUT_ROOM_PACKS || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = WebRooms::room("network-photos.json");
  CabledRoomRun roomRun(room);
  startIvyAndShowAIS(&roomRun, room);

  type(&roomRun, room, ALAN, "The building of PARC, small", OPEN_CYCLES);
  press(&roomRun, "p", SMALL_PICTURE_CYCLES);
  roomRun.station(ALAN).writeScreen("network-photos-parc.png");
  CHECK(blackness(&roomRun, SKY) < 0.1);
  CHECK(blackness(&roomRun, GRASS) > 0.8);

  press(&roomRun, "z", KEY_CYCLES);
  dragOverTheWindows(&roomRun);
  roomRun.station(ALAN).writeScreen("network-photos-windows.png");
  CHECK(blackness(&roomRun, WINDOWS_LARGE) < 0.3);

  press(&roomRun, "p", SMALL_PICTURE_CYCLES);
  press(&roomRun, "i", ANSWER_CYCLES);
  CHECK(blackness(&roomRun, SKY) > 0.9);
  CHECK(blackness(&roomRun, GRASS) < 0.2);

  press(&roomRun, "i", ANSWER_CYCLES);
  press(&roomRun, "q", ANSWER_CYCLES);
  type(&roomRun, room, ALAN, "A mandrill", OPEN_CYCLES);
  press(&roomRun, "p", LARGE_PICTURE_CYCLES);
  roomRun.station(ALAN).writeScreen("network-photos-mandrill.png");
  CHECK(blackness(&roomRun, NOSE_OF_THE_MANDRILL) > blackness(&roomRun, CHEEK_OF_THE_MANDRILL) + 0.2);
}

TEST_SUITE_END();
