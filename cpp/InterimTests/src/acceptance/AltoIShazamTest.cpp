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
#include "acceptance/ScreenPoint.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/MouseButton.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <algorithm>
#include <filesystem>
#include <set>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK      = !AltoIPROMs::present() || !AltoIIDisks::builtDiabloPresent("shazam.dsk");
static const long long   BOOT_CYCLES       = 60000000;
static const long long   MICROCODE_CYCLES  = 300000000;
static const long long   OPENING_CYCLES    = 80000000;
static const long long   START_CYCLES      = 200000000;
static const long long   ANSWER_CYCLES     = 80000000;
static const long long   MOVE_CYCLES       = 50000000;
static const long long   CLICK_CYCLES      = 5000000;
static const long long   END_CYCLES        = 12000000;
static const long long   STROKE_CYCLES     = 5000000;
static const long long   FRAMES_CYCLES     = 9000000;
static const long long   TAP_CYCLES        = 12000000;
static const long long   PART_OF_A_FRAME   = 270000;
static const int         LOOKS             = 40;
static const long long   LOOK_CYCLES       = 1000000;
static const size_t      BASKETBALL_FRAMES = 3;
static const long        SHADED_DOTS       = 5000;
static const std::string BALL              = "shazam-ball.snapshot";
static const std::string BASKETBALL        = "shazam-basketball.snapshot";
static const int         TAPS              = 4;
static const ScreenPoint TEXT              = { 250, 550 };
static const ScreenPoint COPY              = { 157, 277 };
static const ScreenPoint MOVE              = { 157, 229 };
static const ScreenPoint DRAW              = { 414, 254 };
static const ScreenArea  ANSWER            = { 50, 545, 60, 15 };
static const ScreenArea  MOVIE_WINDOW      = { 40, 138, 236, 236 };
static const ScreenArea  DRAWING_WINDOW    = { 296, 138, 236, 236 };

static Room shazam() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("shazam.json", runs.text("shazam.json")));
}

static std::string snapshotPath(const std::string& name) {
  return InterimResources::folder() + "/restricted/snapshots/" + name;
}

static bool withoutSnapshot(const std::string& name) {
  return !AltoIPROMs::present() || !std::filesystem::exists(snapshotPath(name));
}

static void type(CabledRoomRun* roomRun, const std::string& label, long long cycles) {
  roomRun->station(0).type(WebRooms::typedBy(shazam().machine(0), label));
  roomRun->runUntilTyped(0);
  roomRun->runFor(cycles);
}

static void moveTo(CabledRoomRun* roomRun, const ScreenPoint& point, long long cycles = MOVE_CYCLES) {
  for (int half = 0; half < 2; half++) {
    roomRun->station(0).moveMouseTo(point);
    roomRun->runFor(cycles / 2);
  }
}

static void press(CabledRoomRun* roomRun, MouseButton button, long long held) {
  roomRun->station(0).press(button);
  roomRun->runFor(held);
  roomRun->station(0).release(button);
  roomRun->runFor(ANSWER_CYCLES);
}

static void choose(CabledRoomRun* roomRun, const ScreenPoint& point) {
  moveTo(roomRun, point);
  press(roomRun, MouseButton::RED, CLICK_CYCLES);
}

static void dragAcross(CabledRoomRun* roomRun, const ScreenPoint& start, int width) {
  moveTo(roomRun, start, STROKE_CYCLES);
  roomRun->station(0).press(MouseButton::RED);
  for (int x = 0; x <= width; x += 10) {
    moveTo(roomRun, { start.x + x, start.y }, STROKE_CYCLES);
  }
  roomRun->station(0).release(MouseButton::RED);
  roomRun->runFor(END_CYCLES);
  press(roomRun, MouseButton::BLUE, END_CYCLES);
}

static long dots(CabledStation* alto, const ScreenArea& area) {
  const std::string ink = alto->ink(area);
  return std::count(ink.begin(), ink.end(), '#');
}

static void startShazam(CabledRoomRun* roomRun) {
  roomRun->runFor(BOOT_CYCLES);
  type(roomRun, "Answer the date", BOOT_CYCLES);
  type(roomRun, "Load the microcode and boot again", MICROCODE_CYCLES);
  type(roomRun, "Open SHAZAM", OPENING_CYCLES);
  moveTo(roomRun, TEXT);
  type(roomRun, "Start SHAZAM", START_CYCLES);
}

static void checkThatTheBasketballSpins(CabledRoomRun* roomRun) {
  CabledStation&        alto = roomRun->station(0);
  std::set<std::string> drawings;
  for (int look = 0; look < LOOKS; look++) {
    drawings.insert(alto.ink(MOVIE_WINDOW));
    roomRun->runFor(LOOK_CYCLES);
  }
  CHECK(drawings.size() >= BASKETBALL_FRAMES);
  CHECK(dots(&alto, MOVIE_WINDOW) > SHADED_DOTS);
}

static void checkThatTheMovieMoves(CabledRoomRun* roomRun) {
  CabledStation&    alto    = roomRun->station(0);
  const std::string movie   = alto.ink(MOVIE_WINDOW);
  const std::string drawing = alto.ink(DRAWING_WINDOW);
  roomRun->runFor(FRAMES_CYCLES);
  CHECK(alto.ink(MOVIE_WINDOW) != movie);
  CHECK(alto.ink(DRAWING_WINDOW) == drawing);
  CHECK(dots(&alto, DRAWING_WINDOW) > 0);
}

TEST_CASE("SHAZAM, in the run shazam.json, shows in the movie what is drawn beside it and repeats the movement that the mouse shows it, as its help says; written to build/InterimTests/shazam.png" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun  roomRun(shazam());
  CabledStation& alto = roomRun.station(0);
  startShazam(&roomRun);
  type(&roomRun, "Start a movie of one frame", ANSWER_CYCLES);
  type(&roomRun, "Name the movie", ANSWER_CYCLES);
  choose(&roomRun, COPY);
  choose(&roomRun, DRAW);
  dragAcross(&roomRun, { 400, 250 }, 30);
  moveTo(&roomRun, TEXT);
  CHECK(dots(&alto, DRAWING_WINDOW) > 0);
  CHECK(alto.ink(MOVIE_WINDOW) == alto.ink(DRAWING_WINDOW));
  choose(&roomRun, MOVE);
  dragAcross(&roomRun, { 80, 250 }, 140);
  moveTo(&roomRun, TEXT);
  type(&roomRun, "Take 60 frames of the movement", ANSWER_CYCLES);
  alto.writeScreen("shazam.png");
  checkThatTheMovieMoves(&roomRun);
}

TEST_CASE("SHAZAM, in the run shazam.json, spins the basketball of the movie that PARC kept, read as its help says; written to build/InterimTests/shazam-basketball.png" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun roomRun(shazam());
  startShazam(&roomRun);
  type(&roomRun, "Open the movie of PARC", ANSWER_CYCLES);
  type(&roomRun, "Make its movie", ANSWER_CYCLES);
  type(&roomRun, "Name it basketball", ANSWER_CYCLES);
  type(&roomRun, "Read its drawings and play it", ANSWER_CYCLES);
  checkThatTheBasketballSpins(&roomRun);
  roomRun.station(0).writeScreen("shazam-basketball.png");
}

TEST_CASE("The run shazam opened from the snapshot of PARC's movie has a basketball that spins" * doctest::skip(withoutSnapshot(BASKETBALL))) {
  CabledRoomRun roomRun(shazam(), RoomSnapshot(snapshotPath(BASKETBALL)));
  checkThatTheBasketballSpins(&roomRun);
}

TEST_CASE("The run shazam opened from its snapshot has a drawing that moves" * doctest::skip(withoutSnapshot(BALL))) {
  CabledRoomRun roomRun(shazam(), RoomSnapshot(snapshotPath(BALL)));
  checkThatTheMovieMoves(&roomRun);
}

TEST_CASE("A tap of a finger on draw, in the run shazam opened from its snapshot, reaches SHAZAM at any part of a frame of the movie" * doctest::skip(withoutSnapshot(BALL))) {
  const RoomSnapshot snapshot(snapshotPath(BALL));
  for (int tap = 0; tap < TAPS; tap++) {
    CAPTURE(tap);
    CabledRoomRun  roomRun(shazam(), snapshot);
    CabledStation& alto = roomRun.station(0);
    moveTo(&roomRun, DRAW);
    roomRun.runFor(tap * PART_OF_A_FRAME);
    const std::string before = alto.ink(ANSWER);
    alto.click(MouseButton::RED);
    roomRun.runFor(TAP_CYCLES);
    CHECK(alto.ink(ANSWER) != before);
  }
}

TEST_SUITE_END();
