#include "UDPEncapsulation.hpp"

#include <arpa/inet.h>
#include <fcntl.h>
#include <stdexcept>
#include <sys/socket.h>
#include <unistd.h>


static const SocketCalls SYSTEM_SOCKET_CALLS;

UDPEncapsulation::UDPEncapsulation(int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort) :
  UDPEncapsulation(SYSTEM_SOCKET_CALLS, localPort, ownAddress, destinationAddress, destinationPort)
{
}

UDPEncapsulation::UDPEncapsulation(const SocketCalls& calls, int localPort, const std::string& ownAddress, const std::string& destinationAddress, int destinationPort) :
  _calls(calls),
  _socket(openSocket(calls, localPort)),
  _ownEndpoint(endpointOf(ownAddress, boundPortOf(calls, _socket))),
  _destination(endpointOf(destinationAddress, destinationPort)),
  _receiver(nullptr),
  _frame(),
  _packet(),
  _datagram(MAX_DATAGRAM_BYTES)
{
}

UDPEncapsulation::~UDPEncapsulation() {
  close(_socket);
}

int UDPEncapsulation::openSocket(const SocketCalls& calls, int localPort) {
  const int socket = ::socket(AF_INET, SOCK_DGRAM, 0);
  if (socket < 0) {
    throw std::runtime_error("no UDP socket");
  }
  const int enabled = 1;
  if (calls.setsockopt(socket, SOL_SOCKET, SO_BROADCAST, &enabled, sizeof(enabled)) < 0) {
    close(socket);
    throw std::runtime_error("no UDP broadcast");
  }
  sockaddr_in any = endpointOf("0.0.0.0", localPort);
  if (bind(socket, reinterpret_cast<const sockaddr*>(&any), sizeof(any)) < 0) {
    close(socket);
    throw std::runtime_error("UDP port " + std::to_string(localPort) + " in use");
  }
  const int flags = calls.fcntl(socket, F_GETFL, 0);
  if (flags < 0 || calls.fcntl(socket, F_SETFL, flags | O_NONBLOCK) < 0) {
    close(socket);
    throw std::runtime_error("no non-blocking UDP socket");
  }
  return socket;
}

sockaddr_in UDPEncapsulation::endpointOf(const std::string& address, int port) {
  sockaddr_in endpoint = {};
  endpoint.sin_family  = AF_INET;
  endpoint.sin_port    = htons((uint16_t) port);
  if (inet_pton(AF_INET, address.c_str(), &endpoint.sin_addr) != 1) {
    throw std::runtime_error("no IPv4 address " + address);
  }
  return endpoint;
}

int UDPEncapsulation::boundPortOf(const SocketCalls& calls, int socket) {
  sockaddr_in bound  = {};
  socklen_t   length = sizeof(bound);
  if (calls.getsockname(socket, reinterpret_cast<sockaddr*>(&bound), &length) < 0) {
    close(socket);
    throw std::runtime_error("no UDP socket port");
  }
  return ntohs(bound.sin_port);
}

int UDPEncapsulation::localPort() const {
  return ntohs(_ownEndpoint.sin_port);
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
  if (_calls.sendto(_socket, datagram.data(), datagram.size(), 0, reinterpret_cast<const sockaddr*>(&_destination), sizeof(_destination)) < 0) {
    throw std::runtime_error("UDP datagram not sent");
  }
}

void UDPEncapsulation::receivePending() {
  while (receiveOne()) {
  }
}

bool UDPEncapsulation::receiveOne() {
  sockaddr_in   source = {};
  socklen_t     length = sizeof(source);
  const ssize_t bytes  = recvfrom(_socket, _datagram.data(), _datagram.size(), 0, reinterpret_cast<sockaddr*>(&source), &length);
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
  if (_frame.holdsPacket() && _receiver != nullptr) {
    _frame.decodeInto(&_packet);
    _receiver->receive(_packet);
  }
}
