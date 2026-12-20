#include "doctest.h"

#include "dover/ContrAltoPageRaster.hpp"
#include "dover/PrintedPage.hpp"

#include <memory>
#include <vector>


TEST_CASE("ContrAltoPageRaster lays a PrintedPage out as ContrAlto 2's DoverROS raster, which its oracle hashes: 3500 rows of 512 bytes, one per scan-line, MSB first and 0 for black, so that ink bit 0 of word 0 of scan-line 0 is the top bit of byte 0 (ContrAlto 2 DoverROS; oracle README pages.txt)") {
  const int                    rowBytes = 512;
  std::unique_ptr<PrintedPage> page(new PrintedPage());
  page->setWord(0, 0, 0100000);
  page->setWord(1, 255, 1);
  const std::vector<unsigned char> raster = ContrAltoPageRaster::bytesOf(*page);
  CHECK(raster.size() == (size_t) (PrintedPage::SCANLINES * rowBytes));
  CHECK(raster[0] == 0x7F);
  CHECK(raster[1] == 0xFF);
  CHECK(raster[rowBytes + 510] == 0xFF);
  CHECK(raster[rowBytes + 511] == 0xFE);
  CHECK(raster[2 * rowBytes] == 0xFF);
}
