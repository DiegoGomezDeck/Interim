#include "EthernetHub.hpp"

#include "ethernet/EthernetHubPort.hpp"
#include "ethernet/EthernetTiming.hpp"
#include "words/Word16.hpp"

#include <stddef.h>
#include <stdexcept>


EthernetHub::EthernetHub() :
  _portCount(0),
  _cycles(0),
  _signalling(0),
  _heard(NO_PORT),
  _garbled(false),
  _cut(false),
  _wordBoundary(0)
{
  for (int port = 0; port < MAX_PORTS; port++) {
    _ports[port] = NULL;
  }
}

void EthernetHub::plug(EthernetHubPort* port) {
  if (_portCount == MAX_PORTS) {
    throw std::logic_error("no free port on the hub");
  }
  if (!isSilent()) {
    throw std::logic_error("a port is plugged into the hub while a packet is on the cable");
  }
  port->pluggedAt(_cycles);
  _ports[_portCount] = port;
  _portCount++;
}

long long EthernetHub::cycles() const {
  return _cycles;
}

void EthernetHub::endTurn(int cycles) {
  _cycles += cycles;
  carrySent();
  for (int port = 0; port < _portCount; port++) {
    _ports[port]->hearArrived();
  }
}

bool EthernetHub::isSilent() const {
  for (int port = 0; port < _portCount; port++) {
    if (!_ports[port]->isSilent()) {
      return false;
    }
  }
  return true;
}

void EthernetHub::carrySent() {
  const long long unknown = _cycles + PROPAGATION_CYCLES;
  for (long long cycle = nextArrival(); cycle < unknown; cycle = nextArrival()) {
    carryArrivalsAt(cycle);
  }
}

long long EthernetHub::nextArrival() const {
  long long next = EthernetCableQueue::NEVER;
  for (int port = 0; port < _portCount; port++) {
    const long long arrival = _ports[port]->sent()->nextCycle();
    if (arrival < next) {
      next = arrival;
    }
  }
  return next;
}

void EthernetHub::carryArrivalsAt(long long cycle) {
  carryWords(cycle);
  endSignals(cycle);
  startSignals(cycle);
  endGarbledSignals(cycle);
}

void EthernetHub::carryWords(long long cycle) {
  for (int port = 0; port < _portCount; port++) {
    if (hasSent(port, EthernetCableEvent::PACKET_WORD, cycle)) {
      const unsigned short word = _ports[port]->sent()->nextWord();
      _ports[port]->sent()->removeNext();
      if (port == _heard && !_garbled) {
        _wordBoundary = cycle;
        tellOthers(port, cycle, EthernetCableEvent::PACKET_WORD, word);
      }
    }
  }
}

void EthernetHub::endSignals(long long cycle) {
  for (int port = 0; port < _portCount; port++) {
    if (hasSent(port, EthernetCableEvent::SIGNAL_ENDED, cycle)) {
      endSignal(port, cycle);
    } else if (hasSent(port, EthernetCableEvent::SIGNAL_CUT, cycle)) {
      _cut = port == _heard;
      endSignal(port, cycle);
    }
  }
}

void EthernetHub::endSignal(int port, long long cycle) {
  _ports[port]->sent()->removeNext();
  _signalling--;
  tellOthers(port, cycle, EthernetCableEvent::SIGNAL_ENDED, NO_WORD);
  if (port == _heard && !_garbled) {
    endPacket(cycle);
  }
}

void EthernetHub::startSignals(long long cycle) {
  int starting = 0;
  int starter  = NO_PORT;
  for (int port = 0; port < _portCount; port++) {
    if (hasSent(port, EthernetCableEvent::SIGNAL_STARTED, cycle)) {
      _ports[port]->sent()->removeNext();
      tellOthers(port, cycle, EthernetCableEvent::SIGNAL_STARTED, NO_WORD);
      starting++;
      starter = port;
    }
  }
  _signalling += starting;
  if (starting == 1 && _heard == NO_PORT && !_garbled) {
    _heard        = starter;
    _cut          = false;
    _wordBoundary = cycle + EthernetTiming::BIT_CYCLES;
    tellOthers(starter, cycle, EthernetCableEvent::PACKET_STARTED, NO_WORD);
  } else if (starting > 0) {
    _garbled = true;
  }
}

void EthernetHub::endGarbledSignals(long long cycle) {
  if (_garbled && _signalling == 0) {
    if (_heard != NO_PORT) {
      endPacket(cycle);
    }
    _garbled = false;
  }
}

void EthernetHub::endPacket(long long cycle) {
  tellOthers(_heard, cycle, EthernetCableEvent::PACKET_ENDED, Word16::fromInt((int) packetEndAt(cycle)));
  _heard = NO_PORT;
}

EthernetPacketEnd EthernetHub::packetEndAt(long long cycle) const {
  if (!_cut && !_garbled) {
    return EthernetPacketEnd::WHOLE;
  }
  const bool onWordBoundary = (cycle - _wordBoundary) % EthernetTiming::WORD_CYCLES == 0;
  return onWordBoundary ? EthernetPacketEnd::BAD_CRC : EthernetPacketEnd::INCOMPLETE;
}

bool EthernetHub::hasSent(int port, EthernetCableEvent event, long long cycle) const {
  EthernetCableQueue* const sent = _ports[port]->sent();
  return sent->isDueAt(cycle) && sent->nextEvent() == event;
}

void EthernetHub::tellOthers(int sender, long long cycle, EthernetCableEvent event, unsigned short word) {
  for (int port = 0; port < _portCount; port++) {
    if (port != sender) {
      _ports[port]->arriving()->add(cycle, event, word);
    }
  }
}
