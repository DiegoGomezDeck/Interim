#include "doctest.h"

#include "dover/PrintedPage.hpp"
#include "fakes/CycleClockFake.hpp"
#include "press/PrintedSheet.hpp"
#include "press/PrintedSheets.hpp"

#include <memory>


TEST_CASE("PrintedSheet finds a PrintedPage's ink in a box of scan-lines and bits, bit 0 the top bit of a scan-line's first word, and its bits wrap round the 4096 of a scan-line as Orbit's 12-bit y address does (Orbit guide 1, Figure 1-2)") {
  std::unique_ptr<PrintedPage> page(new PrintedPage());
  page->setWord(100, 1, 0040000);
  page->setWord(7, 0, 0100000);
  const PrintedSheet sheet(*page);
  CHECK(sheet.inkIn(100, 100, 17, 17));
  CHECK(sheet.inkIn(90, 110, 10, 20));
  CHECK_FALSE(sheet.inkIn(101, 110, 10, 20));
  CHECK_FALSE(sheet.inkIn(100, 100, 18, 30));
  CHECK(sheet.inkIn(7, 7, 4090, 4100));
  CHECK_FALSE(sheet.inkIn(3490, 3600, 0, 4095));
}

TEST_CASE("PrintedSheet is inked all over a box only when every bit in it is ink") {
  std::unique_ptr<PrintedPage> page(new PrintedPage());
  page->setWord(10, 0, 0177777);
  page->setWord(11, 0, 0177776);
  const PrintedSheet sheet(*page);
  CHECK(sheet.inkedAll(10, 11, 0, 14));
  CHECK_FALSE(sheet.inkedAll(10, 11, 0, 15));
}

TEST_CASE("PrintedSheets keeps each page the Dover prints as a PrintedSheet, in the order they come out") {
  std::unique_ptr<PrintedPage> page(new PrintedPage());
  CycleClockFake               clock;
  PrintedSheets                sheets(&clock);
  sheets.pagePrinted(*page);
  page->setWord(0, 0, 0100000);
  sheets.pagePrinted(*page);
  REQUIRE(sheets.count() == 2);
  CHECK_FALSE(sheets.sheet(0).inkIn(0, 0, 0, 0));
  CHECK(sheets.sheet(1).inkIn(0, 0, 0, 0));
}

TEST_CASE("PrintedSheets tells the microcycle each of its sheets came out at") {
  std::unique_ptr<PrintedPage> page(new PrintedPage());
  CycleClockFake               clock;
  PrintedSheets                sheets(&clock);
  clock.advance(7);
  sheets.pagePrinted(*page);
  clock.advance(5);
  sheets.pagePrinted(*page);
  CHECK(sheets.cycle(0) == 7);
  CHECK(sheets.cycle(1) == 12);
}
