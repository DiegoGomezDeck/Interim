#include "DisplayFIFO.hpp"


DisplayFIFO::DisplayFIFO() :
  _ra(0),
  _wa(0)
{
  for (int address = 0; address < RAM_WORDS; address++) {
    _ram[address] = 0;
  }
}

int DisplayFIFO::count() const {
  return (_wa - _ra + RAM_WORDS) % RAM_WORDS;
}

bool DisplayFIFO::isEmpty() const {
  return count() == 0;
}

bool DisplayFIFO::stopwake() const {
  return count() >= STOPWAKE_WORDS;
}

void DisplayFIFO::load(unsigned short word) {
  _ram[_wa] = word;
  _wa       = (_wa + 1) % RAM_WORDS;
}

unsigned short DisplayFIFO::take() {
  const unsigned short word = _ram[_ra];
  _ra = (_ra + 1) % RAM_WORDS;
  return word;
}

void DisplayFIFO::clear() {
  _ra = 0;
  _wa = 0;
}

void DisplayFIFO::saveTo(SnapshotWriter* writer) const {
  writer->openBlock("RAM");
  for (int address = 0; address < RAM_WORDS; address++) {
    writer->appendWord(_ram[address]);
  }
  writer->closeBlock();
  writer->writeInt("RA", _ra);
  writer->writeInt("WA", _wa);
}

void DisplayFIFO::restoreFrom(SnapshotReader* reader) {
  reader->openBlock("RAM", RAM_WORDS);
  for (int address = 0; address < RAM_WORDS; address++) {
    _ram[address] = reader->nextWord(_ram[address]);
  }
  reader->closeBlock();
  _ra = reader->readInt("RA", _ra);
  _wa = reader->readInt("WA", _wa);
}
