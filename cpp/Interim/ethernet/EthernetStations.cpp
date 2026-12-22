#include "EthernetStations.hpp"


EthernetStations::EthernetStations() :
  _hub(),
  _count(0)
{
}

EthernetStations::~EthernetStations() {
  for (int station = 0; station < _count; station++) {
    delete _ports[station];
  }
}

void EthernetStations::add(EthernetStation* station) {
  EthernetHubPort* const port = new EthernetHubPort(&_hub);
  _hub.plug(port);
  _stations[_count] = station;
  _ports[_count]    = port;
  _count++;
  station->plugInto(port);
}

void EthernetStations::run(int cycles) {
  findRunning();
  for (int ran = 0; ran < cycles; ran++) {
    cycle();
  }
}

void EthernetStations::findRunning() {
  for (int station = 0; station < _count; station++) {
    _running[station] = !_stations[station]->isHalted();
  }
}

void EthernetStations::cycle() {
  for (int station = 0; station < _count; station++) {
    if (_running[station]) {
      _stations[station]->cycle();
    }
  }
  _hub.cycle();
}

bool EthernetStations::isHalted() const {
  for (int station = 0; station < _count; station++) {
    if (!_stations[station]->isHalted()) {
      return false;
    }
  }
  return true;
}

bool EthernetStations::isCableSilent() const {
  for (int station = 0; station < _count; station++) {
    if (_ports[station]->isTransmitting() || _ports[station]->isSignallingAt(_hub.cycles())) {
      return false;
    }
  }
  return true;
}

long long EthernetStations::cycles() const {
  return _hub.cycles();
}
