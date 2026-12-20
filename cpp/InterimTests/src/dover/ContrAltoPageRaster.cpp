#include "ContrAltoPageRaster.hpp"


std::vector<unsigned char> ContrAltoPageRaster::bytesOf(const PrintedPage& page) {
  std::vector<unsigned char> raster;
  for (int scanLine = 0; scanLine < PrintedPage::SCANLINES; scanLine++) {
    for (int word = 0; word < PrintedPage::SCANLINE_WORDS; word++) {
      const unsigned short paper = (unsigned short) ~page.word(scanLine, word);
      raster.push_back((unsigned char) (paper >> BYTE_BITS));
      raster.push_back((unsigned char) (paper & BYTE));
    }
  }
  return raster;
}
