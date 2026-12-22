#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/WebRooms.hpp"
#include "input/MouseButton.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_ROOM_PACKS     = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::present("diag.dsk") || !AltoIIDisks::goodDiabloPresent("gateway.dsk44");
static const bool      LONG_SKIPPED           = WITHOUT_ROOM_PACKS || !LongAcceptanceTests::requested();
static const long long INSTALL_CYCLE          = 60000000;
static const long long LONG_DIALOG_CYCLE      = 90000000;
static const long long USER_NAME_CYCLE        = 160000000;
static const long long DISK_NAME_CYCLE        = 210000000;
static const long long PASSWORD_CYCLE         = 260000000;
static const long long GATEWAY_SET_TIME_CYCLE = 380000000;
static const long long DATE_CYCLE             = 410000000;
static const long long ZONE_CYCLE             = 430000000;
static const long long RUN_MESA_CYCLE         = 470000000;
static const long long IN_OPERATION_CYCLE     = 1150000000;
static const long long MENU_CYCLES            = 12000000;
static const long long WINDOW_CYCLES          = 30000000;
static const long long MOUSE_CYCLES           = 2000000;
static const long long SET_TIME_CYCLES        = 50000000;

static void installTheOS(CabledRoomRun* roomRun, CabledStation* gateway) {
  roomRun->runUntil(INSTALL_CYCLE);
  gateway->type("Install\r");
  roomRun->runUntil(LONG_DIALOG_CYCLE);
  gateway->type("n");
  roomRun->runUntil(USER_NAME_CYCLE);
  gateway->type("museum\r");
  roomRun->runUntil(DISK_NAME_CYCLE);
  gateway->type("Gateway\r");
  roomRun->runUntil(PASSWORD_CYCLE);
  gateway->type("n");
}

static void startTheGatewayOnADate(CabledRoomRun* roomRun, CabledStation* gateway) {
  roomRun->runUntil(GATEWAY_SET_TIME_CYCLE);
  gateway->type("SetTime/mz\r");
  roomRun->runUntil(DATE_CYCLE);
  gateway->type("22-Dec-82 12:00\r");
  roomRun->runUntil(ZONE_CYCLE);
  gateway->type("-1\r");
  roomRun->runUntil(RUN_MESA_CYCLE);
  gateway->type("RunMesa Gateway\r");
  roomRun->runUntil(IN_OPERATION_CYCLE);
}

static void moveMouseTo(CabledRoomRun* roomRun, CabledStation* gateway, int x, int y) {
  gateway->moveMouseTo(x, y);
  roomRun->runFor(MOUSE_CYCLES);
}

static void chooseTimeServerInTheInactiveMenu(CabledRoomRun* roomRun, CabledStation* gateway) {
  moveMouseTo(roomRun, gateway, 50, 400);
  gateway->press(MouseButton::YELLOW);
  roomRun->runFor(MENU_CYCLES);
  moveMouseTo(roomRun, gateway, 60, 293);
  gateway->release(MouseButton::YELLOW);
  roomRun->runFor(WINDOW_CYCLES);
}

static void clickUseCurrent(CabledRoomRun* roomRun, CabledStation* gateway) {
  moveMouseTo(roomRun, gateway, 65, 232);
  gateway->press(MouseButton::RED);
  roomRun->runFor(MOUSE_CYCLES);
  gateway->release(MouseButton::RED);
  roomRun->runFor(WINDOW_CYCLES);
}

TEST_CASE("The web's time-server room puts the Mesa Alto Gateway of 21-Jun-82, host 1 of net 1, and an Alto II on diag.dsk, station 101, on the room's cable: once the Gateway, started on 22-Dec-82 12:00, has UseCurrent clicked in its Time Server window, without which its clock does not count as known (ClockAlto.mesa!1 TimeIsKnown, PupTimeServerCold.mesa!1 UseCurrentTime), SetTime at station 101's Executive sets the date it answers and the header, which said Alto 0#101#, the net it does not know, says Alto 1#101# (Executive User's Guide, SetTime.~); written to build/InterimTests/time-server-gateway.png and time-server-101.png" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const ALFont   gacha12 = ALFontFile::read(AltoFonts::gacha12VeryThin());
  CabledRoomRun  roomRun(WebRooms::room("time-server.json"));
  CabledStation& gateway = roomRun.station(0);
  CabledStation& station = roomRun.station(1);
  installTheOS(&roomRun, &gateway);
  startTheGatewayOnADate(&roomRun, &gateway);
  chooseTimeServerInTheInactiveMenu(&roomRun, &gateway);
  clickUseCurrent(&roomRun, &gateway);
  CHECK(ScreenText(station.frameBuffer(), gacha12).shows("Alto 0#101#"));
  station.type("SetTime\r");
  roomRun.runFor(SET_TIME_CYCLES);
  const std::string gatewayScreen = gateway.writeScreen("time-server-gateway.png");
  const std::string stationScreen = station.writeScreen("time-server-101.png");
  INFO(gatewayScreen);
  INFO(stationScreen);
  const ScreenText shown(station.frameBuffer(), gacha12);
  CHECK(shown.shows("Date and time set to 22-Dec-82"));
  CHECK(shown.shows("Alto 1#101#"));
}

TEST_SUITE_END();
