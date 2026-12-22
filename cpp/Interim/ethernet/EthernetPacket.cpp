#include "EthernetPacket.hpp"


EthernetPacket::EthernetPacket() :
  _length(0)
{
  for (int index = 0; index < MAX_WORDS; index++) {
    _words[index] = 0;
  }
}

int EthernetPacket::length() const {
  return _length;
}

unsigned short EthernetPacket::word(int index) const {
  return _words[index];
}

void EthernetPacket::append(unsigned short word) {
  if (_length == MAX_WORDS) {
    return;
  }
  _words[_length] = word;
  _length++;
}

void EthernetPacket::removeLast() {
  if (_length > 0) {
    _length--;
  }
}

void EthernetPacket::clear() {
  _length = 0;
}

void EthernetPacket::copyFrom(const EthernetPacket& packet) {
  clear();
  for (int index = 0; index < packet.length(); index++) {
    append(packet.word(index));
  }
}

void EthernetPacket::saveTo(SnapshotWriter* writer) const {
  writer->writeInt("length", _length);
  writer->openBlock("words");
  for (int index = 0; index < _length; index++) {
    writer->appendWord(_words[index]);
  }
  writer->closeBlock();
}

void EthernetPacket::restoreFrom(SnapshotReader* reader) {
  _length = reader->readInt("length", _length);
  reader->openBlock("words", _length);
  for (int index = 0; index < _length; index++) {
    _words[index] = reader->nextWord(_words[index]);
  }
  reader->closeBlock();
}
