#ifndef UDPEncapsulation_hpp
#define UDPEncapsulation_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"
#include "network/CableObserver.hpp"
#include "network/NoCableObserver.hpp"
#include "network/PacketDatagram.hpp"
#include "network/SocketCalls.hpp"
#include "network/UDPSocket.hpp"
#include "session/EthernetCable.hpp"

#include <netinet/in.h>
#include <string>
#include <vector>


class UDPEncapsulation : public EthernetCable {
private:
  static const int MAX_DATAGRAM_BYTES = 65536;

  const UDPSocket            _socket;
  const sockaddr_in          _ownEndpoint;
  const std::string          _destinationAddress;
  const sockaddr_in          _destination;
  PacketReceiver*            _receiver;
  NoCableObserver            _noObserver;
  CableObserver*             _observer;
  PacketDatagram             _packetDatagram;
  std::vector<unsigned char> _datagram;

  bool receiveOne();

  bool isOwn(const sockaddr_in& source) const;

public:
  UDPEncapsulation(int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort);

  UDPEncapsulation(const SocketCalls& calls, int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort);

  UDPEncapsulation(const UDPEncapsulation&) = delete;

  UDPEncapsulation& operator=(const UDPEncapsulation&) = delete;

  int localPort() const;

  void registerObserver(CableObserver* observer);

  void registerReceiver(PacketReceiver* receiver) override;

  void send(const EthernetPacket& packet) override;

  void receivePending() override;

};


#endif
