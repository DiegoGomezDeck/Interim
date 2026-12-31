#include "OrderedEthernetTurns.hpp"

#include "ethernet/EthernetStations.hpp"


void OrderedEthernetTurns::take(EthernetStations* stations, int cycles) {
  for (int station = 0; station < stations->size(); station++) {
    stations->takeTurn(station, cycles);
  }
}
