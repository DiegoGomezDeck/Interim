#include "PoweredTransceiver.hpp"


PoweredTransceiver::PoweredTransceiver(EthernetTransceiver* cable) :
  _cable(cable),
  _noObserver(),
  _observer(&_noObserver),
  _isTransmitting(false),
  _activity()
{
}

void PoweredTransceiver::attach(EthernetTransceiverObserver* observer) {
  _observer = observer;
  _cable->attach(this);
}

bool PoweredTransceiver::carrier() const {
  return _cable->carrier();
}

void PoweredTransceiver::transmit(unsigned short word) {
  _isTransmitting = true;
  _activity.wordSent();
  _cable->transmit(word);
}

void PoweredTransceiver::endTransmission() {
  _isTransmitting = false;
  _cable->endTransmission();
}

void PoweredTransceiver::abortTransmission() {
  _isTransmitting = false;
  _cable->abortTransmission();
}

void PoweredTransceiver::carrierStarted() {
  _observer->carrierStarted();
}

void PoweredTransceiver::wordReceived(unsigned short word) {
  _activity.wordReceived();
  _observer->wordReceived(word);
}

void PoweredTransceiver::carrierEnded(EthernetPacketEnd end) {
  _observer->carrierEnded(end);
}

void PoweredTransceiver::collisionDetected() {
  _activity.collided();
  _observer->collisionDetected();
}

const CableActivity& PoweredTransceiver::activity() const {
  return _activity;
}

void PoweredTransceiver::startFrame() {
  _activity.startFrame();
}

void PoweredTransceiver::powerOff() {
  if (_isTransmitting) {
    abortTransmission();
  }
}
