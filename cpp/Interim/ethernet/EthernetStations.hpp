#ifndef EthernetStations_hpp
#define EthernetStations_hpp

#include "ethernet/EthernetHub.hpp"
#include "ethernet/EthernetHubPort.hpp"
#include "ethernet/EthernetStation.hpp"


class EthernetStations {
private:
  EthernetHub      _hub;
  EthernetStation* _stations[EthernetHub::MAX_PORTS];
  EthernetHubPort* _ports[EthernetHub::MAX_PORTS];
  bool             _running[EthernetHub::MAX_PORTS];
  int              _count;

  void findRunning();

  void takeTurns(int cycles);

  void takeTurn(int station, int cycles);

public:
  EthernetStations();

  ~EthernetStations();

  void add(EthernetStation* station);

  void run(int cycles);

  bool isHalted() const;

  bool isCableSilent() const;

  long long cycles() const;

};


#endif
