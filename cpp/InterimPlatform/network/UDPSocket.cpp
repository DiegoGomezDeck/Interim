#include "UDPSocket.hpp"

#include <arpa/inet.h>
#include <fcntl.h>
#include <stdexcept>
#include <sys/socket.h>
#include <unistd.h>


UDPSocket::UDPSocket(const SocketCalls& calls, int localPort) :
  _calls(calls),
  _socket(openSocket(calls, localPort)),
  _localPort(boundPortOf(calls, _socket))
{
}

UDPSocket::~UDPSocket() {
  close(_socket);
}

int UDPSocket::openSocket(const SocketCalls& calls, int localPort) {
  const int socket = ::socket(AF_INET, SOCK_DGRAM, 0);
  if (socket < 0) {
    throw std::runtime_error("no UDP socket");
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

int UDPSocket::boundPortOf(const SocketCalls& calls, int socket) {
  sockaddr_in bound  = {};
  socklen_t   length = sizeof(bound);
  if (calls.getsockname(socket, reinterpret_cast<sockaddr*>(&bound), &length) < 0) {
    close(socket);
    throw std::runtime_error("no UDP socket port");
  }
  return ntohs(bound.sin_port);
}

sockaddr_in UDPSocket::endpointOf(const std::string& address, int port) {
  sockaddr_in endpoint = {};
  endpoint.sin_family  = AF_INET;
  endpoint.sin_port    = htons((uint16_t) port);
  if (inet_pton(AF_INET, address.c_str(), &endpoint.sin_addr) != 1) {
    throw std::runtime_error("no IPv4 address " + address);
  }
  return endpoint;
}

std::string UDPSocket::addressOf(const sockaddr_in& endpoint) {
  char address[INET_ADDRSTRLEN] = {};
  inet_ntop(AF_INET, &endpoint.sin_addr, address, sizeof(address));
  return address;
}

int UDPSocket::localPort() const {
  return _localPort;
}

void UDPSocket::enableBroadcast() const {
  const int enabled = 1;
  if (_calls.setsockopt(_socket, SOL_SOCKET, SO_BROADCAST, &enabled, sizeof(enabled)) < 0) {
    throw std::runtime_error("no UDP broadcast");
  }
}

bool UDPSocket::sendTo(const std::vector<unsigned char>& datagram, const sockaddr_in& destination) const {
  return _calls.sendto(_socket, datagram.data(), datagram.size(), 0, reinterpret_cast<const sockaddr*>(&destination), sizeof(destination)) >= 0;
}

ssize_t UDPSocket::receiveFrom(std::vector<unsigned char>* datagram, sockaddr_in* source) const {
  socklen_t length = sizeof(*source);
  return recvfrom(_socket, datagram->data(), datagram->size(), 0, reinterpret_cast<sockaddr*>(source), &length);
}
