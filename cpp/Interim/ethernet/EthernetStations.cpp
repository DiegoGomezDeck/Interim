#include "EthernetStations.hpp"

#include "ethernet/StationCrystal.hpp"


EthernetStations::EthernetStations() :
  _hub(),
  _count(0),
  _ordered(),
  _turns(&_ordered)
{
}

EthernetStations::~EthernetStations() {
  for (int station = 0; station < _count; station++) {
    delete _ports[station];
  }
}

void EthernetStations::add(EthernetStation* station) {
  EthernetHubPort* const port = new EthernetHubPort();
  _hub.plug(port);
  _stations[_count] = station;
  _ports[_count]    = port;
  _count++;
  station->plugInto(port);
}

void EthernetStations::giveTurnsWith(EthernetTurns* turns) {
  _turns = turns;
}

int EthernetStations::size() const {
  return _count;
}

void EthernetStations::run(int cycles) {
  int left = cycles;
  findRunning();
  while (left > 0) {
    const int turn = left < EthernetHub::PROPAGATION_CYCLES ? left : EthernetHub::PROPAGATION_CYCLES;
    _turns->take(this, turn);
    _hub.endTurn(turn);
    left -= turn;
  }
}

void EthernetStations::findRunning() {
  for (int station = 0; station < _count; station++) {
    _running[station] = !_stations[station]->isHalted();
  }
}

void EthernetStations::takeTurn(int station, int cycles) {
  const int cyclesToNextGain = StationCrystal(station).cyclesToNextGain(_stations[station]->cycles());
  for (int cycle = 0; cycle < cycles; cycle++) {
    if (_running[station]) {
      _stations[station]->cycle();
      if (cycle == cyclesToNextGain) {
        _stations[station]->cycle();
      }
    }
    _ports[station]->cycle();
  }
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
  return _hub.isSilent();
}

long long EthernetStations::cycles() const {
  return _hub.cycles();
}
