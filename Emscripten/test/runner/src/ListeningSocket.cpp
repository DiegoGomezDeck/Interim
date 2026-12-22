#include "ListeningSocket.hpp"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <sys/socket.h>

#include <stdexcept>


ListeningSocket::ListeningSocket() :
  _socket(::socket(AF_INET, SOCK_STREAM, 0)),
  _port(0)
{
  sockaddr_in address = {};
  socklen_t   length  = sizeof address;
  address.sin_family      = AF_INET;
  address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  if (::bind(_socket._descriptor, reinterpret_cast<sockaddr*>(&address), sizeof address) != 0 || ::listen(_socket._descriptor, BACKLOG) != 0) {
    throw std::runtime_error("cannot listen on 127.0.0.1");
  }
  getsockname(_socket._descriptor, reinterpret_cast<sockaddr*>(&address), &length);
  _port = ntohs(address.sin_port);
}

int ListeningSocket::port() const {
  return _port;
}

bool ListeningSocket::accept(Socket& connection, const std::atomic<bool>& stopped) {
  pollfd waiting = { _socket._descriptor, POLLIN, 0 };
  while (!stopped) {
    if (poll(&waiting, 1, POLL_MILLISECONDS) <= 0) {
      continue;
    }
    const int descriptor = ::accept(_socket._descriptor, nullptr, nullptr);
    if (descriptor >= 0) {
      const int noDelay = 1;
      setsockopt(descriptor, IPPROTO_TCP, TCP_NODELAY, &noDelay, sizeof noDelay);
      connection = Socket(descriptor);
      return true;
    }
  }
  return false;
}
