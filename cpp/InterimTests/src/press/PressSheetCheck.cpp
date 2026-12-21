#include "PressSheetCheck.hpp"

#include <cmath>
#include <sstream>


PressSheetCheck::PressSheetCheck(const SpruceWidths& widths, const PrintedSheet& sheet, int shift) :
  _widths(widths),
  _sheet(sheet),
  _shift(shift),
  _inked(0),
  _offPage(0),
  _wrapped(0),
  _rules(0),
  _misses()
{
}

void PressSheetCheck::showCharacter(int fontSet, int font, int character, double x, double y) {
  const CharWidth charWidth = _widths.charWidth(fontSet, font, character);
  if (character == SPACE || charWidth.ds <= 0 || charWidth.db <= 0) {
    return;
  }
  const int         firstScanLine = scanLine(x) + charWidth.os;
  const int         lastScanLine  = firstScanLine + charWidth.ds - 1;
  const int         firstBit      = bit(y) + charWidth.ob;
  const int         lastBit       = firstBit + charWidth.db - 1;
  const bool        ink           = _sheet.inkIn(firstScanLine, lastScanLine, firstBit, lastBit);
  const std::string mark          = std::string(1, (char) character) + " " + std::to_string(fontSet) + "/" + std::to_string(font);
  if (firstBit >= SCAN_LINE_BITS) {
    _offPage++;
    if (ink) {
      miss(mark, x, y, "ink off the page", firstScanLine, lastScanLine, firstBit, lastBit);
    }
  } else if (!ink) {
    miss(mark, x, y, "no ink", firstScanLine, lastScanLine, firstBit, lastBit);
  } else {
    _inked++;
    if (lastBit >= SCAN_LINE_BITS && _sheet.inkIn(firstScanLine, lastScanLine, SCAN_LINE_BITS, lastBit)) {
      _wrapped++;
    }
  }
}

void PressSheetCheck::showRectangle(double x, double y, double width, double height) {
  const int firstScanLine = scanLine(x) + RULE_EDGE;
  const int lastScanLine  = scanLine(x + width) - 1 - RULE_EDGE;
  const int firstBit      = bit(y) + RULE_EDGE;
  const int lastBit       = bit(y + height) - 1 - RULE_EDGE;
  if (_sheet.inkedAll(firstScanLine, lastScanLine, firstBit, lastBit)) {
    _rules++;
  } else {
    miss("rectangle", x, y, "not inked all over", firstScanLine, lastScanLine, firstBit, lastBit);
  }
}

int PressSheetCheck::inked() const {
  return _inked;
}

int PressSheetCheck::offPage() const {
  return _offPage;
}

int PressSheetCheck::wrapped() const {
  return _wrapped;
}

int PressSheetCheck::rules() const {
  return _rules;
}

const std::vector<std::string>& PressSheetCheck::misses() const {
  return _misses;
}

int PressSheetCheck::dots(double micas) {
  return (int) std::lround(micas * DOTS_PER_INCH / MICAS_PER_INCH);
}

int PressSheetCheck::scanLine(double x) const {
  return dots(x) + SCAN_LINE_MARGIN + _shift;
}

int PressSheetCheck::bit(double y) {
  return dots(y) + BIT_MARGIN;
}

void PressSheetCheck::miss(const std::string& mark, double x, double y, const std::string& want, int firstScanLine, int lastScanLine, int firstBit, int lastBit) {
  std::ostringstream message;
  message << mark << " at " << x << "," << y << " micas: " << want << " in scan-lines " << firstScanLine << ".." << lastScanLine << ", bits " << firstBit << ".." << lastBit;
  _misses.push_back(message.str());
}
