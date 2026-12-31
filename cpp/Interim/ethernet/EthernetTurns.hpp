#ifndef EthernetTurns_hpp
#define EthernetTurns_hpp

class EthernetStations;


class EthernetTurns {
public:
  virtual ~EthernetTurns() {
  }

  virtual void take(EthernetStations* stations, int cycles) = 0;

};


#endif
