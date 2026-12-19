#include "SocketCalls.hpp"

#include <fcntl.h>


SocketCalls::SocketCalls() {
}

SocketCalls::~SocketCalls() {
}

int SocketCalls::setsockopt(int socket, int level, int option, const void* value, socklen_t length) const {
  return ::setsockopt(socket, level, option, value, length);
}

int SocketCalls::fcntl(int socket, int command, int argument) const {
  return ::fcntl(socket, command, argument);
}

int SocketCalls::getsockname(int socket, sockaddr* address, socklen_t* length) const {
  return ::getsockname(socket, address, length);
}

ssize_t SocketCalls::sendto(int socket, const void* bytes, size_t length, int flags, const sockaddr* destination, socklen_t destinationLength) const {
  return ::sendto(socket, bytes, length, flags, destination, destinationLength);
}
