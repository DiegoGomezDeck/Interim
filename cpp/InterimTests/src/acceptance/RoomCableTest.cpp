#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RoomLane.hpp"
#include "RunCatalogue.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimOutputs.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/PackFileWords.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/MillisClockFake.hpp"
#include "fakes/TridentBoard.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "files/RunFolderFiles.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "room/CableLane.hpp"
#include "session/InterimSession.hpp"
#include "session/InterimSessionHost.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <filesystem>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystem       CABLED_ALTO_II_XM;
static const OneKRAMConfiguration CABLED_ONE_K_RAM;

static const bool      WITHOUT_DIAG_PACK = !AltoIIPROMs::present() || !AltoIIDisks::present("diag.dsk");
static const double    FRAME_MILLIS      = 20;
static const long long EXECUTIVE_CYCLE   = 80000000;
static const long long FTP_CYCLE         = 110000000;
static const long long CONNECT_CYCLE     = 200000000;
static const long long RETRIEVE_CYCLE    = 300000000;
static const long long CONFIRM_CYCLE     = 350000000;
static const long long RETRIEVED_CYCLE   = 450000000;

static std::filesystem::path webFolder() {
  return std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / ".." / "Emscripten" / "InterimAppEmscripten" / "html";
}

class QuietSessionHost : public InterimSessionHost {
public:
  double nowMillis() override {
    return 0;
  }

  void showFrame() override {
  }

  void showSpeed(const Speed& speed) override {
  }

  void showActivity(const AltoHardwareActivity& activity, bool halted) override {
  }

  void showHalt(const std::string& reason, long long cycles) override {
  }

  void pagePrinted(const PrintTray& tray) override {
  }

};

class CabledStation {
private:
  QuietSessionHost _host;
  DiskPackFile     _pack;
  InterimSession   _session;

public:
  CabledStation(const PROMImages* proms, const Run& run) :
    _host(),
    _pack(InterimResources::folder() + "/restricted/" + run.drive0()),
    _session(proms, &CABLED_ALTO_II_XM, &CABLED_ONE_K_RAM, run.hostAddress(), TridentBoard::NONE, &_host)
  {
    _session.loadPack(DiskUnit::DP0, &_pack);
  }

  CabledStation(const CabledStation&) = delete;

  CabledStation& operator=(const CabledStation&) = delete;

  InterimSession* session() {
    return &_session;
  }

  void type(const std::string& text) {
    _session.input()->paste(text);
  }

  const DiskPackFile& pack() const {
    return _pack;
  }

  std::string writeScreen(const std::string& file) {
    const std::string png = InterimOutputs::path(file);
    FrameBufferPNGFile::write(png, _session.machine()->frameBuffer());
    return png;
  }

};

static Room twoStationsRoom() {
  const RunFolderFiles runFolder((webFolder() / "runs").string());
  const RunCatalogue   catalogue(&runFolder);
  const RunFolderFiles roomFolder((webFolder() / "rooms").string());
  return Room::of(RoomJSON::read("two-stations.json", roomFolder.text("two-stations.json")), &catalogue);
}

static void runUntil(CableLane* lane, MillisClockFake* clock, long long cycle) {
  while (lane->cycles() < cycle) {
    clock->setNowMillis(clock->nowMillis() + FRAME_MILLIS);
    lane->step();
  }
}

TEST_CASE("The web's two-stations room puts two Alto IIs on diag.dsk on the room's cable as stations 101 and 102, one lane, plugged into the room's EthernetHub by CableLane in turns of one microcycle: with DIAG.CM deleted at station 101's Executive, Ftp on both, and on 101's FTP User 102#, then Retrieve DIAG.CM and Return to keep its name, station 102's FTP Server sends it over the cable and 101 has it, word for word; written to build/InterimTests/two-stations-101.png and two-stations-102.png (rooms plan C1, C2)" * doctest::skip(WITHOUT_DIAG_PACK)) {
  const Room           room = twoStationsRoom();
  REQUIRE(room.size() == 2);
  REQUIRE(room.lanes().size() == 1);
  REQUIRE(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().hostAddress() == 0101);
  CHECK(room.machine(1).run().hostAddress() == 0102);
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), CABLED_ALTO_II_XM.promFolder());
  CabledStation        user(&proms, room.machine(0).run());
  CabledStation        server(&proms, room.machine(1).run());
  MillisClockFake      clock;
  CableLane            lane({ user.session(), server.session() }, &clock);
  runUntil(&lane, &clock, EXECUTIVE_CYCLE);
  user.type("Delete DIAG.CM\r");
  runUntil(&lane, &clock, FTP_CYCLE);
  CHECK(PackFileWords::of(user.pack(), "DIAG.CM").empty());
  user.type("Ftp\r");
  server.type("Ftp\r");
  runUntil(&lane, &clock, CONNECT_CYCLE);
  user.type("102#\r");
  runUntil(&lane, &clock, RETRIEVE_CYCLE);
  user.type("Retrieve DIAG.CM\r");
  runUntil(&lane, &clock, CONFIRM_CYCLE);
  user.type("\r");
  runUntil(&lane, &clock, RETRIEVED_CYCLE);
  const std::string userScreen   = user.writeScreen("two-stations-101.png");
  const std::string serverScreen = server.writeScreen("two-stations-102.png");
  INFO(userScreen);
  INFO(serverScreen);
  CHECK(PackFileWords::of(user.pack(), "DIAG.CM").size() == 1330);
  CHECK(PackFileWords::of(user.pack(), "DIAG.CM") == PackFileWords::of(server.pack(), "DIAG.CM"));
}

TEST_SUITE_END();
