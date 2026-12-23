#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/WebRooms.hpp"
#include "input/AltoKey.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool       WITHOUT_NONPROG_PACK = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("nonprog.dsk");
static const long long  EXECUTIVE_CYCLE      = 80000000;
static const long long  LISTENING_CYCLE      = 120000000;
static const long long  CONNECTED_CYCLE      = 170000000;
static const long long  GREETED_CYCLE        = 185000000;
static const long long  ANSWERED_CYCLE       = 200000000;
static const ScreenArea CONVERSATION         = { 0, 84, 606, 60 };

static void typeLine(CabledStation& station, const std::string& text) {
  station.type(text + "\r");
  station.session()->input()->pacer()->keyDown(AltoKey::LF);
  station.session()->input()->pacer()->keyUp(AltoKey::LF);
}

TEST_CASE("The web's network-chat room puts two Alto IIs on nonprog.dsk on the room's cable as stations 101 and 102: Chat/S/E on 102 listens as a Pup Telnet server, Chat/E/N 102'# on 101 connects to it, and the line typed on each one, ended with RETURN and LF, shows on both, ink for ink; written to build/InterimTests/network-chat-101.png and network-chat-102.png (Alto Subsystems, Chat, 3)" * doctest::skip(WITHOUT_NONPROG_PACK) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = WebRooms::twoStationsOnTheCable("network-chat.json");
  CabledRoomRun  roomRun(room);
  CabledStation& caller   = roomRun.station(0);
  CabledStation& listener = roomRun.station(1);
  roomRun.runUntil(EXECUTIVE_CYCLE);
  listener.type(WebRooms::typedBy(room.machine(1), "Wait for the call"));
  roomRun.runUntil(LISTENING_CYCLE);
  caller.type(WebRooms::typedBy(room.machine(0), "Call 102"));
  roomRun.runUntil(CONNECTED_CYCLE);
  const std::string silence = caller.ink(CONVERSATION);
  CHECK(listener.ink(CONVERSATION) == silence);
  typeLine(caller, "Hello from 101");
  roomRun.runUntil(GREETED_CYCLE);
  const std::string greeting = caller.ink(CONVERSATION);
  CHECK(greeting != silence);
  CHECK(listener.ink(CONVERSATION) == greeting);
  typeLine(listener, "Hello from 102");
  roomRun.runUntil(ANSWERED_CYCLE);
  const std::string answer         = listener.ink(CONVERSATION);
  const std::string callerScreen   = caller.writeScreen("network-chat-101.png");
  const std::string listenerScreen = listener.writeScreen("network-chat-102.png");
  INFO(callerScreen);
  INFO(listenerScreen);
  CHECK(answer != greeting);
  CHECK(caller.ink(CONVERSATION) == answer);
}

TEST_SUITE_END();
