#include "doctest.h"

#include "Room.hpp"
#include "RoomLane.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/PackFileWords.hpp"
#include "acceptance/WebRooms.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_DIAG_PACK = !AltoIIPROMs::present() || !AltoIIDisks::present("diag.dsk");
static const long long EXECUTIVE_CYCLE   = 80000000;
static const long long FTP_CYCLE         = 110000000;
static const long long CONNECT_CYCLE     = 200000000;
static const long long RETRIEVE_CYCLE    = 300000000;
static const long long CONFIRM_CYCLE     = 350000000;
static const long long RETRIEVED_CYCLE   = 450000000;

static std::string typedBy(const RoomMachine& machine, const std::string& label) {
  for (const RunCommand& command : machine.run().commands()) {
    if (command.label() == label) {
      return command.typed();
    }
  }
  FAIL("the room gives " << machine.label() << " no command " << label);
  return "";
}

TEST_CASE("The web's two-stations room puts two Alto IIs on diag.dsk on the room's cable as stations 101 and 102, one lane, plugged into the room's EthernetHub by CableLane in turns of one microcycle: with the commands the room gives each station typed, DIAG.CM deleted at station 101's Executive, Ftp on both, and on 101's FTP User 102#, then Retrieve DIAG.CM and Return to keep its name, station 102's FTP Server sends it over the cable and 101 has it, word for word; written to build/InterimTests/two-stations-101.png and two-stations-102.png (rooms plan C1, C2)" * doctest::skip(WITHOUT_DIAG_PACK)) {
  const Room room = WebRooms::room("two-stations.json");
  REQUIRE(room.size() == 2);
  REQUIRE(room.lanes().size() == 1);
  REQUIRE(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().hostAddress() == 0101);
  CHECK(room.machine(1).run().hostAddress() == 0102);
  CabledRoomRun  roomRun(room);
  CabledStation& user   = roomRun.station(0);
  CabledStation& server = roomRun.station(1);
  roomRun.runUntil(EXECUTIVE_CYCLE);
  user.type(typedBy(room.machine(0), "Delete DIAG.CM"));
  roomRun.runUntil(FTP_CYCLE);
  CHECK(PackFileWords::of(user.pack(), "DIAG.CM").empty());
  user.type(typedBy(room.machine(0), "Ftp"));
  server.type(typedBy(room.machine(1), "Ftp"));
  roomRun.runUntil(CONNECT_CYCLE);
  user.type(typedBy(room.machine(0), "102#"));
  roomRun.runUntil(RETRIEVE_CYCLE);
  user.type(typedBy(room.machine(0), "Retrieve DIAG.CM"));
  roomRun.runUntil(CONFIRM_CYCLE);
  user.type("\r");
  roomRun.runUntil(RETRIEVED_CYCLE);
  const std::string userScreen   = user.writeScreen("two-stations-101.png");
  const std::string serverScreen = server.writeScreen("two-stations-102.png");
  INFO(userScreen);
  INFO(serverScreen);
  CHECK(PackFileWords::of(user.pack(), "DIAG.CM").size() == 1330);
  CHECK(PackFileWords::of(user.pack(), "DIAG.CM") == PackFileWords::of(server.pack(), "DIAG.CM"));
}

TEST_SUITE_END();
