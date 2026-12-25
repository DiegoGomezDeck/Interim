#include "doctest.h"

#include "RoomJSON.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/CommittedRuns.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/MouseButton.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <algorithm>
#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const long long   HAND_CYCLES  = 10000000;
static const long long   MENU_CYCLES  = 20000000;
static const long long   DOIT_CYCLES  = 40000000;
static const ScreenPoint WRITTEN_DEMO = { 200, 300 };
static const ScreenPoint DOIT         = { 200, 322 };
static const ScreenPoint CORNER       = { 330, 480 };
static const ScreenPoint OPPOSITE     = { 480, 600 };
static const ScreenArea  RECTANGLE    = { 345, 500, 120, 80 };

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/xmsmall.snapshot";
}

static std::string inverted(std::string ink) {
  std::transform(ink.begin(), ink.end(), ink.begin(), [](char dot) { return dot == '#' ? '.' : '#'; });
  return ink;
}

static void drag(CabledRoomRun* roomRun, MouseButton button, const ScreenPoint& from, const ScreenPoint& to, long long heldCycles) {
  CabledStation& alto = roomRun->station(0);
  alto.moveMouseTo(from);
  roomRun->runFor(HAND_CYCLES);
  alto.press(button);
  roomRun->runFor(heldCycles);
  alto.moveMouseTo(to);
  roomRun->runFor(HAND_CYCLES);
  alto.release(button);
  roomRun->runFor(DOIT_CYCLES);
}

TEST_CASE("The run xmsmall opened from its snapshot has the first Jobs demo selected: doit, in the YELLOW menu, and then a drag with RED invert a rectangle; written to build/InterimTests/xmsmall-snapshot.png" * doctest::skip(!AltoIIPROMs::present() || !std::filesystem::exists(snapshotPath()) || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  CabledRoomRun        roomRun(RoomJSON::read("xmsmall.json", runs.text("xmsmall.json")), RoomSnapshot(snapshotPath()));
  CabledStation&       alto = roomRun.station(0);
  drag(&roomRun, MouseButton::YELLOW, WRITTEN_DEMO, DOIT, MENU_CYCLES);
  const std::string before = alto.ink(RECTANGLE);
  drag(&roomRun, MouseButton::RED, CORNER, OPPOSITE, HAND_CYCLES);
  alto.writeScreen("xmsmall-snapshot.png");
  CHECK(alto.ink(RECTANGLE) == inverted(before));
}

TEST_SUITE_END();
