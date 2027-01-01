#include "EthernetHubPort.hpp"

#include "ethernet/EthernetHub.hpp"
#include "ethernet/EthernetTiming.hpp"


EthernetHubPort::EthernetHubPort() :
  _noObserver(),
  _observer(&_noObserver),
  _cycles(0),
  _transmitting(false),
  _collisionDetected(false),
  _lastWordArrival(0),
  _signalsHeard(0),
  _sent(),
  _arriving()
{
}

void EthernetHubPort::pluggedAt(long long cycle) {
  _cycles = cycle;
}

void EthernetHubPort::attach(EthernetTransceiverObserver* observer) {
  _observer = observer;
}

bool EthernetHubPort::carrier() const {
  return _signalsHeard > 0;
}

void EthernetHubPort::transmit(unsigned short word) {
  const long long arrival = _cycles + EthernetHub::PROPAGATION_CYCLES;
  if (!_transmitting) {
    _transmitting      = true;
    _collisionDetected = false;
    _sent.add(arrival, EthernetCableEvent::SIGNAL_STARTED, NO_WORD);
  }
  _lastWordArrival = arrival + EthernetTiming::FIRST_WORD_CYCLES;
  _sent.add(_lastWordArrival, EthernetCableEvent::PACKET_WORD, word);
}

void EthernetHubPort::endTransmission() {
  const long long arrival = lastBitArrival();
  stopTransmitting(arrival > _lastWordArrival ? arrival : _lastWordArrival, EthernetCableEvent::SIGNAL_ENDED);
}

void EthernetHubPort::abortTransmission() {
  stopTransmitting(lastBitArrival(), EthernetCableEvent::SIGNAL_CUT);
}

long long EthernetHubPort::lastBitArrival() const {
  return _cycles + EthernetHub::PROPAGATION_CYCLES + EthernetTiming::BIT_CYCLES;
}

void EthernetHubPort::stopTransmitting(long long arrival, EthernetCableEvent event) {
  if (_transmitting) {
    _transmitting = false;
    _sent.forgetAfter(arrival);
    _sent.add(arrival, event, NO_WORD);
  }
}

long long EthernetHubPort::cycles() const {
  return _cycles;
}

void EthernetHubPort::cycle() {
  _cycles++;
  hearArrived();
}

void EthernetHubPort::hearArrived() {
  while (_arriving.isDueAt(_cycles)) {
    hearNext();
  }
  detectCollision();
}

void EthernetHubPort::hearNext() {
  const EthernetCableEvent event = _arriving.nextEvent();
  const unsigned short     word  = _arriving.nextWord();
  _arriving.removeNext();
  if (event == EthernetCableEvent::SIGNAL_STARTED) {
    _signalsHeard++;
  } else if (event == EthernetCableEvent::SIGNAL_ENDED) {
    _signalsHeard--;
  } else if (event == EthernetCableEvent::PACKET_STARTED) {
    _observer->carrierStarted();
  } else if (event == EthernetCableEvent::PACKET_WORD) {
    _observer->wordReceived(word);
  } else {
    _observer->carrierEnded((EthernetPacketEnd) word);
  }
}

void EthernetHubPort::detectCollision() {
  if (_transmitting && !_collisionDetected && carrier()) {
    _observer->collisionDetected();
    _collisionDetected = true;
  }
}

EthernetCableQueue* EthernetHubPort::sent() {
  return &_sent;
}

EthernetCableQueue* EthernetHubPort::arriving() {
  return &_arriving;
}

bool EthernetHubPort::isSilent() const {
  return !_transmitting && !carrier() && _sent.isEmpty() && _arriving.isEmpty();
}
