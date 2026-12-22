#include "UDPEncapsulation.hpp"


static const SocketCalls SYSTEM_SOCKET_CALLS;

UDPEncapsulation::UDPEncapsulation(int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort) :
  UDPEncapsulation(SYSTEM_SOCKET_CALLS, localPort, ownAddress, destinationAddress, destinationPort)
{
}

UDPEncapsulation::UDPEncapsulation(const SocketCalls& calls, int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort) :
  _socket(calls, localPort),
  _ownEndpoint(UDPSocket::endpointOf(ownAddress, _socket.localPort())),
  _destinationAddress(destinationAddress),
  _destination(UDPSocket::endpointOf(destinationAddress, destinationPort)),
  _receiver(NULL),
  _noObserver(),
  _observer(&_noObserver),
  _packetDatagram(),
  _datagram(MAX_DATAGRAM_BYTES)
{
  _socket.enableBroadcast();
}

int UDPEncapsulation::localPort() const {
  return _socket.localPort();
}

void UDPEncapsulation::registerObserver(CableObserver* observer) {
  _observer = observer;
}

void UDPEncapsulation::registerReceiver(PacketReceiver* receiver) {
  _receiver = receiver;
}

void UDPEncapsulation::send(const EthernetPacket& packet) {
  const std::vector<unsigned char> datagram = _packetDatagram.bytesOf(packet);
  if (!_socket.sendTo(datagram, _destination)) {
    _observer->couldNotSendTo(_destinationAddress);
  }
}

void UDPEncapsulation::receivePending() {
  while (receiveOne()) {
  }
}

bool UDPEncapsulation::receiveOne() {
  sockaddr_in   source = {};
  const ssize_t bytes  = _socket.receiveFrom(&_datagram, &source);
  if (bytes < 0) {
    return false;
  }
  if (!isOwn(source)) {
    _packetDatagram.deliver(_datagram, (size_t) bytes, _receiver);
  }
  return true;
}

bool UDPEncapsulation::isOwn(const sockaddr_in& source) const {
  return source.sin_addr.s_addr == _ownEndpoint.sin_addr.s_addr && source.sin_port == _ownEndpoint.sin_port;
}
