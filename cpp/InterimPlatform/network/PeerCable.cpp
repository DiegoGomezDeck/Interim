#include "PeerCable.hpp"

#include "network/UDPSocket.hpp"


static const SocketCalls SYSTEM_SOCKET_CALLS;

PeerCable::PeerCable(int localPort) :
  PeerCable(SYSTEM_SOCKET_CALLS, localPort)
{
}

PeerCable::PeerCable(const SocketCalls& calls, int localPort) :
  _socket(calls, localPort),
  _peers(),
  _ownName()
{
}

int PeerCable::localPort() const {
  return _socket.localPort();
}

void PeerCable::nameItself(const std::string& name) {
  _ownName = name;
  leavePeer(name);
}

void PeerCable::joinPeer(const std::string& name, const std::string& address, int port) {
  if (name != _ownName) {
    _peers[name] = UDPSocket::endpointOf(address, port);
  }
}

void PeerCable::leavePeer(const std::string& name) {
  _peers.erase(name);
}

void PeerCable::registerObserver(CableObserver* observer) {
  _socket.registerObserver(observer);
}

void PeerCable::registerReceiver(PacketReceiver* receiver) {
  _socket.registerReceiver(receiver);
}

void PeerCable::send(const EthernetPacket& packet) {
  _socket.sendToEach(_peers, packet);
}

void PeerCable::receivePending() {
  _socket.receivePending();
}

void PeerCable::dropPending() {
  _socket.dropPending();
}
