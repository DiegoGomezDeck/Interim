#include "UDPEncapsulation.hpp"

#include <arpa/inet.h>
#include <stdexcept>


static const SocketCalls SYSTEM_SOCKET_CALLS;

UDPEncapsulation::UDPEncapsulation(int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort) :
  UDPEncapsulation(SYSTEM_SOCKET_CALLS, localPort, ownAddress, destinationAddress, destinationPort)
{
}

UDPEncapsulation::UDPEncapsulation(const SocketCalls& calls, int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort) :
  _socket(calls, localPort),
  _ownEndpoint(UDPSocket::endpointOf(ownAddress, _socket.localPort())),
  _destination(UDPSocket::endpointOf(destinationAddress, destinationPort)),
  _receiver(NULL),
  _frame(),
  _packet(),
  _datagram(MAX_DATAGRAM_BYTES)
{
  _socket.enableBroadcast();
}

int UDPEncapsulation::localPort() const {
  return _socket.localPort();
}

void UDPEncapsulation::registerReceiver(PacketReceiver* receiver) {
  _receiver = receiver;
}

void UDPEncapsulation::send(const EthernetPacket& packet) {
  _frame.encode(packet);
  std::vector<unsigned char> datagram;
  for (int index = 0; index < _frame.length(); index++) {
    datagram.push_back((unsigned char) _frame.byteAt(index));
  }
  if (!_socket.sendTo(datagram, _destination)) {
    throw std::runtime_error("UDP datagram not sent");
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
    deliver(bytes);
  }
  return true;
}

bool UDPEncapsulation::isOwn(const sockaddr_in& source) const {
  return source.sin_addr.s_addr == _ownEndpoint.sin_addr.s_addr && source.sin_port == _ownEndpoint.sin_port;
}

void UDPEncapsulation::deliver(ssize_t bytes) {
  _frame.clear();
  for (ssize_t index = 0; index < bytes; index++) {
    _frame.appendByte(_datagram[(size_t) index]);
  }
  if (_frame.holdsPacket() && _receiver != NULL) {
    _frame.decodeInto(&_packet);
    _receiver->receive(_packet);
  }
}
