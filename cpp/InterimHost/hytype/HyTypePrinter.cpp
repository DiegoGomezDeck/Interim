#include "HyTypePrinter.hpp"

#include <algorithm>


HyTypePrinter::HyTypePrinter() :
  _paper(),
  _utilout(0),
  _carriage(0),
  _strikes(0),
  _work(),
  _silence(),
  _noises(&_silence)
{
  rest();
}

void HyTypePrinter::rest() {
  _work.carriageAt(HyTypePaper::partAcross(_carriage));
  _work.paperAt(_paper.partFed());
  _work.startFrame();
}

void HyTypePrinter::connect(PageSink* pageSink) {
  _paper.connect(pageSink);
}

void HyTypePrinter::connectNoises(HardwareNoiseSink* noises) {
  _noises = noises;
}

int HyTypePrinter::displacementIn(unsigned short word) {
  const int magnitude = word & MAGNITUDE;
  return (word & NEGATIVE) != 0 ? -magnitude : magnitude;
}

bool HyTypePrinter::isStrobed(unsigned short word, int strobe) const {
  return (word & strobe) != 0 && (_utilout & strobe) == 0;
}

void HyTypePrinter::outputLatched(long long cycle, unsigned short word) {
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
    _noises->writeNoise(cycle, HardwareNoise::STRIKE, 1);
  }
  _utilout = word;
}

void HyTypePrinter::restore() {
  _carriage = 0;
  _strikes  = 0;
  _work.carriageAt(HyTypePaper::partAcross(_carriage));
}

void HyTypePrinter::moveCarriage(int displacement) {
  _carriage += displacement;
  _strikes   = 0;
  _work.carriageAt(HyTypePaper::partAcross(_carriage));
}

void HyTypePrinter::feedPaper(int displacement) {
  if (_paper.isOutAfter(displacement)) {
    _work.takeNewSheet();
  }
  _paper.feed(displacement);
  _strikes = 0;
  _work.paperAt(_paper.partFed());
}

void HyTypePrinter::print(int character) {
  _paper.strike(character, _carriage, std::min(_strikes, BLACKEST));
  _strikes++;
  _work.struck();
}

unsigned short HyTypePrinter::inputLines(long long cycle) const {
  return READY_WITHOUT_CHECK;
}

const HyTypeWork& HyTypePrinter::work() const {
  return _work;
}

void HyTypePrinter::startFrame() {
  _work.startFrame();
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
  rest();
}
