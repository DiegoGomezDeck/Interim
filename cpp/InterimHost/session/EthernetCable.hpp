#ifndef EthernetCable_hpp
#define EthernetCable_hpp

#include "ethernet/PacketEncapsulation.hpp"


class EthernetCable : public PacketEncapsulation {
public:
  virtual void receivePending() = 0;

  virtual void dropPending() = 0;

};


#endif
