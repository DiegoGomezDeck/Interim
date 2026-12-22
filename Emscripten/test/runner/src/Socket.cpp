#include "Socket.hpp"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include <cerrno>
#include <stdexcept>


Socket::Socket(int descriptor) :
  _descriptor(descriptor),
  _timeoutMillis(NEVER),
  _read(0)
{
}

Socket::Socket(Socket&& other) noexcept :
  _descriptor(other._descriptor),
  _timeoutMillis(other._timeoutMillis),
  _received(std::move(other._received)),
  _read(other._read)
{
  other._descriptor = NOT_OPEN;
}

Socket& Socket::operator=(Socket&& other) noexcept {
  close();
  _descriptor       = other._descriptor;
  _timeoutMillis    = other._timeoutMillis;
  _received         = std::move(other._received);
  _read             = other._read;
  other._descriptor = NOT_OPEN;
  return *this;
}

Socket::~Socket() {
  close();
}

Socket Socket::connectTo(const std::string& host, int port) {
  Socket      socket(::socket(AF_INET, SOCK_STREAM, 0));
  sockaddr_in address = {};
  address.sin_family = AF_INET;
  address.sin_port   = htons(static_cast<uint16_t>(port));
  inet_pton(AF_INET, host.c_str(), &address.sin_addr);
  if (::connect(socket._descriptor, reinterpret_cast<sockaddr*>(&address), sizeof address) != 0) {
    throw std::runtime_error("cannot connect to " + host + ":" + std::to_string(port));
  }
  const int noDelay = 1;
  setsockopt(socket._descriptor, IPPROTO_TCP, TCP_NODELAY, &noDelay, sizeof noDelay);
  return socket;
}

Socket::Pair Socket::pair() {
  int descriptors[2];
  if (socketpair(AF_UNIX, SOCK_STREAM, 0, descriptors) != 0) {
    throw std::runtime_error("cannot make a pair of sockets");
  }
  return Pair(Socket(descriptors[0]), Socket(descriptors[1]));
}

void Socket::giveUpAfter(int millis) {
  const timeval timeout = { millis / 1000, (millis % 1000) * 1000 };
  setsockopt(_descriptor, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof timeout);
  _timeoutMillis = millis;
}

void Socket::send(const std::string& bytes) {
  size_t sent = 0;
  while (sent < bytes.size()) {
    const ssize_t count = ::send(_descriptor, bytes.data() + sent, bytes.size() - sent, 0);
    if (count < 0 && errno == EINTR) {
      continue;
    }
    if (count <= 0) {
      throw std::runtime_error("the connection closed while sending");
    }
    sent += static_cast<size_t>(count);
  }
}

bool Socket::receiveMore() {
  if (_read > 0) {
    _received.erase(0, _read);
    _read = 0;
  }
  char chunk[CHUNK_BYTES];
  for (;;) {
    const ssize_t count = ::recv(_descriptor, chunk, sizeof chunk, 0);
    if (count < 0 && errno == EINTR) {
      continue;
    }
    if (count < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
      throw std::runtime_error("no answer in " + std::to_string(_timeoutMillis) + " ms");
    }
    if (count <= 0) {
      return false;
    }
    _received.append(chunk, static_cast<size_t>(count));
    return true;
  }
}

bool Socket::readLine(std::string& line) {
  size_t end = _received.find("\r\n", _read);
  while (end == std::string::npos) {
    if (!receiveMore()) {
      return false;
    }
    end = _received.find("\r\n", _read);
  }
  line  = _received.substr(_read, end - _read);
  _read = end + 2;
  return true;
}

std::string Socket::readBytes(size_t count) {
  while (_received.size() - _read < count) {
    if (!receiveMore()) {
      throw std::runtime_error("the connection closed before the whole body");
    }
  }
  const std::string bytes = _received.substr(_read, count);
  _read += count;
  return bytes;
}

std::string Socket::readToTheEnd() {
  while (receiveMore()) {
  }
  const std::string bytes = _received.substr(_read);
  _read = _received.size();
  return bytes;
}

void Socket::shutDown() {
  if (_descriptor != NOT_OPEN) {
    ::shutdown(_descriptor, SHUT_RDWR);
  }
}

void Socket::close() {
  if (_descriptor != NOT_OPEN) {
    ::close(_descriptor);
    _descriptor = NOT_OPEN;
  }
}
