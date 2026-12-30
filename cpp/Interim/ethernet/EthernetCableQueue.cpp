#include "EthernetCableQueue.hpp"

#include <stdexcept>


EthernetCableQueue::EthernetCableQueue() :
  _ring(CAPACITY)
{
  for (int slot = 0; slot < CAPACITY; slot++) {
    _cycles[slot] = NEVER;
    _events[slot] = EthernetCableEvent::SIGNAL_STARTED;
    _words[slot]  = 0;
  }
}

void EthernetCableQueue::add(long long cycle, EthernetCableEvent event, unsigned short word) {
  if (_ring.isFull()) {
    throw std::logic_error("more events on the Ethernet cable than it holds");
  }
  const int slot = _ring.addSlot();
  _cycles[slot]  = cycle;
  _events[slot]  = event;
  _words[slot]   = word;
}

bool EthernetCableQueue::isEmpty() const {
  return _ring.isEmpty();
}

long long EthernetCableQueue::nextCycle() const {
  return isEmpty() ? NEVER : _cycles[_ring.firstSlot()];
}

bool EthernetCableQueue::isDueAt(long long cycle) const {
  return nextCycle() <= cycle;
}

EthernetCableEvent EthernetCableQueue::nextEvent() const {
  return _events[_ring.firstSlot()];
}

unsigned short EthernetCableQueue::nextWord() const {
  return _words[_ring.firstSlot()];
}

void EthernetCableQueue::removeNext() {
  _ring.removeFirst();
}

void EthernetCableQueue::forgetAfter(long long cycle) {
  while (!isEmpty() && _cycles[_ring.lastSlot()] > cycle) {
    _ring.removeLast();
  }
}
