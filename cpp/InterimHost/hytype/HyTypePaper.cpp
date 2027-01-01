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
  const int top  = topOf(_line) + spread / SPREAD_DOTS;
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

int HyTypePaper::topOf(int line) {
  return TOP_EDGE + dots(line, UNITS_PER_INCH) - DaisyWheel::BASELINE;
}

bool HyTypePaper::hasInkAt(int top, int column) const {
  const int last = ROWS - 1 - top;
  int       bit  = last - DaisyWheel::HEIGHT + 1;
  while (bit <= last) {
    const int word = bit / WORD_BITS;
    const int ink  = _sheet->word(column, word);
    if ((ink & (LEFTMOST_BIT >> (bit % WORD_BITS))) != 0) {
      return true;
    }
    bit = ink == 0 ? (word + 1) * WORD_BITS : bit + 1;
  }
  return false;
}

void HyTypePaper::addLettersOf(int line, std::vector<HyTypeStrike>* letters) const {
  const int    top   = topOf(line);
  const double width = SHEET_WIDTH_INCHES * DOTS_PER_INCH;
  int          dot   = 0;
  while (dot < width) {
    if (hasInkAt(top, dot)) {
      letters->push_back(HyTypeStrike(dot / width, (double) line / SHEET_UNITS));
      dot += DaisyWheel::WIDTH;
    }
    else {
      dot++;
    }
  }
}

std::vector<HyTypeStrike> HyTypePaper::letters() const {
  std::vector<HyTypeStrike> letters;
  for (int line = _line % LINE_UNITS; line < SHEET_UNITS; line += LINE_UNITS) {
    addLettersOf(line, &letters);
  }
  return letters;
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
