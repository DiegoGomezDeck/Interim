#ifndef UDPEncapsulation_hpp
#define UDPEncapsulation_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketEncapsulation.hpp"
#include "ethernet/PacketReceiver.hpp"
#include "ethernet/UDPEncapsulationFrame.hpp"
#include "network/SocketCalls.hpp"

#include <netinet/in.h>
#include <string>
#include <vector>


class UDPEncapsulation : public PacketEncapsulation {
private:
  static const int MAX_DATAGRAM_BYTES = 65536;

  const SocketCalls&         _calls;
  const int                  _socket;
  const sockaddr_in          _ownEndpoint;
  const sockaddr_in          _destination;
  PacketReceiver*            _receiver;
  UDPEncapsulationFrame      _frame;
  EthernetPacket             _packet;
  std::vector<unsigned char> _datagram;

  static int openSocket(const SocketCalls& calls, int localPort);

  static sockaddr_in endpointOf(const std::string& address, int port);

  static int boundPortOf(const SocketCalls& calls, int socket);

  bool receiveOne();

  bool isOwn(const sockaddr_in& source) const;

  void deliver(ssize_t bytes);

public:
  UDPEncapsulation(int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort);

  UDPEncapsulation(const SocketCalls& calls, int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort);

  ~UDPEncapsulation() override;

  UDPEncapsulation(const UDPEncapsulation&) = delete;

  UDPEncapsulation& operator=(const UDPEncapsulation&) = delete;

  int localPort() const;

  void registerReceiver(PacketReceiver* receiver) override;

  void send(const EthernetPacket& packet) override;

  void receivePending();

};


#endif
