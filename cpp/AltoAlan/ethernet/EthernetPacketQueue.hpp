#ifndef EthernetPacketQueue_hpp
#define EthernetPacketQueue_hpp

#include "ethernet/EthernetPacket.hpp"


class EthernetPacketQueue {
private:
  static const int MAX_PACKETS = 32;
  static const int MAX_WORDS   = MAX_PACKETS * EthernetPacket::MAX_WORDS;

  unsigned short _words[MAX_WORDS];
  int            _lengths[MAX_PACKETS];
  int            _first;
  int            _count;

  int firstWordOf(int slot) const;

  void dropOldest();

public:
  EthernetPacketQueue();

  bool isEmpty() const;

  void enqueue(const EthernetPacket& packet);

  void dequeue(EthernetPacket* packet);

  void clear();

};


#endif
