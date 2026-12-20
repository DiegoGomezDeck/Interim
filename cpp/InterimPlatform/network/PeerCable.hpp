#ifndef PeerCable_hpp
#define PeerCable_hpp

#include "EthernetCable.hpp"
#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"
#include "ethernet/UDPEncapsulationFrame.hpp"
#include "network/SocketCalls.hpp"
#include "network/UDPSocket.hpp"

#include <map>
#include <netinet/in.h>
#include <string>
#include <vector>


class PeerCable : public EthernetCable {
private:
  static const int MAX_DATAGRAM_BYTES = 65536;

  const UDPSocket                    _socket;
  std::map<std::string, sockaddr_in> _peers;
  std::string                        _ownName;
  PacketReceiver*                    _receiver;
  UDPEncapsulationFrame              _frame;
  EthernetPacket                     _packet;
  std::vector<unsigned char>         _datagram;

  bool receiveOne();

  void deliver(ssize_t bytes);

public:
  explicit PeerCable(int localPort);

  PeerCable(const SocketCalls& calls, int localPort);

  PeerCable(const PeerCable&) = delete;

  PeerCable& operator=(const PeerCable&) = delete;

  int localPort() const;

  void nameItself(const std::string& name);

  void joinPeer(const std::string& name, const std::string& address, int port);

  void leavePeer(const std::string& name);

  void registerReceiver(PacketReceiver* receiver) override;

  void send(const EthernetPacket& packet) override;

  void receivePending() override;

};


#endif
