#include "PeerCable.hpp"


static const SocketCalls SYSTEM_SOCKET_CALLS;

PeerCable::PeerCable(int localPort) :
  PeerCable(SYSTEM_SOCKET_CALLS, localPort)
{
}

PeerCable::PeerCable(const SocketCalls& calls, int localPort) :
  _socket(calls, localPort),
  _peers(),
  _ownName(),
  _receiver(NULL),
  _noObserver(),
  _observer(&_noObserver),
  _packetDatagram(),
  _datagram(MAX_DATAGRAM_BYTES)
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

void PeerCable::registerObserver(PeerCableObserver* observer) {
  _observer = observer;
}

void PeerCable::registerReceiver(PacketReceiver* receiver) {
  _receiver = receiver;
}

void PeerCable::send(const EthernetPacket& packet) {
  const std::vector<unsigned char> datagram = _packetDatagram.bytesOf(packet);
  for (const auto& peer : _peers) {
    if (!_socket.sendTo(datagram, peer.second)) {
      _observer->couldNotSendTo(peer.first);
    }
  }
}

void PeerCable::receivePending() {
  while (receiveOne()) {
  }
}

bool PeerCable::receiveOne() {
  sockaddr_in   source = {};
  const ssize_t bytes  = _socket.receiveFrom(&_datagram, &source);
  if (bytes < 0) {
    return false;
  }
  _packetDatagram.deliver(_datagram, (size_t) bytes, _receiver);
  return true;
}
