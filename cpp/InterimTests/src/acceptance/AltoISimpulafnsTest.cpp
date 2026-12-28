#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool       WITHOUT_PACK       = !AltoIPROMs::present() || !AltoIIDisks::goodDiabloPresent("simpulafns.dsk");
static const long long  BOOT_CYCLES        = 60000000;
static const long long  ANSWER_CYCLES      = 100000000;
static const long long  DEFINITIONS_CYCLES = 700000000;
static const long long  LISTING_CYCLES     = 220000000;
static const long long  EVENTS_CYCLES      = 100000000;
static const ScreenArea POLYGONS           = { 0, 0, 606, 500 };

static Room simpulafns() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("simpulafns.json", runs.text("simpulafns.json")));
}

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/simpulafns-polygons.snapshot";
}

static bool withoutSnapshot() {
  return !AltoIPROMs::present() || !std::filesystem::exists(snapshotPath());
}

static void type(CabledRoomRun* roomRun, const std::string& label, long long cycles) {
  roomRun->station(0).type(WebRooms::typedBy(simpulafns().machine(0), label));
  roomRun->runUntilTyped(0);
  roomRun->runFor(cycles);
}

static bool doPolygonsMove(CabledRoomRun* roomRun) {
  const std::string before = roomRun->station(0).ink(POLYGONS);
  roomRun->runFor(EVENTS_CYCLES);
  return roomRun->station(0).ink(POLYGONS) != before;
}

static void checkThatALineStopsThePolygonsUntilDone(CabledRoomRun* roomRun, const std::string& line) {
  type(roomRun, line, ANSWER_CYCLES);
  CHECK_FALSE(doPolygonsMove(roomRun));
  type(roomRun, "Go on with the events", ANSWER_CYCLES);
  CHECK(doPolygonsMove(roomRun));
}

TEST_CASE("SIMPULAFNS, in the run simpulafns.json, loads in Smalltalk-72 from its listing, moves two polygons, and then eight, as its help says; written to build/InterimTests/simpulafns.png" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun roomRun(simpulafns());
  roomRun.runFor(BOOT_CYCLES);
  type(&roomRun, "Answer the date", ANSWER_CYCLES);
  type(&roomRun, "Start Smalltalk-72", ANSWER_CYCLES);
  type(&roomRun, "Load the rest of Smalltalk", DEFINITIONS_CYCLES);
  type(&roomRun, "Take the memory of the system", ANSWER_CYCLES);
  type(&roomRun, "Load SIMPULAFNS", LISTING_CYCLES);
  type(&roomRun, "Load the lines of the manual", ANSWER_CYCLES);
  type(&roomRun, "Schedule a polygon", ANSWER_CYCLES);
  type(&roomRun, "Schedule a polygon", ANSWER_CYCLES);
  CHECK_FALSE(doPolygonsMove(&roomRun));
  type(&roomRun, "Run the events until a key", ANSWER_CYCLES);
  CHECK(doPolygonsMove(&roomRun));
  checkThatALineStopsThePolygonsUntilDone(&roomRun, "Schedule six more");
  roomRun.station(0).writeScreen("simpulafns.png");
}

TEST_CASE("The run simpulafns opened from its snapshot has polygons that move, that a new one stops and that go on with done" * doctest::skip(withoutSnapshot())) {
  CabledRoomRun roomRun(simpulafns(), RoomSnapshot(snapshotPath()));
  CHECK(doPolygonsMove(&roomRun));
  checkThatALineStopsThePolygonsUntilDone(&roomRun, "Schedule a polygon");
}

TEST_SUITE_END();
