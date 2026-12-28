#ifndef PeerCable_hpp
#define PeerCable_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"
#include "network/CableObserver.hpp"
#include "network/NoPeerObserver.hpp"
#include "network/PacketSocket.hpp"
#include "network/PeerObserver.hpp"
#include "network/SocketCalls.hpp"
#include "session/EthernetCable.hpp"

#include <map>
#include <netinet/in.h>
#include <string>


class PeerCable : public EthernetCable {
private:
  PacketSocket                       _socket;
  std::map<std::string, sockaddr_in> _peers;
  std::string                        _ownName;
  NoPeerObserver                     _noPeerObserver;
  PeerObserver*                      _peerObserver;

public:
  explicit PeerCable(int localPort);

  PeerCable(const SocketCalls& calls, int localPort);

  PeerCable(const PeerCable&) = delete;

  PeerCable& operator=(const PeerCable&) = delete;

  int localPort() const;

  void nameItself(const std::string& name);

  void joinPeer(const std::string& name, const std::string& address, int port);

  void leavePeer(const std::string& name);

  void registerObserver(CableObserver* observer);

  void registerPeerObserver(PeerObserver* observer);

  void registerReceiver(PacketReceiver* receiver) override;

  void send(const EthernetPacket& packet) override;

  void receivePending() override;

  void dropPending() override;

};


#endif
