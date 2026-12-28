#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenArea.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"

#include <algorithm>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool       WITHOUT_PACK          = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::builtDiabloPresent("beads.dsk44");
static const long long  MAX_CYCLES            = 200000000;
static const long long  PAUSE_CYCLES          = 10000000;
static const long long  START_CYCLES          = 120000000;
static const long long  QUESTIONS_CYCLES      = 10000000;
static const long long  FIRST_DRAWING_CYCLES  = 85000000;
static const long long  SQUEEZE_CYCLES        = 370000000;
static const long long  LARGER_DRAWING_CYCLES = 1500000000;
static const ScreenArea ABOVE_FIRST_DRAWING   = { 20, 60, 200, 100 };
static const ScreenArea FIRST_DRAWING         = { 20, 170, 200, 80 };
static const ScreenArea LARGER_DRAWING        = { 18, 60, 205, 178 };
static const ScreenArea BELOW_THE_DRAWING     = { 0, 300, 600, 500 };
static const ScreenArea CONTACT               = { 46, 106, 12, 12 };

static Room beads() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("beads.json", runs.text("beads.json")));
}

static void waitForTheExecutive(CabledRoomRun* roomRun) {
  roomRun->runUntilShown(&roomRun->station(0), ALFontFile::read(AltoFonts::gacha12VeryThin()), "Alto Executive/", MAX_CYCLES);
  roomRun->runFor(PAUSE_CYCLES);
}

static void typeCommand(CabledRoomRun* roomRun, const Room& room, const std::string& label, long long cycles) {
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), label));
  roomRun->runFor(cycles);
}

static void leaveTheDrawing(CabledRoomRun* roomRun) {
  roomRun->station(0).type("q");
  roomRun->runFor(PAUSE_CYCLES);
  roomRun->station(0).type("n");
  roomRun->runFor(PAUSE_CYCLES);
}

static long dots(const std::string& ink) {
  return std::count(ink.begin(), ink.end(), '#');
}

TEST_CASE("Beads, in the run beads.json, squeezes two inverters until their contacts fill what was clear, then draws a larger cell without leaving, and goes back to the Executive, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = beads();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  waitForTheExecutive(&roomRun);
  typeCommand(&roomRun, room, "Start Beads", START_CYCLES);
  typeCommand(&roomRun, room, "Name the drawing", QUESTIONS_CYCLES);
  typeCommand(&roomRun, room, "Answer the questions", FIRST_DRAWING_CYCLES);
  alto.writeScreen("beads-loose.png");
  CHECK(dots(alto.ink(ABOVE_FIRST_DRAWING)) == 0);
  CHECK(dots(alto.ink(FIRST_DRAWING)) > 0);
  roomRun.runFor(SQUEEZE_CYCLES);
  alto.writeScreen("beads-squeezed.png");
  CHECK(dots(alto.ink(CONTACT)) == CONTACT.width * CONTACT.height);
  leaveTheDrawing(&roomRun);
  typeCommand(&roomRun, room, "Name a larger drawing", QUESTIONS_CYCLES);
  typeCommand(&roomRun, room, "Answer the questions", LARGER_DRAWING_CYCLES);
  alto.writeScreen("beads-larger.png");
  CHECK(dots(alto.ink(LARGER_DRAWING)) > LARGER_DRAWING.width * LARGER_DRAWING.height / 4);
  CHECK(dots(alto.ink(BELOW_THE_DRAWING)) == 0);
  leaveTheDrawing(&roomRun);
  alto.type("\r");
  waitForTheExecutive(&roomRun);
}

TEST_SUITE_END();
