#include "HyTypePaper.hpp"

#include "hytype/DaisyWheel.hpp"
#include "words/Conversions.hpp"

#include <algorithm>


HyTypePaper::HyTypePaper() :
  _noPageSink(),
  _pageSink(&_noPageSink),
  _sheet(new PrintedPage()),
  _line(FIRST_LINE)
{
  _sheet->setBitsPerInch(DOTS_PER_INCH);
}

HyTypePaper::~HyTypePaper() {
  delete _sheet;
}

void HyTypePaper::connect(PageSink* pageSink) {
  _pageSink = pageSink;
}

void HyTypePaper::feed(int displacement) {
  _line = std::max(_line + displacement, 0);
  while (_line >= SHEET_UNITS) {
    ejectSheet();
  }
}

bool HyTypePaper::isOutAfter(int displacement) const {
  return _line + displacement >= SHEET_UNITS;
}

double HyTypePaper::partFed() const {
  return (double) _line / SHEET_UNITS;
}

double HyTypePaper::partAcross(int carriage) {
  return (carriage - LEFT_EDGE) / (CARRIAGE_PER_INCH * SHEET_WIDTH_INCHES);
}

void HyTypePaper::ejectSheet() {
  _pageSink->pagePrinted(*_sheet);
  _sheet->clear();
  _line -= SHEET_UNITS;
}

void HyTypePaper::strike(int character, int carriage, int spread) {
  const int top  = TOP_EDGE + dots(_line, UNITS_PER_INCH) - DaisyWheel::BASELINE + spread / SPREAD_DOTS;
  const int left = dots(carriage - LEFT_EDGE, CARRIAGE_PER_INCH) + spread % SPREAD_DOTS;
  for (int row = 0; row < DaisyWheel::HEIGHT; row++) {
    for (int column = 0; column < DaisyWheel::WIDTH; column++) {
      if (DaisyWheel::hasInk(character, row, column)) {
        ink(top + row, left + column);
      }
    }
  }
}

void HyTypePaper::ink(int row, int column) {
  if (row < 0 || row >= ROWS || column < 0 || column >= PrintedPage::SCANLINES) {
    return;
  }
  const int bit  = ROWS - 1 - row;
  const int word = bit / WORD_BITS;
  _sheet->setWord(column, word, Conversions::toUnsignedShort(_sheet->word(column, word) | (LEFTMOST_BIT >> (bit % WORD_BITS))));
}

int HyTypePaper::dots(int units, int unitsPerInch) {
  return units * DOTS_PER_INCH / unitsPerInch;
}

void HyTypePaper::saveTo(SnapshotWriter* writer) const {
  writer->openSection("sheet");
  _sheet->saveTo(writer);
  writer->closeSection();
  writer->writeInt("line", _line);
}

void HyTypePaper::restoreFrom(SnapshotReader* reader) {
  reader->openSection("sheet");
  _sheet->restoreFrom(reader);
  reader->closeSection();
  _line = reader->readInt("line", _line);
}
