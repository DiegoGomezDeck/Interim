#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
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
#include <map>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_PACK    = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("simmos.dsk");
static const long long BOOT_CYCLES     = 90000000;
static const long long START_CYCLES    = 1050000000;
static const long long LINE_CYCLES     = 120000000;
static const long long GATE_CYCLES     = 230000000;
static const long long REGISTER_CYCLES = 550000000;
static const long long READ_CYCLES     = 400000000;
static const long long CHIP_CYCLES     = 1100000000;
static const int       TEXT_LEFT       = 16;
static const int       LAST_LINE_TOP   = 169;
static const int       LINE_HEIGHT     = 12;
static const int       LETTER_WIDTH    = 7;
static const int       LETTER_HEIGHT   = 8;

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/simmos-ready.snapshot";
}

static Room simmos() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("simmos.json", runs.text("simmos.json")));
}

static void command(CabledRoomRun* roomRun, const Room& room, const std::string& label, long long cycles) {
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), label));
  roomRun->runFor(cycles);
}

static void start(CabledRoomRun* roomRun, const Room& room) {
  roomRun->runFor(BOOT_CYCLES);
  command(roomRun, room, "Start SimMOS", START_CYCLES);
}

static void tryTheGate(CabledRoomRun* roomRun, const Room& room) {
  command(roomRun, room, "Make a NOR gate", LINE_CYCLES);
  command(roomRun, room, "Say what goes in", LINE_CYCLES);
  command(roomRun, room, "Simulate", GATE_CYCLES);
}

static std::string letterInk(CabledStation* alto, int linesAboveTheLast, size_t column) {
  return alto->ink({ TEXT_LEFT + LETTER_WIDTH * (int) column, LAST_LINE_TOP - LINE_HEIGHT * linesAboveTheLast, LETTER_WIDTH, LETTER_HEIGHT });
}

static std::map<std::string, char> digitsOf(CabledStation* alto, int linesAboveTheLast, const std::string& shown) {
  std::map<std::string, char> digits;
  for (size_t column = 0; column < shown.size(); column++) {
    digits[letterInk(alto, linesAboveTheLast, column)] = shown[column];
  }
  return digits;
}

static std::string signalOn(CabledStation* alto, int linesAboveTheLast, size_t length, const std::map<std::string, char>& digits) {
  std::string signal;
  for (size_t column = 0; column < length; column++) {
    const auto digit = digits.find(letterInk(alto, linesAboveTheLast, column));
    signal += digit == digits.end() ? 'X' : digit->second;
  }
  return signal;
}

static std::vector<std::string> outputs(CabledStation* alto, int count, const std::string& lastInput) {
  const std::map<std::string, char> digits = digitsOf(alto, count + 1, lastInput);
  std::vector<std::string>          signals;
  for (int line = count - 1; line >= 0; line--) {
    signals.push_back(signalOn(alto, line, lastInput.size(), digits));
  }
  return signals;
}

TEST_CASE("SimMOS, started by the commands of simmos.json, finds that three transistors make a NOR gate, 1 only when both inputs are 0, and that a bit goes along the shift register one place in each clock" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = simmos();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  start(&roomRun, room);
  tryTheGate(&roomRun, room);
  alto.writeScreen("simmos-nor.png");
  CHECK(outputs(&alto, 1, "0101") == std::vector<std::string>{"1000"});
  command(&roomRun, room, "Load a shift register", READ_CYCLES);
  command(&roomRun, room, "Simulate", REGISTER_CYCLES);
  alto.writeScreen("simmos-shift-register.png");
  CHECK(outputs(&alto, 4, "110100000000") == std::vector<std::string>{"110100000000", "X11010000000", "XX1101000000", "XXX110100000"});
}

TEST_CASE("SimMOS reads the 581 transistors of bobrow.sim, a chip of PARC, with the commands of simmos.json: what goes into In1, In4 and TransIn comes out nine clocks later, the last one inverted, and Out3 and InvalidOut stay unknown, as the file has nothing that drives them" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = simmos();
  CabledRoomRun  roomRun(room);
  CabledStation& alto = roomRun.station(0);
  start(&roomRun, room);
  command(&roomRun, room, "Load a chip of PARC", READ_CYCLES);
  command(&roomRun, room, "Simulate", CHIP_CYCLES);
  alto.writeScreen("simmos-chip.png");
  const std::vector<std::string> pins = outputs(&alto, 6, "000111111111");
  CHECK(pins[0] == "000000000101");
  CHECK(pins[2] == "XXXXXXXXXXXX");
  CHECK(pins[3] == "000000000110");
  CHECK(pins[4] == "111111111101");
  CHECK(pins[5] == "XXXXXXXXXXXX");
}

TEST_CASE("The run simmos opened from its snapshot has SimMOS loaded, and simulates a NOR gate at once, as the help of the snapshot says" * doctest::skip(!AltoIIPROMs::present() || !std::filesystem::exists(snapshotPath()) || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = simmos();
  CabledRoomRun roomRun(room, RoomSnapshot(snapshotPath()));
  tryTheGate(&roomRun, room);
  CHECK(outputs(&roomRun.station(0), 1, "0101") == std::vector<std::string>{"1000"});
}

TEST_SUITE_END();
