#ifndef PacketTransceiver_hpp
#define PacketTransceiver_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/EthernetTransceiver.hpp"
#include "ethernet/NoPacketEncapsulation.hpp"
#include "ethernet/PacketEncapsulation.hpp"


class PacketTransceiver : public EthernetTransceiver {
private:
  NoPacketEncapsulation _noEncapsulation;
  PacketEncapsulation*  _encapsulation;
  EthernetPacket        _outgoingPacket;

public:
  PacketTransceiver();

  void connect(PacketEncapsulation* encapsulation);

  void transmit(unsigned short word);

  void endTransmission();

  void abortTransmission();

};


#endif
