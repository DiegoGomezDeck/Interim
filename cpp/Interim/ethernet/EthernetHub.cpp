#include "EthernetHub.hpp"

#include "ethernet/EthernetHubPort.hpp"

#include <stddef.h>
#include <stdexcept>


EthernetHub::EthernetHub() :
  _portCount(0),
  _cycles(0),
  _heard(NULL),
  _garbled(false),
  _busy(false)
{
  for (int port = 0; port < MAX_PORTS; port++) {
    _ports[port] = NULL;
  }
}

void EthernetHub::plug(EthernetHubPort* port) {
  if (_portCount == MAX_PORTS) {
    throw std::logic_error("no free port on the hub");
  }
  _ports[_portCount] = port;
  _portCount++;
}

long long EthernetHub::cycles() const {
  return _cycles;
}

void EthernetHub::cycle() {
  _cycles++;
  if (!_busy) {
    return;
  }
  carryWords();
  endHeardSignal();
  hearNewSignals();
  endGarbledSignals();
  detectCollisions();
  _busy = isAnyPortBusy();
}

void EthernetHub::transmissionStarted() {
  _busy = true;
}

bool EthernetHub::isBusy() const {
  return _busy;
}

void EthernetHub::carryWords() {
  for (int port = 0; port < _portCount; port++) {
    if (_ports[port]->hasWordAt(_cycles)) {
      const unsigned short word = _ports[port]->takeWord();
      if (_ports[port] == _heard && !_garbled) {
        carryWordToReceivers(word);
      }
    }
  }
}

void EthernetHub::endHeardSignal() {
  if (_heard != NULL && !_garbled && _heard->endsSignalAt(_cycles)) {
    endCarrierAtReceivers();
    _heard = NULL;
  }
}

void EthernetHub::hearNewSignals() {
  int              starting = 0;
  EthernetHubPort* starter  = NULL;
  for (int port = 0; port < _portCount; port++) {
    if (_ports[port]->startsSignalAt(_cycles)) {
      starting++;
      starter = _ports[port];
    }
  }
  if (starting == 1 && _heard == NULL && !_garbled) {
    _heard = starter;
    startCarrierAtReceivers();
  } else if (starting > 0) {
    _garbled = true;
  }
}

void EthernetHub::endGarbledSignals() {
  if (_garbled && !isAnyPortSignalling()) {
    _garbled = false;
    if (_heard != NULL) {
      endCarrierAtReceivers();
      _heard = NULL;
    }
  }
}

void EthernetHub::detectCollisions() {
  for (int port = 0; port < _portCount; port++) {
    if (_ports[port]->isTransmitting() && carrierAt(_ports[port])) {
      _ports[port]->collisionDetected();
    }
  }
}

bool EthernetHub::isAnyPortSignalling() const {
  for (int port = 0; port < _portCount; port++) {
    if (_ports[port]->isSignallingAt(_cycles)) {
      return true;
    }
  }
  return false;
}

bool EthernetHub::isAnyPortBusy() const {
  for (int port = 0; port < _portCount; port++) {
    if (_ports[port]->isBusyAt(_cycles)) {
      return true;
    }
  }
  return false;
}

void EthernetHub::startCarrierAtReceivers() {
  for (int port = 0; port < _portCount; port++) {
    if (_ports[port] != _heard) {
      _ports[port]->carrierStarted();
    }
  }
}

void EthernetHub::carryWordToReceivers(unsigned short word) {
  for (int port = 0; port < _portCount; port++) {
    if (_ports[port] != _heard) {
      _ports[port]->wordReceived(word);
    }
  }
}

void EthernetHub::endCarrierAtReceivers() {
  for (int port = 0; port < _portCount; port++) {
    if (_ports[port] != _heard) {
      _ports[port]->carrierEnded();
    }
  }
}

bool EthernetHub::carrierAt(const EthernetHubPort* port) const {
  for (int other = 0; other < _portCount; other++) {
    if (_ports[other] != port && _ports[other]->isSignallingAt(_cycles)) {
      return true;
    }
  }
  return false;
}
