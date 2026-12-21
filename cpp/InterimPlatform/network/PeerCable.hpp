#ifndef PeerCable_hpp
#define PeerCable_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"
#include "network/NoPeerCableObserver.hpp"
#include "network/PacketDatagram.hpp"
#include "network/PeerCableObserver.hpp"
#include "network/SocketCalls.hpp"
#include "network/UDPSocket.hpp"
#include "session/EthernetCable.hpp"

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
  NoPeerCableObserver                _noObserver;
  PeerCableObserver*                 _observer;
  PacketDatagram                     _packetDatagram;
  std::vector<unsigned char>         _datagram;

  bool receiveOne();

public:
  explicit PeerCable(int localPort);

  PeerCable(const SocketCalls& calls, int localPort);

  PeerCable(const PeerCable&) = delete;

  PeerCable& operator=(const PeerCable&) = delete;

  int localPort() const;

  void nameItself(const std::string& name);

  void joinPeer(const std::string& name, const std::string& address, int port);

  void leavePeer(const std::string& name);

  void registerObserver(PeerCableObserver* observer);

  void registerReceiver(PacketReceiver* receiver) override;

  void send(const EthernetPacket& packet) override;

  void receivePending() override;

};


#endif
