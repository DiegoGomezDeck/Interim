#include "HyTypePrinter.hpp"

#include <algorithm>


HyTypePrinter::HyTypePrinter() :
  _paper(),
  _utilout(0),
  _carriage(0),
  _strikes(0)
{
}

void HyTypePrinter::connect(PageSink* pageSink) {
  _paper.connect(pageSink);
}

int HyTypePrinter::displacementIn(unsigned short word) {
  const int magnitude = word & MAGNITUDE;
  return (word & NEGATIVE) != 0 ? -magnitude : magnitude;
}

bool HyTypePrinter::isStrobed(unsigned short word, int strobe) const {
  return (word & strobe) != 0 && (_utilout & strobe) == 0;
}

void HyTypePrinter::outputLatched(long long, unsigned short word) {
  if (isStrobed(word, RESTORE)) {
    restore();
  }
  if (isStrobed(word, CARRIAGE_STROBE)) {
    moveCarriage(displacementIn(word));
  }
  if (isStrobed(word, PAPER_STROBE)) {
    feedPaper(displacementIn(word));
  }
  if (isStrobed(word, DAISY_STROBE) && (word & RIBBON_UP) != 0) {
    print(word & CHARACTER);
  }
  _utilout = word;
}

void HyTypePrinter::restore() {
  _carriage = 0;
  _strikes  = 0;
}

void HyTypePrinter::moveCarriage(int displacement) {
  _carriage += displacement;
  _strikes   = 0;
}

void HyTypePrinter::feedPaper(int displacement) {
  _paper.feed(displacement);
  _strikes = 0;
}

void HyTypePrinter::print(int character) {
  _paper.strike(character, _carriage, std::min(_strikes, BLACKEST));
  _strikes++;
}

unsigned short HyTypePrinter::inputLines() const {
  return READY_WITHOUT_CHECK;
}

void HyTypePrinter::saveTo(SnapshotWriter* writer) const {
  _paper.saveTo(writer);
  writer->writeWord("UTILOUT", _utilout);
  writer->writeInt("carriage", _carriage);
  writer->writeInt("strikes", _strikes);
}

void HyTypePrinter::restoreFrom(SnapshotReader* reader) {
  _paper.restoreFrom(reader);
  _utilout  = reader->readWord("UTILOUT", _utilout);
  _carriage = reader->readInt("carriage", _carriage);
  _strikes  = reader->readInt("strikes", _strikes);
}
