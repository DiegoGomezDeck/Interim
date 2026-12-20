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
  _frame(),
  _packet(),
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

void PeerCable::registerReceiver(PacketReceiver* receiver) {
  _receiver = receiver;
}

void PeerCable::send(const EthernetPacket& packet) {
  _frame.encode(packet);
  std::vector<unsigned char> datagram;
  for (int index = 0; index < _frame.length(); index++) {
    datagram.push_back((unsigned char) _frame.byteAt(index));
  }
  for (const auto& peer : _peers) {
    _socket.sendTo(datagram, peer.second);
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
  deliver(bytes);
  return true;
}

void PeerCable::deliver(ssize_t bytes) {
  _frame.clear();
  for (ssize_t index = 0; index < bytes; index++) {
    _frame.appendByte(_datagram[(size_t) index]);
  }
  if (_frame.holdsPacket() && _receiver != NULL) {
    _frame.decodeInto(&_packet);
    _receiver->receive(_packet);
  }
}
