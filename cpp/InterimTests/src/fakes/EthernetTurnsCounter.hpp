#ifndef EthernetTurnsCounter_hpp
#define EthernetTurnsCounter_hpp

#include "ethernet/EthernetStations.hpp"
#include "ethernet/OrderedEthernetTurns.hpp"


class EthernetTurnsCounter : public OrderedEthernetTurns {
private:
  int _turns;

public:
  EthernetTurnsCounter() :
    _turns(0)
  {
  }

  void take(EthernetStations* stations, int cycles) override {
    _turns++;
    OrderedEthernetTurns::take(stations, cycles);
  }

  int turns() const {
    return _turns;
  }

};


#endif
