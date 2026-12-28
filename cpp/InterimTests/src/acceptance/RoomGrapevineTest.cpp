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
#include "demos/WebRooms.hpp"
#include "files/PackFileWords.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_PROMS_OR_FONTS = !AltoIIPROMs::present() || !AltoFonts::present();
static const bool      WITHOUT_ROOM_PACKS     = WITHOUT_PROMS_OR_FONTS || !AltoIIDisks::goodDiabloPresent("gateway-net-14.dsk44") || !AltoIIDisks::goodDiabloPresent("grapevine-dp0.dsk");
static const long long KEY_CYCLES             = 20000000;
static const long long EXECUTIVE_CYCLES       = 80000000;
static const long long ANSWER_CYCLES          = 200000000;
static const long long LOADING_CYCLES         = 1200000000;
static const int       GATEWAY                = 0;
static const int       CHELOIS                = 1;
static const int       ADMINISTRATOR          = 3;

static const int       PAGE_BYTES             = 512;

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/network-grapevine-repaired.snapshot";
}

static void press(CabledRoomRun* roomRun, const std::string& keys) {
  for (const char key : keys) {
    roomRun->station(ADMINISTRATOR).type(std::string(1, key));
    roomRun->runFor(KEY_CYCLES);
  }
}

static void type(CabledRoomRun* roomRun, const Room& room, const std::string& label) {
  roomRun->station(ADMINISTRATOR).type(WebRooms::typedBy(room.machine(ADMINISTRATOR), label));
}

static void askForTheGroupOfTheComics(CabledRoomRun* roomRun, const Room& room, const ALFont& gacha10) {
  CabledStation& administrator = roomRun->station(ADMINISTRATOR);
  roomRun->runUntilShown(&administrator, gacha10, "(account): 1 ... ok", ANSWER_CYCLES);
  press(roomRun, "eymy");
  roomRun->runUntilShown(&administrator, gacha10, "GV:", ANSWER_CYCLES);
  press(roomRun, "tm");
  type(roomRun, room, "The group of the comics");
  roomRun->runUntilShown(&administrator, gacha10, "ComicsInterest", ANSWER_CYCLES);
  roomRun->runUntilShown(&administrator, gacha10, "Members:", ANSWER_CYCLES);
  roomRun->runFor(KEY_CYCLES);
}

TEST_CASE("The network-grapevine room opened from its snapshot: Chelois tells the administrator who is in a group of the registry of PARC, and once it is off, Aurora lets the administrator in and tells the same; written to build/InterimTests/network-grapevine-chelois.png and network-grapevine-aurora.png" * doctest::skip(WITHOUT_PROMS_OR_FONTS || !std::filesystem::exists(snapshotPath()) || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room    = WebRooms::room("network-grapevine.json");
  const ALFont   gacha10 = ALFontFile::read(AltoFonts::gacha10());
  CabledRoomRun  roomRun(room, RoomSnapshot(snapshotPath()));
  CabledStation& administrator = roomRun.station(ADMINISTRATOR);
  type(&roomRun, room, "Address of Chelois");
  roomRun.runFor(EXECUTIVE_CYCLES);
  type(&roomRun, room, "Name of the administrator");
  roomRun.runFor(KEY_CYCLES);
  type(&roomRun, room, "Password of the administrator");
  askForTheGroupOfTheComics(&roomRun, room, gacha10);
  administrator.writeScreen("network-grapevine-chelois.png");
  press(&roomRun, "qyqy");
  roomRun.runFor(EXECUTIVE_CYCLES);

  roomRun.station(CHELOIS).session()->powerOff();
  type(&roomRun, room, "Start Chat");
  roomRun.runFor(EXECUTIVE_CYCLES);
  type(&roomRun, room, "Address of Aurora");
  askForTheGroupOfTheComics(&roomRun, room, gacha10);
  administrator.writeScreen("network-grapevine-aurora.png");
}

TEST_CASE("Chelois, in the snapshot of the network-grapevine room, has the file of its mailboxes in whole pages, as the server needs to add one: that of the disk as it was found has 84 bytes" * doctest::skip(WITHOUT_ROOM_PACKS || !std::filesystem::exists(snapshotPath()))) {
  const Room    room = WebRooms::room("network-grapevine.json");
  CabledRoomRun found(room);
  CabledRoomRun roomRun(room, RoomSnapshot(snapshotPath()));
  CHECK(PackFileWords::bytesOf(found.station(CHELOIS).pack(), "MBX.mailboxes").size() == 84);
  CHECK(PackFileWords::bytesOf(roomRun.station(CHELOIS).pack(), "MBX.mailboxes").size() % PAGE_BYTES == 0);
}

TEST_CASE("The web's network-grapevine room from scratch, with the commands it gives Chelois: once the Gateway of net 14 is in operation, the Executive deletes the damaged file of the mailboxes and the server takes the date typed by hand and starts to read the registry on its disks" * doctest::skip(WITHOUT_ROOM_PACKS || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room      room      = WebRooms::room("network-grapevine.json");
  const ALFont    helvetica = ALFontFile::read(AltoFonts::originalHelvetica8());
  CabledRoomRun   roomRun(room);
  CabledStation&  chelois = roomRun.station(CHELOIS);
  GatewayOperator gatewayOperator(&roomRun, &roomRun.station(GATEWAY));
  gatewayOperator.installTheOS();
  gatewayOperator.runTheGateway();
  chelois.type(WebRooms::typedBy(room.machine(CHELOIS), "Delete the damaged mailboxes"));
  roomRun.runUntilShown(&chelois, helvetica, "File MBX.mailboxes deleted.", EXECUTIVE_CYCLES);
  chelois.type(WebRooms::typedBy(room.machine(CHELOIS), "Start the server"));
  roomRun.runUntilShown(&chelois, helvetica, "Enter date and time", LOADING_CYCLES);
  chelois.type(WebRooms::typedBy(room.machine(CHELOIS), "Date, by hand"));
  roomRun.runUntilShown(&chelois, helvetica, "Restarting heap storage", LOADING_CYCLES);
}

TEST_SUITE_END();
