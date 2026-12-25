#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/GatewayOperator.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/WebRooms.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"

#include <algorithm>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool       WITHOUT_ROOM_PACKS  = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::present("diag.dsk") || !AltoIIDisks::goodDiabloPresent("messenger.dsk") || !AltoIIDisks::goodDiabloPresent("gateway-display-off.dsk44");
static const bool       LONG_SKIPPED        = WITHOUT_ROOM_PACKS || !LongAcceptanceTests::requested();
static const long long  NET_EXEC_CYCLES     = 60000000;
static const long long  BOOT_SERVER_CYCLES  = 20000000;
static const long long  MESSENGER_CYCLES    = 60000000;
static const long long  WAKE_CYCLES         = 200000000;
static const long long  ANSWER_CYCLES       = 40000000;
static const long long  LINE_CYCLES         = 80000000;
static const long long  SHOWN_CYCLES        = 200000000;
static const ScreenArea MESSAGES            = { 0, 100, 606, 700 };
static const int        LEAST_MESSAGE_INK   = 1000;
static const int        DARK_SCREEN_INK     = 100000;

static void typeAndWait(CabledRoomRun* roomRun, int machine, const std::string& text, long long cycles) {
  roomRun->station(machine).type(text);
  roomRun->runFor(cycles);
}

static long long messageInk(CabledStation* station) {
  const std::string ink = station->ink(MESSAGES);
  return std::count(ink.begin(), ink.end(), '#');
}

static bool showsAMessage(CabledStation* station) {
  const long long ink = messageInk(station);
  return ink > LEAST_MESSAGE_INK && ink < DARK_SCREEN_INK;
}

static void sendMessage(CabledRoomRun* roomRun, const Room& room, int machine, const std::string& to, const std::string& from, const std::string& message, long long connectCycles) {
  typeAndWait(roomRun, machine, WebRooms::typedBy(room.machine(machine), to), connectCycles);
  typeAndWait(roomRun, machine, WebRooms::typedBy(room.machine(machine), from), ANSWER_CYCLES);
  typeAndWait(roomRun, machine, WebRooms::typedBy(room.machine(machine), message), LINE_CYCLES);
  typeAndWait(roomRun, machine, "\r", SHOWN_CYCLES);
}

TEST_CASE("The web's network-messenger room, with the commands it gives each Alto, has the Gateway in operation, and Alan, who loads Messenger from it, wakes the Alto of Adele, asleep in the memory test, with a message that goes by on her screen, and gets her answer on his; written to build/InterimTests/network-messenger-101.png and -102.png" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room      room    = WebRooms::room("network-messenger.json");
  const ALFont    gacha10 = ALFontFile::read(AltoFonts::gacha10());
  CabledRoomRun   roomRun(room);
  GatewayOperator gatewayOperator(&roomRun, &roomRun.station(0));
  gatewayOperator.installTheOS();
  gatewayOperator.runTheGateway();
  CabledStation& alan  = roomRun.station(1);
  CabledStation& adele = roomRun.station(2);
  adele.type(WebRooms::typedBy(room.machine(2), "Leave the Alto asleep"));
  alan.type(WebRooms::typedBy(room.machine(1), "Start NetExec"));
  roomRun.runUntilShown(&alan, gacha10, "BCPL Net Executive/13", NET_EXEC_CYCLES);
  roomRun.runFor(BOOT_SERVER_CYCLES);
  typeAndWait(&roomRun, 1, WebRooms::typedBy(room.machine(1), "Load Messenger"), MESSENGER_CYCLES);
  sendMessage(&roomRun, room, 1, "Call Adele", "Sign it", "Write the message", WAKE_CYCLES);
  const std::string adeleScreen = adele.writeScreen("network-messenger-102.png");
  INFO(adeleScreen);
  CHECK(showsAMessage(&adele));
  CHECK(!showsAMessage(&alan));
  sendMessage(&roomRun, room, 2, "Call Alan", "Sign the answer", "Write the answer", ANSWER_CYCLES);
  const std::string alanScreen = alan.writeScreen("network-messenger-101.png");
  INFO(alanScreen);
  CHECK(showsAMessage(&alan));
}

TEST_SUITE_END();
