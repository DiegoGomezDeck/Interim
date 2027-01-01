#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/AltoIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/GatewayOperator.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LaurelUser.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "acceptance/UprightSheet.hpp"
#include "demos/WebRooms.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/HardwareNoiseSinkSpy.hpp"
#include "files/PackFileWords.hpp"
#include "input/MouseButton.hpp"
#include "session/PrintTray.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_CABLED_PACKS = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("office.dsk") || !AltoIIDisks::goodDiabloPresent("gateway.dsk44") || !AltoIIDisks::goodDiabloPresent("IFS.dsk") || !AltoIIDisks::tridentPresent("ivy.dsk300");
static const bool        WITHOUT_ROOM_PACKS   = WITHOUT_CABLED_PACKS || !AltoIIDisks::goodDiabloPresent("spruce-server-1.dsk") || !AltoIPROMs::present() || !AltoIIDisks::goodDiabloPresent("gypsy.dsk");
static const bool        LONG_SKIPPED         = WITHOUT_ROOM_PACKS || !LongAcceptanceTests::requested();
static const int         GATEWAY              = 0;
static const int         IVY                  = 1;
static const int         ALAN                 = 2;
static const int         ADELE                = 3;
static const int         SPRUCE               = 4;
static const int         GYPSY                = 5;
static const long long   ANSWER_CYCLES        = 30000000;
static const long long   EXECUTIVE_CYCLES     = 50000000;
static const long long   LAUREL_CYCLES        = 540000000;
static const long long   MAIL_CHECK_CYCLES    = 60000000;
static const int         CHECKS_IN_6_MINUTES  = 36;
static const long long   CLICK_CYCLES         = 3000000;
static const long long   PAGE_CYCLES          = 100000000;
static const long long   HYTYPE_CYCLES        = 200000000;
static const long long   GYPSY_PAGE_CYCLES    = 180000000;
static const long long   TUNE_CYCLES          = 60000000;
static const long long   REPORT_CYCLES        = 360000000;
static const ScreenPoint FIND                 = { 34, 224 };
static const ScreenPoint FETCH                = { 34, 140 };
static const ScreenPoint FILE_IT              = { 432, 66 };
static const ScreenPoint PRINTER              = { 432, 66 };
static const ScreenPoint START                = { 432, 66 };

static std::string snapshotPath(const std::string& name) {
  return InterimResources::folder() + "/restricted/snapshots/" + name + ".snapshot";
}

static bool cannotOpen(const std::string& snapshotName) {
  return !AltoIIPROMs::present() || !AltoIPROMs::present() || !std::filesystem::exists(snapshotPath(snapshotName)) || !LongAcceptanceTests::requested();
}

static void type(CabledRoomRun* roomRun, const Room& room, int station, const std::string& command) {
  roomRun->station(station).type(WebRooms::typedBy(room.machine(station), command));
}

static void openTheOffice(CabledRoomRun* roomRun, const Room& room) {
  GatewayOperator gatewayOperator(roomRun, &roomRun->station(GATEWAY));
  gatewayOperator.installTheOS();
  type(roomRun, room, IVY, "Set the date");
  type(roomRun, room, ALAN, "Sign in");
  type(roomRun, room, ADELE, "Sign in");
  type(roomRun, room, SPRUCE, "Start the print server");
  type(roomRun, room, GYPSY, "Answer the date");
  roomRun->runFor(ANSWER_CYCLES);
  type(roomRun, room, IVY, "A date near 1984");
  type(roomRun, room, ALAN, "User name");
  type(roomRun, room, ADELE, "User name");
  roomRun->runFor(ANSWER_CYCLES);
  type(roomRun, room, IVY, "Time zone");
  type(roomRun, room, ALAN, "Password");
  type(roomRun, room, ADELE, "Password");
  type(roomRun, room, GYPSY, "Gypsy");
  roomRun->runFor(EXECUTIVE_CYCLES);
  type(roomRun, room, IVY, "Start IFS");
  gatewayOperator.runTheGateway();
  type(roomRun, room, ALAN, "Start Laurel");
  type(roomRun, room, ADELE, "Start Laurel");
  roomRun->runFor(LAUREL_CYCLES);
}

static void waitForTheTune(CabledRoomRun* roomRun, const AudioSinkSpy& loudspeaker) {
  for (int check = 0; check < CHECKS_IN_6_MINUTES && loudspeaker.samples().empty(); check++) {
    roomRun->runFor(MAIL_CHECK_CYCLES);
  }
}

static void click(CabledRoomRun* roomRun, int station, const ScreenPoint& point, long long cycles) {
  CabledStation& alto = roomRun->station(station);
  alto.moveMouseTo(point);
  roomRun->runFor(CLICK_CYCLES);
  alto.press(MouseButton::RED);
  roomRun->runFor(CLICK_CYCLES);
  alto.release(MouseButton::RED);
  roomRun->runFor(cycles);
}

static void writeAPageInGypsy(CabledRoomRun* roomRun) {
  click(roomRun, GYPSY, FIND, PAGE_CYCLES);
  click(roomRun, GYPSY, FETCH, PAGE_CYCLES);
  roomRun->station(GYPSY).type("No cable reaches this Alto.");
  roomRun->runFor(ANSWER_CYCLES);
  click(roomRun, GYPSY, FILE_IT, PAGE_CYCLES);
  click(roomRun, GYPSY, PRINTER, PAGE_CYCLES);
  click(roomRun, GYPSY, START, HYTYPE_CYCLES);
}

static void writeScreens(CabledRoomRun* roomRun, const Room& room) {
  for (int station = 0; station < room.size(); station++) {
    roomRun->station(station).writeScreen("network-office-" + std::to_string(station) + ".png");
  }
}

static void sendHearAndPrintALetter(CabledRoomRun* roomRun, const Room& room) {
  AudioSinkSpy loudspeaker;
  LaurelUser   alan(roomRun, &roomRun->station(ALAN));
  LaurelUser   adele(roomRun, &roomRun->station(ADELE));
  roomRun->station(ADELE).session()->connectAudioSink(&loudspeaker);
  alan.deliver("Lunch", "Adele", "Hello Adele, this is Alan.");
  waitForTheTune(roomRun, loudspeaker);
  CHECK_FALSE(loudspeaker.samples().empty());
  adele.readNewMail();
  adele.hardcopy();
  writeAPageInGypsy(roomRun);
  writeScreens(roomRun, room);
  CHECK(PackFileWords::bytesOf(roomRun->station(ADELE).pack(), "Active.mail").find("Hello Adele, this is Alan.") != std::string::npos);
  CHECK(roomRun->station(SPRUCE).session()->printTray().pages() == 2);
  const PrintTray& hytype = roomRun->station(GYPSY).session()->printTray();
  REQUIRE(hytype.pages() == 1);
  CHECK(UprightSheet(hytype.page(0)).linesOfText() == 1);
}

TEST_CASE("The web's network-office room carries a letter from Alan to Adele, whose loudspeaker plays the NewMailTune of her Laurel.Profile when Laurel finds it, and Laurel's Hardcopy prints it on the Dover of the host 4 that the profile names: two sheets, the letter and Spruce's break page; the Gypsy beside them, with no cable, prints its page on its HyType; written to build/InterimTests/network-office-0.png to network-office-5.png" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = WebRooms::room("network-office.json");
  CabledRoomRun roomRun(room);
  openTheOffice(&roomRun, room);
  sendHearAndPrintALetter(&roomRun, room);
}

TEST_CASE("The network-office room opened from its snapshot, with the servers in operation, Laurel open for Alan and Adele and Gypsy at its File Cabinet, needs only the letter: Alan writes it, Adele hears it come and prints it, and Gypsy prints its page" * doctest::skip(cannotOpen("network-office")) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = WebRooms::room("network-office.json");
  CabledRoomRun roomRun(room, RoomSnapshot(snapshotPath("network-office")));
  sendHearAndPrintALetter(&roomRun, room);
}

TEST_CASE("The network-office room opened from its snapshot at work goes on with nobody at the keys: Alan's command file prints on the Dover, Adele's loudspeaker plays within the first 40 seconds, when his letter comes, and Gypsy types a page on its HyType before the tune and rests" * doctest::skip(cannotOpen("network-office-busy")) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room           room = WebRooms::room("network-office.json");
  CabledRoomRun        roomRun(room, RoomSnapshot(snapshotPath("network-office-busy")));
  AudioSinkSpy         loudspeaker;
  HardwareNoiseSinkSpy hytype;
  roomRun.station(ADELE).session()->connectAudioSink(&loudspeaker);
  roomRun.station(GYPSY).session()->connectNoises(&hytype);
  const int dover = roomRun.station(SPRUCE).session()->printTray().pages();
  roomRun.runFor(GYPSY_PAGE_CYCLES);
  const size_t strikes = hytype.cyclesOf(HardwareNoise::STRIKE).size();
  CHECK(strikes > 0);
  CHECK(loudspeaker.samples().empty());
  roomRun.runFor(TUNE_CYCLES);
  CHECK_FALSE(loudspeaker.samples().empty());
  roomRun.runFor(REPORT_CYCLES);
  CHECK(roomRun.station(SPRUCE).session()->printTray().pages() > dover);
  CHECK(hytype.cyclesOf(HardwareNoise::STRIKE).size() == strikes);
}

TEST_SUITE_END();
