#ifndef PacketSocket_hpp
#define PacketSocket_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"
#include "network/CableObserver.hpp"
#include "network/NoCableObserver.hpp"
#include "network/PacketDatagram.hpp"
#include "network/SocketCalls.hpp"
#include "network/UDPSocket.hpp"

#include <map>
#include <netinet/in.h>
#include <string>
#include <vector>


class PacketSocket {
private:
  static const int MAX_DATAGRAM_BYTES = 65536;

  const UDPSocket            _socket;
  PacketReceiver*            _receiver;
  NoCableObserver            _noObserver;
  CableObserver*             _observer;
  PacketDatagram             _packetDatagram;
  std::vector<unsigned char> _datagram;

  bool receiveOne();

public:
  PacketSocket(const SocketCalls& calls, int localPort);

  PacketSocket(const PacketSocket&) = delete;

  PacketSocket& operator=(const PacketSocket&) = delete;

  int localPort() const;

  void registerObserver(CableObserver* observer);

  void registerReceiver(PacketReceiver* receiver);

  void sendToEach(const std::map<std::string, sockaddr_in>& destinations, const EthernetPacket& packet);

  void receivePending();

};


#endif
