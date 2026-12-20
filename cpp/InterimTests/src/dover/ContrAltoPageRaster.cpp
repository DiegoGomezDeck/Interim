#include "ContrAltoPageRaster.hpp"


std::vector<unsigned char> ContrAltoPageRaster::bytesOf(const PrintedPage& page, int rowsLater) {
  std::vector<unsigned char> raster;
  for (int row = 0; row < PrintedPage::SCANLINES; row++) {
    for (int word = 0; word < PrintedPage::SCANLINE_WORDS; word++) {
      const unsigned short paper = paperAt(page, row, word, rowsLater);
      raster.push_back((unsigned char) (paper >> BYTE_BITS));
      raster.push_back((unsigned char) (paper & BYTE));
    }
  }
  return raster;
}

unsigned short ContrAltoPageRaster::paperAt(const PrintedPage& page, int row, int word, int rowsLater) {
  if (row < rowsLater) {
    return WHITE;
  }
  return (unsigned short) ~page.word(row - rowsLater, word);
}
