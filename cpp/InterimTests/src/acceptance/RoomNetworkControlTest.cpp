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
#include "demos/WebRooms.hpp"
#include "input/MouseButton.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PROMS_OR_FONTS = !AltoIIPROMs::present() || !AltoFonts::present();
static const bool        WITHOUT_ROOM_PACKS     = WITHOUT_PROMS_OR_FONTS || !AltoIIDisks::goodDiabloPresent("gateway.dsk44") || !AltoIIDisks::goodDiabloPresent("network-watch.dsk");
static const bool        LONG_SKIPPED           = WITHOUT_ROOM_PACKS || !LongAcceptanceTests::requested();
static const long long   PROGRAM_CYCLES         = 120000000;
static const long long   ANSWER_CYCLES          = 60000000;
static const long long   ECHOES_CYCLES          = 15000000;
static const long long   MOUSE_CYCLES           = 3000000;
static const long long   MENU_CYCLES            = 12000000;
static const ScreenPoint GATEWAY                = { 110, 272 };
static const ScreenPoint TOP_LEVEL              = { 70, 272 };
static const ScreenPoint ECHO                   = { 213, 272 };
static const ScreenPoint ECHO_USER              = { 140, 272 };
static const ScreenPoint NAME                   = { 257, 272 };
static const ScreenPoint NAME_TO_ADDRESS        = { 160, 272 };
static const ScreenPoint BOOT                   = { 300, 272 };
static const ScreenPoint BOOT_DIR               = { 138, 272 };

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/network-control.snapshot";
}

static void clickRed(CabledRoomRun* roomRun, CabledStation* station, const ScreenPoint& point) {
  station->moveMouseTo(point);
  roomRun->runFor(MOUSE_CYCLES);
  station->press(MouseButton::RED);
  roomRun->runFor(MOUSE_CYCLES);
  station->release(MouseButton::RED);
  roomRun->runFor(MENU_CYCLES);
}

static bool comesBackAlmostWhole(const ScreenText& screen) {
  return screen.shows("100%") || screen.shows("99%") || screen.shows("98%");
}

static void watchAndControlTheGateway(CabledRoomRun* roomRun, const Room& room) {
  const ALFont   gacha10    = ALFontFile::read(AltoFonts::gacha10());
  const ALFont   helvetica8 = ALFontFile::read(AltoFonts::originalHelvetica8());
  CabledStation& control    = roomRun->station(1);
  CabledStation& watch      = roomRun->station(2);

  watch.type(WebRooms::typedBy(room.machine(2), "Start PupWatch"));
  roomRun->runUntilShown(&watch, helvetica8, "Host", PROGRAM_CYCLES);
  watch.type(WebRooms::typedBy(room.machine(2), "Address of the Gateway"));
  control.type(WebRooms::typedBy(room.machine(1), "Start GateControl"));
  roomRun->runUntilShown(&control, gacha10, "Enable", PROGRAM_CYCLES);
  clickRed(roomRun, &control, GATEWAY);
  control.type(WebRooms::typedBy(room.machine(1), "Address of the Gateway"));
  roomRun->runUntilShown(&control, gacha10, "Alto Gateway of", ANSWER_CYCLES);
  roomRun->runUntilShown(&watch, helvetica8, "gatewayInfo", ANSWER_CYCLES);

  clickRed(roomRun, &control, NAME);
  clickRed(roomRun, &control, NAME_TO_ADDRESS);
  control.type(WebRooms::typedBy(room.machine(1), "Look for a name"));
  roomRun->runUntilShown(&control, gacha10, "1#102#0", ANSWER_CYCLES);
  roomRun->runUntilShown(&watch, helvetica8, "nameLookup,Adele", ANSWER_CYCLES);
  roomRun->runUntilShown(&watch, helvetica8, "nameIs,1#102#0", ANSWER_CYCLES);

  clickRed(roomRun, &control, TOP_LEVEL);
  clickRed(roomRun, &control, BOOT);
  clickRed(roomRun, &control, BOOT_DIR);
  roomRun->runUntilShown(&control, gacha10, "Pupwatch.boot, bfn = 40", ANSWER_CYCLES);
  roomRun->runUntilShown(&watch, helvetica8, "bootDirReply", ANSWER_CYCLES);
  roomRun->runUntilShown(&control, gacha10, "bfn = 43000", ANSWER_CYCLES);
  roomRun->runFor(MENU_CYCLES);
  const std::string gatewayScreen = roomRun->station(0).writeScreen("network-control-1.png");
  const std::string controlScreen = control.writeScreen("network-control-101.png");
  const std::string watchScreen   = watch.writeScreen("network-control-102.png");
  INFO(gatewayScreen);
  INFO(controlScreen);
  INFO(watchScreen);

  clickRed(roomRun, &control, TOP_LEVEL);
  clickRed(roomRun, &control, ECHO);
  clickRed(roomRun, &control, ECHO_USER);
  control.type(WebRooms::typedBy(room.machine(1), "Address of the Gateway"));
  roomRun->runUntilShown(&watch, helvetica8, "echoMe", ANSWER_CYCLES);
  roomRun->runUntilShown(&watch, helvetica8, "iAmEcho", ANSWER_CYCLES);
  roomRun->runFor(ECHOES_CYCLES);
  control.writeScreen("network-control-echo-101.png");
  watch.writeScreen("network-control-echo-102.png");
  control.type(" ");
  roomRun->runUntilShown(&control, gacha10, "Out: ", ANSWER_CYCLES);
  CHECK(comesBackAlmostWhole(ScreenText(control.frameBuffer(), gacha10)));
}

TEST_CASE("The web's network-control room, with the commands it gives each Alto: once the Gateway is in operation, GateControl on 101 shows its state, finds Adele, lists its boot files and gets back its echoes, all or but for one or two that the cable loses in a collision, and PupWatch on 102 shows the packets of each question and its answer; written to build/InterimTests/network-control-1.png, network-control-101.png and network-control-102.png (gatecontrol.bravo!1, Pupwatch.bravo!4)" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room      room = WebRooms::room("network-control.json");
  CabledRoomRun   roomRun(room);
  GatewayOperator gatewayOperator(&roomRun, &roomRun.station(0));
  gatewayOperator.installTheOS();
  gatewayOperator.runTheGateway();
  watchAndControlTheGateway(&roomRun, room);
}

TEST_CASE("The network-control room opened from its snapshot, with the Gateway in operation, needs only PupWatch and GateControl to show the Gateway's packets" * doctest::skip(WITHOUT_PROMS_OR_FONTS || !std::filesystem::exists(snapshotPath()))) {
  const Room    room = WebRooms::room("network-control.json");
  CabledRoomRun roomRun(room, RoomSnapshot(snapshotPath()));
  watchAndControlTheGateway(&roomRun, room);
}

TEST_SUITE_END();
