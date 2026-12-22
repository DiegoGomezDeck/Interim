#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/GatewayOperator.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/PackFileWords.hpp"
#include "acceptance/WebRooms.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_ROOM_PACKS = !AltoIIPROMs::present() || !AltoIIDisks::present("diag.dsk") || !AltoIIDisks::goodDiabloPresent("gateway.dsk44");
static const bool      LONG_SKIPPED       = WITHOUT_ROOM_PACKS || !LongAcceptanceTests::requested();
static const long long DELETE_CYCLES      = 30000000;
static const long long FTP_CYCLES         = 80000000;
static const long long CONNECT_CYCLES     = 60000000;
static const long long CONFIRM_CYCLES     = 40000000;
static const long long RETRIEVE_CYCLES    = 60000000;

TEST_CASE("The web's network-names room puts the Mesa Alto Gateway of 21-Jun-82 and two Alto IIs on diag.dsk, stations 101 and 102, on the room's cable: with the Gateway in operation, DIAG.CM deleted on 101 and Ftp on both, the name Adele typed at 101's FTP User instead of 102# opens the connection, as the Gateway finds it in its Pup-Network.directory, and Retrieve DIAG.CM brings the file of station 102, word for word; written to build/InterimTests/network-names-gateway.png, network-names-101.png and network-names-102.png" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun   roomRun(WebRooms::room("network-names.json"));
  CabledStation&  gateway = roomRun.station(0);
  CabledStation&  alan    = roomRun.station(1);
  CabledStation&  adele   = roomRun.station(2);
  GatewayOperator gatewayOperator(&roomRun, &gateway);
  gatewayOperator.installTheOS();
  gatewayOperator.runTheGateway();
  alan.type("Delete DIAG.CM\r");
  roomRun.runFor(DELETE_CYCLES);
  REQUIRE(PackFileWords::of(alan.pack(), "DIAG.CM").empty());
  alan.type("Ftp\r");
  adele.type("Ftp\r");
  roomRun.runFor(FTP_CYCLES);
  alan.type("Adele\r");
  roomRun.runFor(CONNECT_CYCLES);
  alan.type("Retrieve DIAG.CM\r");
  roomRun.runFor(CONFIRM_CYCLES);
  alan.type("\r");
  roomRun.runFor(RETRIEVE_CYCLES);
  const std::string gatewayScreen = gateway.writeScreen("network-names-gateway.png");
  const std::string alanScreen    = alan.writeScreen("network-names-101.png");
  const std::string adeleScreen   = adele.writeScreen("network-names-102.png");
  INFO(gatewayScreen);
  INFO(alanScreen);
  INFO(adeleScreen);
  CHECK(PackFileWords::of(alan.pack(), "DIAG.CM").size() == 1330);
  CHECK(PackFileWords::of(alan.pack(), "DIAG.CM") == PackFileWords::of(adele.pack(), "DIAG.CM"));
}

TEST_SUITE_END();
