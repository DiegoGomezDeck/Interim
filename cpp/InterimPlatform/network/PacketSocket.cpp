#include "PacketSocket.hpp"


PacketSocket::PacketSocket(const SocketCalls& calls, int localPort) :
  _socket(calls, localPort),
  _ignoredSource(),
  _receiver(NULL),
  _noObserver(),
  _observer(&_noObserver),
  _packetDatagram(),
  _datagram(MAX_DATAGRAM_BYTES)
{
}

int PacketSocket::localPort() const {
  return _socket.localPort();
}

void PacketSocket::enableBroadcast() const {
  _socket.enableBroadcast();
}

void PacketSocket::ignoreSource(const sockaddr_in& source) {
  _ignoredSource = source;
}

void PacketSocket::registerObserver(CableObserver* observer) {
  _observer = observer;
}

void PacketSocket::registerReceiver(PacketReceiver* receiver) {
  _receiver = receiver;
}

void PacketSocket::sendToEach(const std::map<std::string, sockaddr_in>& destinations, const EthernetPacket& packet) {
  const std::vector<unsigned char> datagram = _packetDatagram.bytesOf(packet);
  for (const auto& destination : destinations) {
    if (!_socket.sendTo(datagram, destination.second)) {
      _observer->couldNotSendTo(destination.first);
    }
  }
}

void PacketSocket::receivePending() {
  while (receiveOne()) {
  }
}

void PacketSocket::dropPending() {
  sockaddr_in source = {};
  while (_socket.receiveFrom(&_datagram, &source) >= 0) {
  }
}

bool PacketSocket::receiveOne() {
  sockaddr_in   source = {};
  const ssize_t bytes  = _socket.receiveFrom(&_datagram, &source);
  if (bytes < 0) {
    return false;
  }
  if (!isIgnored(source)) {
    _packetDatagram.deliver(_datagram, (size_t) bytes, _receiver);
  }
  return true;
}

bool PacketSocket::isIgnored(const sockaddr_in& source) const {
  return _ignoredSource.has_value() && source.sin_addr.s_addr == _ignoredSource->sin_addr.s_addr && source.sin_port == _ignoredSource->sin_port;
}
