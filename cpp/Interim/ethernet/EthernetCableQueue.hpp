#ifndef EthernetCableQueue_hpp
#define EthernetCableQueue_hpp

#include "ethernet/EthernetCableEvent.hpp"
#include "words/RingIndex.hpp"


class EthernetCableQueue {
public:
  static const int       CAPACITY = 1024;
  static const long long NEVER    = 0x7FFFFFFFFFFFFFFFLL;

private:
  long long          _cycles[CAPACITY];
  EthernetCableEvent _events[CAPACITY];
  unsigned short     _words[CAPACITY];
  RingIndex          _ring;

public:
  EthernetCableQueue();

  void add(long long cycle, EthernetCableEvent event, unsigned short word);

  bool isEmpty() const;

  long long nextCycle() const;

  bool isDueAt(long long cycle) const;

  EthernetCableEvent nextEvent() const;

  unsigned short nextWord() const;

  void removeNext();

  void forgetAfter(long long cycle);

};


#endif
