#include "PoweredTransceiver.hpp"


PoweredTransceiver::PoweredTransceiver(EthernetTransceiver* cable) :
  _cable(cable),
  _isTransmitting(false)
{
}

void PoweredTransceiver::attach(EthernetTransceiverObserver* observer) {
  _cable->attach(observer);
}

bool PoweredTransceiver::carrier() const {
  return _cable->carrier();
}

void PoweredTransceiver::transmit(unsigned short word) {
  _isTransmitting = true;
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

void PoweredTransceiver::powerOff() {
  if (_isTransmitting) {
    abortTransmission();
  }
}
