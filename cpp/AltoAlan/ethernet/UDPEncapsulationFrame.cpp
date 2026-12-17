#include "UDPEncapsulationFrame.hpp"

#include "words/Word16.hpp"


UDPEncapsulationFrame::UDPEncapsulationFrame() :
  _length(0)
{
  for (int index = 0; index < MAX_BYTES; index++) {
    _bytes[index] = 0;
  }
}

int UDPEncapsulationFrame::length() const {
  return _length;
}

int UDPEncapsulationFrame::byteAt(int index) const {
  return _bytes[index];
}

void UDPEncapsulationFrame::clear() {
  _length = 0;
}

void UDPEncapsulationFrame::appendByte(int value) {
  if (_length == MAX_BYTES) {
    return;
  }
  _bytes[_length] = value & BYTE_MASK;
  _length++;
}

void UDPEncapsulationFrame::encode(const EthernetPacket& packet) {
  clear();
  appendWord(Word16::fromInt(packet.length()));
  for (int index = 0; index < packet.length(); index++) {
    appendWord(packet.word(index));
  }
}

bool UDPEncapsulationFrame::holdsPacket() const {
  return _length >= MIN_BYTES && LENGTH_BYTES + 2 * packetLength() <= _length;
}

void UDPEncapsulationFrame::decodeInto(EthernetPacket* packet) const {
  packet->clear();
  for (int index = 0; index < packetLength(); index++) {
    packet->append(wordAt(LENGTH_BYTES + 2 * index));
  }
}

void UDPEncapsulationFrame::appendWord(unsigned short word) {
  appendByte(word >> BYTE_BITS);
  appendByte(word & BYTE_MASK);
}

unsigned short UDPEncapsulationFrame::wordAt(int index) const {
  return Word16::fromInt((_bytes[index] << BYTE_BITS) | _bytes[index + 1]);
}

int UDPEncapsulationFrame::packetLength() const {
  return _length < LENGTH_BYTES ? 0 : wordAt(0);
}
