#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LaurelUser.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "demos/WebRooms.hpp"
#include "files/PackFileWords.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_ROOM_PACKS = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::goodDiabloPresent("grapevine-first-dp0.dsk") || !AltoIIDisks::goodDiabloPresent("laurel-grapevine.dsk");
static const long long BOOT_CYCLES        = 100000000;
static const long long DELIVERY_CYCLES    = 300000000;
static const long long DEBUGGER_CYCLES    = 500000000;
static const long long LOADING_CYCLES     = 1200000000;
static const int       SERVER             = 1;
static const int       VISITOR            = 2;
static const int       CURATOR            = 3;

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/network-grapevine-mail.snapshot";
}

TEST_CASE("The network-grapevine-mail room opened from its snapshot, with Aurora serving and Laurel 6.1 open for the visitor and the curator, needs only the letter: the visitor delivers it, Aurora keeps it and the curator's New mail puts it in the Active.mail of the disk; written to build/InterimTests/network-grapevine-mail-101.png and network-grapevine-mail-102.png" * doctest::skip(!AltoIIPROMs::present() || !std::filesystem::exists(snapshotPath()) || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun roomRun(WebRooms::room("network-grapevine-mail.json"), RoomSnapshot(snapshotPath()));
  LaurelUser    visitor(&roomRun, &roomRun.station(VISITOR));
  LaurelUser    curator(&roomRun, &roomRun.station(CURATOR));
  visitor.deliver("Grapes", "Curator", "It came by Grapevine.");
  roomRun.runFor(DELIVERY_CYCLES);
  curator.readNewMail();
  roomRun.station(VISITOR).writeScreen("network-grapevine-mail-101.png");
  roomRun.station(CURATOR).writeScreen("network-grapevine-mail-102.png");
  const std::string mail = PackFileWords::bytesOf(roomRun.station(CURATOR).pack(), "Active.mail");
  CHECK(mail.find("From: Visitor.Museum") != std::string::npos);
  CHECK(mail.find("It came by Grapevine.") != std::string::npos);
}

TEST_CASE("The web's network-grapevine-mail room from scratch, with the commands it gives the server: with no other server on the cable, it takes the date typed by hand and starts with an empty heap" * doctest::skip(WITHOUT_ROOM_PACKS || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room      = WebRooms::room("network-grapevine-mail.json");
  const ALFont   helvetica = ALFontFile::read(AltoFonts::originalHelvetica8());
  CabledRoomRun  roomRun(room);
  CabledStation& server = roomRun.station(SERVER);
  roomRun.runFor(BOOT_CYCLES);
  server.type(WebRooms::typedBy(room.machine(SERVER), "Install the debugger"));
  roomRun.runFor(DEBUGGER_CYCLES);
  server.type(WebRooms::typedBy(room.machine(SERVER), "Start the server"));
  roomRun.runUntilShown(&server, helvetica, "Enter date and time", LOADING_CYCLES);
  server.type(WebRooms::typedBy(room.machine(SERVER), "Date, by hand"));
  roomRun.runUntilShown(&server, helvetica, "Restarting heap storage", LOADING_CYCLES);
}

TEST_SUITE_END();
