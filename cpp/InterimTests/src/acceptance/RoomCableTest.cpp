#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/PackFileWords.hpp"
#include "acceptance/WebRooms.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_DIAG_PACK = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::present("diag.dsk");
static const long long MAX_CYCLES        = 150000000;
static const long long CLOSE_FILE_CYCLES = 20000000;

TEST_CASE("The web's two-stations room puts two Alto IIs on diag.dsk on the room's cable as stations 101 and 102, one lane, plugged into the room's EthernetHub by CableLane in turns of one microcycle: with the commands the room gives each station typed, DIAG.CM deleted at station 101's Executive, Ftp on both, and on 101's FTP User 102#, then Retrieve DIAG.CM and Return to keep its name, station 102's FTP Server sends it over the cable and 101 has it, word for word, and Quit and Type DIAG.CM show it at 101's Executive; written to build/InterimTests/two-stations-101.png and two-stations-102.png" * doctest::skip(WITHOUT_DIAG_PACK) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room    = WebRooms::twoStationsOnTheCable("two-stations.json");
  const ALFont   gacha12 = ALFontFile::read(AltoFonts::gacha12VeryThin());
  CabledRoomRun  roomRun(room);
  CabledStation& user    = roomRun.station(0);
  CabledStation& server  = roomRun.station(1);
  roomRun.runUntilShown(&user, gacha12, "Alto Executive/", MAX_CYCLES);
  user.type(WebRooms::typedBy(room.machine(0), "Delete DIAG.CM"));
  roomRun.runUntilShown(&user, gacha12, "File DIAG.CM deleted.", MAX_CYCLES);
  CHECK(PackFileWords::of(user.pack(), "DIAG.CM").empty());
  user.type(WebRooms::typedBy(room.machine(0), "Ftp"));
  server.type(WebRooms::typedBy(room.machine(1), "Ftp"));
  roomRun.runUntilShown(&server, gacha12, "Connect To:", MAX_CYCLES);
  roomRun.runUntilShown(&user, gacha12, "Connect To:", MAX_CYCLES);
  user.type(WebRooms::typedBy(room.machine(0), "102#"));
  roomRun.runUntilShown(&user, gacha12, "< Alto Pup Ftp Server", MAX_CYCLES);
  user.type(WebRooms::typedBy(room.machine(0), "Retrieve DIAG.CM"));
  roomRun.runUntilShown(&user, gacha12, "[New file]", MAX_CYCLES);
  user.type("\r");
  roomRun.runUntilShown(&user, gacha12, "bits/sec", MAX_CYCLES);
  roomRun.runFor(CLOSE_FILE_CYCLES);
  const std::string userScreen   = user.writeScreen("two-stations-101.png");
  const std::string serverScreen = server.writeScreen("two-stations-102.png");
  INFO(userScreen);
  INFO(serverScreen);
  CHECK(PackFileWords::of(user.pack(), "DIAG.CM").size() == 1330);
  CHECK(PackFileWords::of(user.pack(), "DIAG.CM") == PackFileWords::of(server.pack(), "DIAG.CM"));
  user.type(WebRooms::typedBy(room.machine(0), "Quit"));
  roomRun.runUntilShown(&user, gacha12, "Alto Executive/", MAX_CYCLES);
  user.type(WebRooms::typedBy(room.machine(0), "Type DIAG.CM"));
  roomRun.runUntilShown(&user, gacha12, "USER.CM Last Modified by BJORK", MAX_CYCLES);
}

TEST_SUITE_END();
