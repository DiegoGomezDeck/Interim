#include "EthernetHubPort.hpp"

#include "ethernet/EthernetHub.hpp"
#include "ethernet/EthernetTiming.hpp"

#include <stddef.h>


EthernetHubPort::EthernetHubPort(EthernetHub* hub) :
  _hub(hub),
  _observer(NULL),
  _transmitting(false),
  _collisionDetected(false),
  _signalStart(NO_CYCLE),
  _signalEnd(NO_CYCLE),
  _firstWord(0),
  _wordCount(0)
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
  }
  const int last      = (_firstWord + _wordCount) % WORDS_ON_CABLE;
  _words[last]        = word;
  _wordArrivals[last] = cycle + EthernetTiming::FIRST_WORD_CYCLES;
  _wordCount++;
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
  while (_wordCount > 0 && _wordArrivals[(_firstWord + _wordCount - 1) % WORDS_ON_CABLE] > cycle) {
    _wordCount--;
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
  return _wordCount > 0 && _wordArrivals[_firstWord] <= cycle;
}

bool EthernetHubPort::isTransmitting() const {
  return _transmitting;
}

unsigned short EthernetHubPort::takeWord() {
  const unsigned short word = _words[_firstWord];
  _firstWord = (_firstWord + 1) % WORDS_ON_CABLE;
  _wordCount--;
  return word;
}

void EthernetHubPort::carrierStarted() {
  if (_observer != NULL) {
    _observer->carrierStarted();
  }
}

void EthernetHubPort::wordReceived(unsigned short word) {
  if (_observer != NULL) {
    _observer->wordReceived(word);
  }
}

void EthernetHubPort::carrierEnded() {
  if (_observer != NULL) {
    _observer->carrierEnded();
  }
}

void EthernetHubPort::collisionDetected() {
  if (!_collisionDetected && _observer != NULL) {
    _observer->collisionDetected();
  }
  _collisionDetected = true;
}
