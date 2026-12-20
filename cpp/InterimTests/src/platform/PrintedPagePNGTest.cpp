#include "doctest.h"

#include "dover/PrintedPage.hpp"
#include "printing/PrintedPagePNG.hpp"

#include <memory>
#include <vector>


static const size_t IHDR_DATA = 16;
static const size_t IDAT      = 54;
static const size_t ZLIB_DATA = IDAT + 8 + 2;

static unsigned int bigEndian(const std::vector<unsigned char>& bytes, size_t at) {
  return ((unsigned int) bytes[at] << 24) | ((unsigned int) bytes[at + 1] << 16) | ((unsigned int) bytes[at + 2] << 8) | bytes[at + 3];
}

static std::vector<unsigned char> storedScanlines(const std::vector<unsigned char>& png) {
  std::vector<unsigned char> scanlines;
  size_t                     at   = ZLIB_DATA;
  bool                       last = false;
  while (!last) {
    const size_t bytes = png[at + 1] + 256 * (size_t) png[at + 2];
    last = png[at] == 1;
    scanlines.insert(scanlines.end(), png.begin() + (long) (at + 5), png.begin() + (long) (at + 5 + bytes));
    at += 5 + bytes;
  }
  return scanlines;
}

static bool black(const std::vector<unsigned char>& scanlines, int width, int x, int y) {
  const size_t rowBytes = 1 + (size_t) (width + 7) / 8;
  return (scanlines[(size_t) y * rowBytes + 1 + (size_t) x / 8] & (0x80 >> (x % 8))) == 0;
}

TEST_CASE("PrintedPagePNG stands the sheet up: the first scan-line is the leftmost column and its first bit the bottom pixel, black as 0 in a 1-bit grayscale PNG (Orbit guide 1: scan-lines run bottom to top, the first one on the left; oracle README: raw raster rotated 270 degrees)") {
  const int                        width  = PrintedPage::SCANLINES;
  const int                        height = PrintedPage::SCANLINE_WORDS * 16;
  std::unique_ptr<PrintedPage>     page(new PrintedPage());
  page->setWord(0, 0, 0100000);
  const std::vector<unsigned char> png       = PrintedPagePNG::encode(*page);
  const std::vector<unsigned char> scanlines = storedScanlines(png);
  REQUIRE(bigEndian(png, IHDR_DATA) == (unsigned int) width);
  REQUIRE(bigEndian(png, IHDR_DATA + 4) == (unsigned int) height);
  int blackPixels = 0;
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      blackPixels += black(scanlines, width, x, y) ? 1 : 0;
    }
  }
  CHECK(black(scanlines, width, 0, height - 1));
  CHECK(blackPixels == 1);
}

TEST_CASE("PrintedPagePNG writes the sheet's bits per inch as pHYs, 15118 pixels per metre for Spruce's 384, so that the PNG prints at the size of the paper (Orbit guide 2.2 and 3.1; PNG spec 11.3.5.3)") {
  const size_t                 phys = 8 + 25;
  std::unique_ptr<PrintedPage> page(new PrintedPage());
  page->setBitsPerInch(384);
  const std::vector<unsigned char> png = PrintedPagePNG::encode(*page);
  REQUIRE(png[phys + 4] == 'p');
  CHECK(bigEndian(png, phys + 8) == 15118u);
  CHECK(bigEndian(png, phys + 12) == 15118u);
}
