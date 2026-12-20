#ifndef UDPEncapsulation_hpp
#define UDPEncapsulation_hpp

#include "EthernetCable.hpp"
#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"
#include "ethernet/UDPEncapsulationFrame.hpp"
#include "network/SocketCalls.hpp"
#include "network/UDPSocket.hpp"

#include <netinet/in.h>
#include <string>
#include <vector>


class UDPEncapsulation : public EthernetCable {
private:
  static const int MAX_DATAGRAM_BYTES = 65536;

  const UDPSocket            _socket;
  const sockaddr_in          _ownEndpoint;
  const sockaddr_in          _destination;
  PacketReceiver*            _receiver;
  UDPEncapsulationFrame      _frame;
  EthernetPacket             _packet;
  std::vector<unsigned char> _datagram;

  bool receiveOne();

  bool isOwn(const sockaddr_in& source) const;

  void deliver(ssize_t bytes);

public:
  UDPEncapsulation(int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort);

  UDPEncapsulation(const SocketCalls& calls, int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort);

  UDPEncapsulation(const UDPEncapsulation&) = delete;

  UDPEncapsulation& operator=(const UDPEncapsulation&) = delete;

  int localPort() const;

  void registerReceiver(PacketReceiver* receiver) override;

  void send(const EthernetPacket& packet) override;

  void receivePending() override;

};


#endif
