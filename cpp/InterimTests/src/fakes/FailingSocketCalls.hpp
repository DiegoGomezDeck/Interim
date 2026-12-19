#ifndef FailingSocketCalls_hpp
#define FailingSocketCalls_hpp

#include "network/SocketCalls.hpp"

#include <fcntl.h>
#include <string>


class FailingSocketCalls : public SocketCalls {
private:
  const std::string _failing;

  bool fails(const std::string& call) const {
    return call == _failing;
  }

public:
  explicit FailingSocketCalls(const std::string& failing) :
  _failing(failing)
  {
  }

  int setsockopt(int socket, int level, int option, const void* value, socklen_t length) const override {
    return fails("setsockopt") ? -1 : SocketCalls::setsockopt(socket, level, option, value, length);
  }

  int fcntl(int socket, int command, int argument) const override {
    return fails(command == F_GETFL ? "fcntl F_GETFL" : "fcntl F_SETFL") ? -1 : SocketCalls::fcntl(socket, command, argument);
  }

  int getsockname(int socket, sockaddr* address, socklen_t* length) const override {
    return fails("getsockname") ? -1 : SocketCalls::getsockname(socket, address, length);
  }

  ssize_t sendto(int socket, const void* bytes, size_t length, int flags, const sockaddr* destination, socklen_t destinationLength) const override {
    return fails("sendto") ? -1 : SocketCalls::sendto(socket, bytes, length, flags, destination, destinationLength);
  }

};


#endif
