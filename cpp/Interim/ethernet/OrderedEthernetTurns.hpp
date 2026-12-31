#ifndef OrderedEthernetTurns_hpp
#define OrderedEthernetTurns_hpp

#include "ethernet/EthernetTurns.hpp"


class OrderedEthernetTurns : public EthernetTurns {
public:
  void take(EthernetStations* stations, int cycles);

};


#endif
