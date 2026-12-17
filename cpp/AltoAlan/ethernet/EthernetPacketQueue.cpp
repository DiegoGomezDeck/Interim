#include "EthernetPacketQueue.hpp"


EthernetPacketQueue::EthernetPacketQueue() :
  _first(0),
  _count(0)
{
  for (int word = 0; word < MAX_WORDS; word++) {
    _words[word] = 0;
  }
  for (int slot = 0; slot < MAX_PACKETS; slot++) {
    _lengths[slot] = 0;
  }
}

bool EthernetPacketQueue::isEmpty() const {
  return _count == 0;
}

void EthernetPacketQueue::enqueue(const EthernetPacket& packet) {
  if (_count == MAX_PACKETS) {
    dropOldest();
  }
  const int slot = (_first + _count) % MAX_PACKETS;
  for (int word = 0; word < packet.length(); word++) {
    _words[firstWordOf(slot) + word] = packet.word(word);
  }
  _lengths[slot] = packet.length();
  _count++;
}

void EthernetPacketQueue::dequeue(EthernetPacket* packet) {
  packet->clear();
  for (int word = 0; word < _lengths[_first]; word++) {
    packet->append(_words[firstWordOf(_first) + word]);
  }
  dropOldest();
}

void EthernetPacketQueue::clear() {
  _first = 0;
  _count = 0;
}

int EthernetPacketQueue::firstWordOf(int slot) const {
  return slot * EthernetPacket::MAX_WORDS;
}

void EthernetPacketQueue::dropOldest() {
  _first = (_first + 1) % MAX_PACKETS;
  _count--;
}
