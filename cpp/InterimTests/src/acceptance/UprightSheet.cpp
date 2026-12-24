#include "UprightSheet.hpp"

#include "acceptance/InterimOutputs.hpp"
#include "printing/PrintedPagePNG.hpp"
#include "printing/PrintedPageRows.hpp"

#include <algorithm>
#include <fstream>


UprightSheet::UprightSheet(const PrintedPage& page) :
  _png(PrintedPagePNG::encode(page)),
  _rows(PrintedPageRows::of(page))
{
}

bool UprightSheet::isBlack(int row, int column) const {
  return (_rows[(size_t) (row * PrintedPageRows::ROW_BYTES + column / 8)] & (0x80 >> (column % 8))) == 0;
}

bool UprightSheet::hasInk(int row) const {
  const auto start = _rows.begin() + row * PrintedPageRows::ROW_BYTES;
  return std::any_of(start, start + PrintedPageRows::ROW_BYTES, [](unsigned char points) { return points != 0xFF; });
}

int UprightSheet::linesOfText() const {
  int lines = 0;
  for (int row = 1; row < PrintedPageRows::HEIGHT; row++) {
    lines += hasInk(row) && !hasInk(row - 1) ? 1 : 0;
  }
  return lines;
}

int UprightSheet::barsAcross(int row) const {
  int bars = 0;
  for (int column = 1; column < PrintedPageRows::WIDTH; column++) {
    bars += isBlack(row, column) && !isBlack(row, column - 1) ? 1 : 0;
  }
  return bars;
}

std::string UprightSheet::writeTo(const std::string& file) const {
  const std::string path = InterimOutputs::path(file);
  std::ofstream(path, std::ios::binary).write((const char*) _png.data(), (std::streamsize) _png.size());
  return path;
}
