#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/GatewayOperator.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "acceptance/WebRooms.hpp"
#include "input/MouseButton.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_ROOM_PACKS = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::present("diag.dsk") || !AltoIIDisks::goodDiabloPresent("gateway.dsk44");
static const bool      LONG_SKIPPED       = WITHOUT_ROOM_PACKS || !LongAcceptanceTests::requested();
static const long long DATE_CYCLES        = 30000000;
static const long long ZONE_CYCLES        = 20000000;
static const long long SET_CYCLES         = 40000000;
static const long long MENU_CYCLES        = 12000000;
static const long long WINDOW_CYCLES      = 30000000;
static const long long MOUSE_CYCLES       = 2000000;
static const long long SET_TIME_CYCLES    = 50000000;
static const long long SCREEN_CYCLES      = 1000000;

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/time-server.snapshot";
}

static const ScreenPoint INACTIVE_MENU    = { 50, 400 };
static const ScreenPoint TIME_SERVER_ITEM = { 60, 293 };
static const ScreenPoint USE_CURRENT      = { 65, 232 };

static void setTheDate(CabledRoomRun* roomRun, CabledStation* gateway, const Room& room) {
  gateway->type(WebRooms::typedBy(room.machine(0), "Set the date"));
  roomRun->runFor(DATE_CYCLES);
  gateway->type(WebRooms::typedBy(room.machine(0), "The date"));
  roomRun->runFor(ZONE_CYCLES);
  gateway->type(WebRooms::typedBy(room.machine(0), "Time zone"));
  roomRun->runFor(SET_CYCLES);
}

static void moveMouseTo(CabledRoomRun* roomRun, CabledStation* gateway, const ScreenPoint& point) {
  gateway->moveMouseTo(point);
  roomRun->runFor(MOUSE_CYCLES);
}

static void chooseTimeServerInTheInactiveMenu(CabledRoomRun* roomRun, CabledStation* gateway) {
  moveMouseTo(roomRun, gateway, INACTIVE_MENU);
  gateway->press(MouseButton::YELLOW);
  roomRun->runFor(MENU_CYCLES);
  moveMouseTo(roomRun, gateway, TIME_SERVER_ITEM);
  gateway->release(MouseButton::YELLOW);
  roomRun->runFor(WINDOW_CYCLES);
}

static void clickUseCurrent(CabledRoomRun* roomRun, CabledStation* gateway) {
  moveMouseTo(roomRun, gateway, USE_CURRENT);
  gateway->press(MouseButton::RED);
  roomRun->runFor(MOUSE_CYCLES);
  gateway->release(MouseButton::RED);
  roomRun->runFor(WINDOW_CYCLES);
}

TEST_CASE("The web's time-server room lets station 101 set its date from the Mesa Alto Gateway once UseCurrent is clicked in the Gateway's Time Server window, and learn from it that its net is 1 (ClockAlto.mesa!1 TimeIsKnown, PupTimeServerCold.mesa!1 UseCurrentTime; Executive User's Guide, SetTime.~)" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const ALFont   gacha12 = ALFontFile::read(AltoFonts::gacha12VeryThin());
  const Room     room    = WebRooms::room("time-server.json");
  CabledRoomRun  roomRun(room);
  CabledStation& gateway = roomRun.station(0);
  CabledStation& station = roomRun.station(1);
  GatewayOperator gatewayOperator(&roomRun, &gateway);
  gatewayOperator.installTheOS();
  setTheDate(&roomRun, &gateway, room);
  gatewayOperator.runTheGateway();
  chooseTimeServerInTheInactiveMenu(&roomRun, &gateway);
  clickUseCurrent(&roomRun, &gateway);
  CHECK(ScreenText(station.frameBuffer(), gacha12).shows("Alto 0#101#"));
  station.type(WebRooms::typedBy(room.machine(1), "Ask for the time"));
  roomRun.runFor(SET_TIME_CYCLES);
  const std::string gatewayScreen = gateway.writeScreen("time-server-gateway.png");
  const std::string stationScreen = station.writeScreen("time-server-101.png");
  INFO(gatewayScreen);
  INFO(stationScreen);
  const ScreenText shown(station.frameBuffer(), gacha12);
  CHECK(shown.shows("Date and time set to 22-Dec-82"));
  CHECK(shown.shows("Alto 1#101#"));
}

TEST_CASE("The time-server room opened from its snapshot, made once UseCurrent was clicked at the Gateway, needs only SetTime at station 101's Executive to end the demo: it answers the date and the header, which said Alto 0#101#, says Alto 1#101#" * doctest::skip(!AltoIIPROMs::present() || !AltoFonts::present() || !std::filesystem::exists(snapshotPath()))) {
  const ALFont   gacha12 = ALFontFile::read(AltoFonts::gacha12VeryThin());
  const Room     room    = WebRooms::room("time-server.json");
  CabledRoomRun  roomRun(room, RoomSnapshot(snapshotPath()));
  CabledStation& station = roomRun.station(1);
  roomRun.runFor(SCREEN_CYCLES);
  CHECK(ScreenText(station.frameBuffer(), gacha12).shows("Alto 0#101#"));
  station.type(WebRooms::typedBy(room.machine(1), "Ask for the time"));
  roomRun.runFor(SET_TIME_CYCLES);
  const ScreenText shown(station.frameBuffer(), gacha12);
  CHECK(shown.shows("Date and time set to 22-Dec-82"));
  CHECK(shown.shows("Alto 1#101#"));
}

TEST_SUITE_END();
