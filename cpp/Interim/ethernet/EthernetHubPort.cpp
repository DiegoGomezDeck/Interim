#include "EthernetHubPort.hpp"

#include "ethernet/EthernetHub.hpp"
#include "ethernet/EthernetTiming.hpp"


EthernetHubPort::EthernetHubPort(EthernetHub* hub) :
  _hub(hub),
  _noObserver(),
  _observer(&_noObserver),
  _transmitting(false),
  _collisionDetected(false),
  _signalStart(NO_CYCLE),
  _signalEnd(NO_CYCLE),
  _ring(WORDS_ON_CABLE)
{
  for (int word = 0; word < WORDS_ON_CABLE; word++) {
    _words[word]        = 0;
    _wordArrivals[word] = NO_CYCLE;
  }
}

void EthernetHubPort::attach(EthernetTransceiverObserver* observer) {
  _observer = observer;
}

bool EthernetHubPort::carrier() const {
  return _hub->carrierAt(this);
}

void EthernetHubPort::transmit(unsigned short word) {
  const long long cycle = _hub->cycles() + EthernetHub::PROPAGATION_CYCLES;
  if (!_transmitting) {
    _transmitting      = true;
    _collisionDetected = false;
    _signalStart       = cycle;
    _signalEnd         = NO_CYCLE;
    _hub->transmissionStarted();
  }
  const int last      = _ring.addSlot();
  _words[last]        = word;
  _wordArrivals[last] = cycle + EthernetTiming::FIRST_WORD_CYCLES;
}

void EthernetHubPort::endTransmission() {
  stopTransmitting();
}

void EthernetHubPort::abortTransmission() {
  stopTransmitting();
}

void EthernetHubPort::stopTransmitting() {
  _transmitting = false;
  _signalEnd    = _hub->cycles() + EthernetHub::PROPAGATION_CYCLES + EthernetTiming::BIT_CYCLES;
  forgetWordsAfter(_signalEnd);
}

void EthernetHubPort::forgetWordsAfter(long long cycle) {
  while (!_ring.isEmpty() && _wordArrivals[_ring.lastSlot()] > cycle) {
    _ring.removeLast();
  }
}

bool EthernetHubPort::startsSignalAt(long long cycle) const {
  return _signalStart == cycle;
}

bool EthernetHubPort::endsSignalAt(long long cycle) const {
  return _signalEnd == cycle;
}

bool EthernetHubPort::isSignallingAt(long long cycle) const {
  return _signalStart != NO_CYCLE && _signalStart <= cycle && (_signalEnd == NO_CYCLE || cycle < _signalEnd);
}

bool EthernetHubPort::hasWordAt(long long cycle) const {
  return !_ring.isEmpty() && _wordArrivals[_ring.firstSlot()] <= cycle;
}

bool EthernetHubPort::isTransmitting() const {
  return _transmitting;
}

bool EthernetHubPort::isBusyAt(long long cycle) const {
  return _transmitting || !_ring.isEmpty() || cycle < _signalEnd;
}

unsigned short EthernetHubPort::takeWord() {
  const unsigned short word = _words[_ring.firstSlot()];
  _ring.removeFirst();
  return word;
}

void EthernetHubPort::carrierStarted() {
  _observer->carrierStarted();
}

void EthernetHubPort::wordReceived(unsigned short word) {
  _observer->wordReceived(word);
}

void EthernetHubPort::carrierEnded() {
  _observer->carrierEnded();
}

void EthernetHubPort::collisionDetected() {
  if (!_collisionDetected) {
    _observer->collisionDetected();
  }
  _collisionDetected = true;
}
