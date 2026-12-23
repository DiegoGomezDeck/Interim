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
#include "acceptance/PackFileWords.hpp"
#include "acceptance/WebRooms.hpp"
#include "display/FrameBuffer.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_PROMS_OR_FONTS = !AltoIIPROMs::present() || !AltoFonts::present();
static const bool      WITHOUT_ROOM_PACKS     = WITHOUT_PROMS_OR_FONTS || !AltoIIDisks::present("diag.dsk") || !AltoIIDisks::goodDiabloPresent("gateway-display-off.dsk44");
static const bool      LONG_SKIPPED           = WITHOUT_ROOM_PACKS || !LongAcceptanceTests::requested();
static const long long NET_EXEC_CYCLES        = 60000000;
static const long long BOOT_SERVER_CYCLES     = 20000000;
static const long long PROGRAM_CYCLES         = 70000000;
static const int       PORTRAIT_SCANLINE      = FrameBuffer::HEIGHT / 2;

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/network-netexec.snapshot";
}

static std::vector<unsigned short> scanlineOf(const FrameBuffer& screen, int scanline) {
  std::vector<unsigned short> words;
  for (int word = 0; word < FrameBuffer::SCANLINE_WORDS; word++) {
    words.push_back(screen.word(scanline, word));
  }
  return words;
}

static bool contains(const std::vector<unsigned short>& words, const std::vector<unsigned short>& part) {
  return std::search(words.begin(), words.end(), part.begin(), part.end()) != words.end();
}

static void loadThePortraitWithNetExec(CabledRoomRun* roomRun, const Room& room) {
  const ALFont   gacha10 = ALFontFile::read(AltoFonts::gacha10());
  CabledStation& gateway = roomRun->station(0);
  CabledStation& station = roomRun->station(1);
  station.type(WebRooms::typedBy(room.machine(1), "Start NetExec"));
  roomRun->runUntilShown(&station, gacha10, "BCPL Net Executive/13", NET_EXEC_CYCLES);
  roomRun->runFor(BOOT_SERVER_CYCLES);
  station.type("?");
  roomRun->runUntilShown(&station, gacha10, "What.boot, Where", NET_EXEC_CYCLES);
  const std::string listScreen = station.writeScreen("network-netexec-list.png");
  station.type(WebRooms::typedBy(room.machine(1), "Load the portrait"));
  roomRun->runFor(PROGRAM_CYCLES);
  const std::string portraitScreen = station.writeScreen("network-netexec-101.png");
  INFO(listScreen);
  INFO(portraitScreen);
  REQUIRE(PackFileWords::of(station.pack(), "Boggs.boot").empty());
  CHECK(contains(PackFileWords::of(gateway.pack(), "Boggs.boot"), scanlineOf(station.frameBuffer(), PORTRAIT_SCANLINE)));
}

TEST_CASE("The web's network-netexec room, with the commands it gives each Alto, installs and starts the Mesa Alto Gateway, and then NetExec at station 101's Executive arrives over the cable, ? lists the boot files the Gateway serves, and Boggs shows the portrait of Boggs.boot, a file of the Gateway's pack that station 101's has not; written to build/InterimTests/network-netexec-list.png and network-netexec-101.png (NETEXEC.TTY of January 12, 1980)" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room      room = WebRooms::room("network-netexec.json");
  CabledRoomRun   roomRun(room);
  GatewayOperator gatewayOperator(&roomRun, &roomRun.station(0));
  gatewayOperator.installTheOS();
  gatewayOperator.runTheGateway();
  loadThePortraitWithNetExec(&roomRun, room);
}

TEST_CASE("The network-netexec room opened from its snapshot, with the Gateway in operation, needs only NetExec and Boggs at station 101 to show the portrait that the Gateway serves" * doctest::skip(WITHOUT_PROMS_OR_FONTS || !std::filesystem::exists(snapshotPath()))) {
  const Room    room = WebRooms::room("network-netexec.json");
  CabledRoomRun roomRun(room, RoomSnapshot(snapshotPath()));
  loadThePortraitWithNetExec(&roomRun, room);
}

TEST_SUITE_END();
