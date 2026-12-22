#include "doctest.h"

#include "Room.hpp"
#include "RoomLane.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/InterimOutputs.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/WebRooms.hpp"
#include "printing/PrintedPagePNG.hpp"
#include "printing/PrintedPageRows.hpp"
#include "session/PrintTray.hpp"

#include <algorithm>
#include <fstream>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_PRINT_PACKS = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("diag.dsk") || !AltoIIDisks::goodDiabloPresent("spruce-server-1.dsk") || !AltoIIDisks::goodDiabloPresent("spruce-server-2.dsk");
static const bool      LONG_SKIPPED        = WITHOUT_PRINT_PACKS || !LongAcceptanceTests::requested();
static const long long EXECUTIVE_CYCLE     = 80000000;
static const long long SERVING_CYCLE       = 140000000;
static const long long PRINTED_CYCLE       = 400000000;
static const int       MEMO_LINES          = 46;
static const int       HEADING_LINES       = 1;
static const int       BREAK_PAGE_BARS     = 12;
static const int       BARS_ONLY_ROW       = 800;

static bool isBlack(const std::vector<unsigned char>& rows, int row, int column) {
  return (rows[(size_t) (row * PrintedPageRows::ROW_BYTES + column / 8)] & (0x80 >> (column % 8))) == 0;
}

static bool hasInk(const std::vector<unsigned char>& rows, int row) {
  const auto start = rows.begin() + row * PrintedPageRows::ROW_BYTES;
  return std::any_of(start, start + PrintedPageRows::ROW_BYTES, [](unsigned char points) { return points != 0xFF; });
}

static int linesOfText(const PrintedPage& page) {
  const std::vector<unsigned char> rows  = PrintedPageRows::of(page);
  int                              lines = 0;
  for (int row = 1; row < PrintedPageRows::HEIGHT; row++) {
    lines += hasInk(rows, row) && !hasInk(rows, row - 1) ? 1 : 0;
  }
  return lines;
}

static int barsAcross(const PrintedPage& page, int row) {
  const std::vector<unsigned char> rows = PrintedPageRows::of(page);
  int                              bars = 0;
  for (int column = 1; column < PrintedPageRows::WIDTH; column++) {
    bars += isBlack(rows, row, column) && !isBlack(rows, row, column - 1) ? 1 : 0;
  }
  return bars;
}

static std::string writeSheet(const PrintedPage& page, const std::string& file) {
  const std::string                path = InterimOutputs::path(file);
  const std::vector<unsigned char> png  = PrintedPagePNG::encode(page);
  std::ofstream(path, std::ios::binary).write((const char*) png.data(), (std::streamsize) png.size());
  return path;
}

TEST_CASE("The web's network-print room puts an Alto II on diag.dsk and a print server on spruce-server-1/-2, with an Orbit and a Dover, on the room's cable as stations 101 and 102: Empress 102'#/H SysGrp.memo on 101 sends the memo to Spruce Server on 102, whose Dover prints 2 sheets, the memo's 46 lines under its heading and Spruce's break page with its 12 bars; written to build/InterimTests/network-print-101.png, network-print-102.png and network-print-sheet-1.png and -2.png (Alto Subsystems, Empress)" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room room = WebRooms::room("network-print.json");
  REQUIRE(room.size() == 2);
  REQUIRE(room.lanes().size() == 1);
  REQUIRE(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().hostAddress() == 0101);
  CHECK(room.machine(1).run().hostAddress() == 0102);
  CabledRoomRun  roomRun(room);
  CabledStation& author  = roomRun.station(0);
  CabledStation& printer = roomRun.station(1);
  roomRun.runUntil(EXECUTIVE_CYCLE);
  printer.type("Spruce Server\r");
  roomRun.runUntil(SERVING_CYCLE);
  author.type("Empress 102'#/H SysGrp.memo\r");
  roomRun.runUntil(PRINTED_CYCLE);
  const std::string authorScreen  = author.writeScreen("network-print-101.png");
  const std::string printerScreen = printer.writeScreen("network-print-102.png");
  INFO(authorScreen);
  INFO(printerScreen);
  const PrintTray& tray = printer.session()->printTray();
  REQUIRE(tray.pages() == 2);
  const std::string memo      = writeSheet(tray.page(0), "network-print-sheet-1.png");
  const std::string breakPage = writeSheet(tray.page(1), "network-print-sheet-2.png");
  INFO(memo);
  INFO(breakPage);
  CHECK(linesOfText(tray.page(0)) == HEADING_LINES + MEMO_LINES);
  CHECK(barsAcross(tray.page(1), BARS_ONLY_ROW) == BREAK_PAGE_BARS);
}

TEST_SUITE_END();
