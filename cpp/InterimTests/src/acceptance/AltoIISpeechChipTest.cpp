#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/IcarusUser.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "demos/CommittedRuns.hpp"
#include "files/RunFolderFiles.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("speech-chip.dsk");
static const ScreenPoint MOUTH        = { 560, 195 };
static const ScreenArea  TEETH        = { 370, 474, 15, 56 };
static const std::string GAP          = "###.###";
static const int         GAPS         = 3;

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/speech-chip.snapshot";
}

static Room speechChip() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("speech-chip.json", runs.text("speech-chip.json")));
}

static bool hasGapAt(CabledStation* alto, int row) {
  return alto->ink({ TEETH.left, TEETH.top + row, TEETH.width, 1 }).find(GAP) != std::string::npos;
}

static int gapsBetweenTheTeeth(CabledStation* alto) {
  int  gaps  = 0;
  bool inGap = false;
  for (int row = 0; row < TEETH.height; row++) {
    const bool gap = hasGapAt(alto, row);
    if (gap && !inGap) {
      gaps++;
    }
    inGap = gap;
  }
  return gaps;
}

TEST_CASE("Icarus, in the run speech-chip.json, opens the chip Synth, and shows beside its name a mouth with its teeth, as its help says; written to build/InterimTests/speech-chip-mouth.png" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = speechChip();
  CabledRoomRun roomRun(room);
  IcarusUser    user(&roomRun, &roomRun.station(0));
  user.openTheChip(room);
  user.change(IcarusUser::TOP, "3");
  user.change(IcarusUser::VIS_MAG, "5");
  user.change(IcarusUser::BOT, "10");
  user.lookAt(MOUTH);
  user.showItsParts();
  roomRun.station(0).writeScreen("speech-chip-mouth.png");
  CHECK(gapsBetweenTheTeeth(&roomRun.station(0)) == GAPS);
}

TEST_CASE("The run speech-chip opened from its snapshot has the whole chip drawn, and Icarus goes to the mouth with its teeth, as the help of the snapshot says" * doctest::skip(!AltoIIPROMs::present() || !std::filesystem::exists(snapshotPath()) || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun roomRun(speechChip(), RoomSnapshot(snapshotPath()));
  IcarusUser    user(&roomRun, &roomRun.station(0));
  roomRun.station(0).writeScreen("speech-chip-whole.png");
  user.change(IcarusUser::BOT, "10");
  user.waitForTheDrawing();
  user.lookAt(MOUTH);
  CHECK(gapsBetweenTheTeeth(&roomRun.station(0)) == GAPS);
}

TEST_SUITE_END();
