#include "HyTypePrinter.hpp"

#include "words/Word16.hpp"

#include <algorithm>
#include <string>


static const std::string    TIMING     = "timing";
static const unsigned short NO_CURRENT = 0;

HyTypePrinter::HyTypePrinter() :
  _paper(),
  _utilout(0),
  _carriage(0),
  _strikes(0),
  _work(),
  _timing(),
  _hasStrikeToSound(false),
  _silence(),
  _noises(&_silence)
{
  rest();
}

void HyTypePrinter::rest() {
  _hasStrikeToSound = false;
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
    restore(cycle);
  }
  if (isStrobed(word, CARRIAGE_STROBE)) {
    moveCarriage(cycle, displacementIn(word));
  }
  if (isStrobed(word, PAPER_STROBE)) {
    feedPaper(cycle, displacementIn(word));
  }
  if (isStrobed(word, DAISY_STROBE)) {
    strike(cycle, word);
  }
  _utilout = word;
}

void HyTypePrinter::plugged() {
  _timing.rest();
  _utilout          = NO_CURRENT;
  _hasStrikeToSound = false;
}

void HyTypePrinter::restore(long long cycle) {
  _timing.restore(cycle);
  _carriage = 0;
  _strikes  = 0;
  _work.carriageAt(HyTypePaper::partAcross(_carriage));
}

void HyTypePrinter::moveCarriage(long long cycle, int displacement) {
  _timing.moveCarriage(cycle, displacement);
  _carriage += displacement;
  _strikes   = 0;
  _work.carriageAt(HyTypePaper::partAcross(_carriage));
}

void HyTypePrinter::feedPaper(long long cycle, int displacement) {
  _timing.feedPaper(cycle, displacement);
  if (_paper.isOutAfter(displacement)) {
    _work.takeNewSheet();
  }
  _paper.feed(displacement);
  _strikes = 0;
  _work.paperAt(_paper.partFed());
}

void HyTypePrinter::strike(long long cycle, unsigned short word) {
  const int character = word & CHARACTER;
  soundStrike();
  _timing.strike(cycle, character);
  if ((word & RIBBON_UP) != 0) {
    print(character);
    _hasStrikeToSound = true;
  }
}

void HyTypePrinter::soundStrike() {
  if (_hasStrikeToSound) {
    _noises->writeNoise(_timing.lastStrike(), HardwareNoise::STRIKE, 1);
    _hasStrikeToSound = false;
  }
}

void HyTypePrinter::print(int character) {
  _paper.strike(character, _carriage, std::min(_strikes, BLACKEST));
  _strikes++;
  _work.struck();
}

unsigned short HyTypePrinter::inputLines(long long cycle) const {
  const int paper    = _timing.isPaperReady(cycle) ? 0 : PAPER_STROBE;
  const int daisy    = _timing.isWheelReady(cycle) ? 0 : DAISY_STROBE;
  const int carriage = _timing.isCarriageReady(cycle) ? 0 : CARRIAGE_STROBE;
  return Word16::fromInt(READY_WITHOUT_CHECK | paper | daisy | carriage);
}

const HyTypeWork& HyTypePrinter::work() const {
  return _work;
}

void HyTypePrinter::startFrame(long long cycle) {
  if (cycle >= _timing.lastStrike()) {
    soundStrike();
  }
  _work.startFrame();
}

void HyTypePrinter::saveTo(SnapshotWriter* writer) const {
  _paper.saveTo(writer);
  writer->writeWord("UTILOUT", _utilout);
  writer->writeInt("carriage", _carriage);
  writer->writeInt("strikes", _strikes);
  writer->openSection(TIMING);
  _timing.saveTo(writer);
  writer->closeSection();
}

void HyTypePrinter::restoreFrom(SnapshotReader* reader) {
  _paper.restoreFrom(reader);
  _utilout  = reader->readWord("UTILOUT", _utilout);
  _carriage = reader->readInt("carriage", _carriage);
  _strikes  = reader->readInt("strikes", _strikes);
  restoreTimingFrom(reader);
  rest();
  _work.recover(_paper.letters());
}

void HyTypePrinter::restoreTimingFrom(SnapshotReader* reader) {
  _timing.rest();
  if (reader->has(TIMING)) {
    reader->openSection(TIMING);
    _timing.restoreFrom(reader);
    reader->closeSection();
  }
}
