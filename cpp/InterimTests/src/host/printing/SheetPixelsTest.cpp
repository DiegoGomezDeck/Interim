#include "doctest.h"

#include "dover/PrintedPage.hpp"
#include "printing/SheetPixels.hpp"

#include <memory>


TEST_CASE("SheetPixels stands a sheet up, 8 pixels to a byte and 0 for black: the first bit of the first scan-line is the bottom left pixel, the last one of the last the top right") {
  const std::unique_ptr<PrintedPage> sheet(new PrintedPage());
  sheet->setWord(0, 0, 0100000);
  sheet->setWord(PrintedPage::SCANLINES - 1, PrintedPage::SCANLINE_WORDS - 1, 1);
  CHECK(SheetPixels::byteAt(*sheet, SheetPixels::HEIGHT - 1, 0) == 0x7F);
  CHECK(SheetPixels::byteAt(*sheet, 0, SheetPixels::ROW_BYTES - 1) == 0xEF);
  CHECK(SheetPixels::byteAt(*sheet, 0, 0) == 0xFF);
}
