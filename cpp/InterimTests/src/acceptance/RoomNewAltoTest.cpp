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
static const bool      LONG_WITHOUT_PROMS     = WITHOUT_PROMS_OR_FONTS || !LongAcceptanceTests::requested();
static const long long ANSWER_CYCLES          = 60000000;
static const long long INSTALLER_CYCLES       = 150000000;
static const long long ERASE_CYCLES           = 600000000;
static const long long SYSTEM_CYCLES          = 600000000;
static const long long LIST_CYCLES            = 80000000;
static const long long PROGRAMS_CYCLES        = 2100000000;
static const long long BOOT_SERVER_CYCLES     = 20000000;

static std::string restricted(const std::string& file) {
  return InterimResources::folder() + "/restricted/" + file;
}

static bool withoutRoomPacks() {
  return !AltoIIDisks::goodDiabloPresent("gateway-indigo.dsk44") || !AltoIIDisks::goodDiabloPresent("blank.dsk") || !std::filesystem::exists(restricted("disks/trident/indigo.dsk300"));
}

static std::string snapshotPath() {
  return restricted("snapshots/network-new-alto.snapshot");
}

class NewAltoOperator {
private:
  const Room     _room;
  const ALFont   _gacha10;
  CabledRoomRun* _roomRun;
  CabledStation* _newAlto;

public:
  explicit NewAltoOperator(CabledRoomRun* roomRun) :
    _room(WebRooms::room("network-new-alto.json")),
    _gacha10(ALFontFile::read(AltoFonts::gacha10())),
    _roomRun(roomRun),
    _newAlto(&roomRun->station(2))
  {
  }

  void awaitText(const std::string& text, long long maxCycles) {
    _roomRun->runUntilShown(_newAlto, _gacha10, text, maxCycles);
  }

  void answer(const std::string& question, const std::string& key, long long maxCycles = ANSWER_CYCLES) {
    awaitText(question, maxCycles);
    _newAlto->type(key);
  }

  void typeCommand(const std::string& label) {
    _newAlto->type(WebRooms::typedBy(_room.machine(2), label));
  }

  void answerWithCommand(const std::string& question, const std::string& label, long long maxCycles = ANSWER_CYCLES) {
    awaitText(question, maxCycles);
    typeCommand(label);
  }

  void bringTheInstaller() {
    _roomRun->runFor(BOOT_SERVER_CYCLES);
    typeCommand("Bring the installer");
    awaitText("Do you want to install this Operating System?", INSTALLER_CYCLES);
  }

  void eraseTheDisk() {
    _newAlto->type("y");
    answer("long installation dialog?", "y");
    answer("ERASE", "y");
    answerWithCommand("name of a host", "The server of the files");
    answerWithCommand("type <return>", "Its directory");
    answer("big SysDir?", "n");
    answer("type OK to proceed", "OK");
  }

  void installTheSystem() {
    answer("disable error logging", "n", ERASE_CYCLES);
    answer("change the error logging", "n");
    answer("memory error parameters", "n");
    answerWithCommand("What is your name", "Your name");
    answerWithCommand("give your disk a name", "Name of the disk");
    answer("give the disk a password?", "n");
    answerWithCommand("Incorrect user", "Name and password", SYSTEM_CYCLES);
    awaitText("Alto Executive/", SYSTEM_CYCLES);
  }

  void fetchThePrograms() {
    typeCommand("Fetch Xerox's list");
    _roomRun->runFor(LIST_CYCLES);
    typeCommand("Fetch all in the list");
    answerWithCommand("User Name", "Your name");
    answerWithCommand("Password", "Password");
    _roomRun->runFor(PROGRAMS_CYCLES);
  }

  bool has(const std::string& file) const {
    return !PackFileWords::of(_newAlto->pack(), file).empty();
  }

};

static void installTheNewAlto(CabledRoomRun* roomRun) {
  NewAltoOperator newAlto(roomRun);
  newAlto.bringTheInstaller();
  newAlto.eraseTheDisk();
  newAlto.installTheSystem();
  newAlto.fetchThePrograms();
  const std::string screen = roomRun->station(2).writeScreen("network-new-alto-101.png");
  INFO(screen);
  CHECK(newAlto.has("Executive.Run"));
  CHECK(newAlto.has("Bravo.run"));
  CHECK(newAlto.has("Draw.run"));
  CHECK(newAlto.has("Laurel.run"));
  CHECK(newAlto.has("Arrows10.al"));
}

static void startTheServers(CabledRoomRun* roomRun, const Room& room) {
  CabledStation&  indigo = roomRun->station(1);
  GatewayOperator gatewayOperator(roomRun, &roomRun->station(0));
  gatewayOperator.installTheOS();
  for (const std::string& label : { "Set the date", "A date near 1984", "Time zone", "Start IFS" }) {
    indigo.type(WebRooms::typedBy(room.machine(1), label));
    roomRun->runFor(ANSWER_CYCLES);
  }
  gatewayOperator.runTheGateway();
}

TEST_CASE("The web's network-new-alto room, with the commands it gives each Alto, starts the Alto with the empty disk over the cable, erases its disk, installs its system and fetches the programs of Xerox's NpDisk.cm from Indigo; written to build/InterimTests/network-new-alto-101.png (Alto User's Primer, June 1978)" * doctest::skip(LONG_WITHOUT_PROMS || withoutRoomPacks()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = WebRooms::room("network-new-alto.json");
  CabledRoomRun roomRun(room);
  startTheServers(&roomRun, room);
  NewAltoOperator(&roomRun).awaitText("BCPL Net Executive/13", ANSWER_CYCLES);
  installTheNewAlto(&roomRun);
}

TEST_CASE("The network-new-alto room opened from its snapshot, with its servers in operation and the new Alto at NetExec, brings the installer over the cable" * doctest::skip(WITHOUT_PROMS_OR_FONTS || !std::filesystem::exists(snapshotPath()))) {
  CabledRoomRun roomRun(WebRooms::room("network-new-alto.json"), RoomSnapshot(snapshotPath()));
  NewAltoOperator(&roomRun).bringTheInstaller();
}

TEST_SUITE_END();
