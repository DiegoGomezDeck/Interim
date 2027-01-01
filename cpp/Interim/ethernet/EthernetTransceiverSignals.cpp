#include "EthernetTransceiverSignals.hpp"

#include "ethernet/EthernetController.hpp"

#include <stddef.h>


EthernetTransceiverSignals::EthernetTransceiverSignals() :
  _controller(NULL)
{
}

void EthernetTransceiverSignals::connect(EthernetController* controller) {
  _controller = controller;
}

void EthernetTransceiverSignals::carrierStarted() {
  _controller->carrierStarted();
}

void EthernetTransceiverSignals::wordReceived(unsigned short word) {
  _controller->wordReceived(word);
}

void EthernetTransceiverSignals::carrierEnded(EthernetPacketEnd end) {
  _controller->carrierEnded(end);
}

void EthernetTransceiverSignals::collisionDetected() {
  _controller->collisionDetected();
}
