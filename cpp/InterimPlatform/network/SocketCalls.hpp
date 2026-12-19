#ifndef SocketCalls_hpp
#define SocketCalls_hpp

#include <sys/socket.h>
#include <sys/types.h>


class SocketCalls {
public:
  SocketCalls();

  virtual ~SocketCalls();

  virtual int setsockopt(int socket, int level, int option, const void* value, socklen_t length) const;

  virtual int fcntl(int socket, int command, int argument) const;

  virtual int getsockname(int socket, sockaddr* address, socklen_t* length) const;

  virtual ssize_t sendto(int socket, const void* bytes, size_t length, int flags, const sockaddr* destination, socklen_t destinationLength) const;

};


#endif
