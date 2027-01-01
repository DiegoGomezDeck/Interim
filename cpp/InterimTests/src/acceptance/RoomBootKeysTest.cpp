#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/GatewayOperator.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "input/PacedInput.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_PROMS   = !AltoIIPROMs::present();
static const bool      WITHOUT_GATEWAY = WITHOUT_PROMS || !AltoFonts::present() || !AltoIIDisks::goodDiabloPresent("gateway-display-off.dsk44");
static const bool      LONG_SKIPPED    = WITHOUT_GATEWAY || !LongAcceptanceTests::requested();
static const long long SECOND_CYCLES   = 5880000;
static const long long NET_EXEC_CYCLES = 120000000;

static const std::string GATEWAY_AND_NEW_ALTO = "{\"machines\": ["
                                                "{\"label\": \"Gateway\", \"controlRAM\": \"3K\", \"hostAddress\": \"1\", \"drive0\": \"disks/diablo/good/gateway-display-off.dsk44\"}, "
                                                "{\"label\": \"New Alto\", \"hostAddress\": \"101\", \"bootKeys\": [\"BS\", \"QUOTE\"], \"drive0\": null}]}";

static bool holdsBootKeys(CabledStation* station) {
  return !station->session()->input()->isAtRest();
}

TEST_CASE("An Alto that boots with only BS held down lets go of it in its first microcycles, as its microcode reads it there, and one with quote too holds both while no Breath of Life arrives (AltoIICode3.mu Q7, EtherBoot; EtherBootLoader.asm)" * doctest::skip(WITHOUT_PROMS)) {
  const Room    room = RoomJSON::read("waiting.json", "{\"machines\": ["
                                                      "{\"label\": \"DMT\", \"hostAddress\": \"101\", \"bootKeys\": [\"BS\"], \"drive0\": null}, "
                                                      "{\"label\": \"NetExec\", \"hostAddress\": \"102\", \"bootKeys\": [\"BS\", \"QUOTE\"], \"drive0\": null}]}");
  CabledRoomRun roomRun(room);
  CHECK(holdsBootKeys(&roomRun.station(0)));
  CHECK(holdsBootKeys(&roomRun.station(1)));
  roomRun.runFor(SECOND_CYCLES);
  CHECK_FALSE(holdsBootKeys(&roomRun.station(0)));
  CHECK(holdsBootKeys(&roomRun.station(1)));
}

TEST_CASE("An Alto with no pack that a room boots with BS and quote held down waits for the Gateway to come up, gets NetExec from it, lets go of the keys and types nothing with them (build/InterimTests/boot-keys-netexec.png; NETEXEC.TTY of January 12, 1980)" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const ALFont    gacha10 = ALFontFile::read(AltoFonts::gacha10());
  const Room      room    = RoomJSON::read("new-alto.json", GATEWAY_AND_NEW_ALTO);
  CabledRoomRun   roomRun(room);
  CabledStation&  newAlto = roomRun.station(1);
  GatewayOperator gatewayOperator(&roomRun, &roomRun.station(0));
  gatewayOperator.installTheOS();
  CHECK(holdsBootKeys(&newAlto));
  gatewayOperator.runTheGateway();
  roomRun.runUntilShown(&newAlto, gacha10, "BCPL Net Executive/13", NET_EXEC_CYCLES);
  CHECK_FALSE(holdsBootKeys(&newAlto));
  INFO(newAlto.writeScreen("boot-keys-netexec.png"));
  newAlto.type("?");
  roomRun.runUntilShown(&newAlto, gacha10, "What.boot", NET_EXEC_CYCLES);
}

TEST_SUITE_END();
