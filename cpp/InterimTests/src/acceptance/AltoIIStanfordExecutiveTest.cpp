#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/CommittedRuns.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/PackFileWords.hpp"
#include "files/RunFolderFiles.hpp"

#include <filesystem>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const long long   BOOT_CYCLES    = 250000000;
static const long long   TYPING_CYCLES  = 20000000;
static const long long   LOGIN_CYCLES   = 170000000;
static const long long   COMMAND_CYCLES = 60000000;
static const std::string PROFILE        = "User.Cm";
static const std::string COPY           = "Demo.cm";

static Run stancsl() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return RunJSON::read("stancsl.json", runs.text("stancsl.json"));
}

static bool withoutPack() {
  return !AltoIIPROMs::present() || !std::filesystem::is_regular_file(InterimResources::folder() + "/restricted/disks/diablo/repaired/stancsl.dsk");
}

TEST_CASE("The Executive of stancsl.json, with no server on its network, takes any name and any password as its help says, and then runs a command, on which it hung before its pack was repaired" * doctest::skip(withoutPack() || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun  roomRun{Room(stancsl())};
  CabledStation& alto = roomRun.station(0);
  roomRun.runFor(BOOT_CYCLES);
  alto.type("alan\r");
  roomRun.runFor(TYPING_CYCLES);
  alto.type("alan\r");
  roomRun.runFor(LOGIN_CYCLES);
  alto.type("Copy " + COPY + " _ " + PROFILE + "\r");
  roomRun.runFor(COMMAND_CYCLES);
  const std::vector<unsigned short> original = PackFileWords::of(alto.pack(), PROFILE);
  CHECK_FALSE(original.empty());
  CHECK(PackFileWords::of(alto.pack(), COPY) == original);
}

TEST_SUITE_END();
