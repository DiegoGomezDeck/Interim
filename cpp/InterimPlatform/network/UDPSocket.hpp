#ifndef UDPSocket_hpp
#define UDPSocket_hpp

#include "network/SocketCalls.hpp"

#include <netinet/in.h>
#include <string>
#include <vector>


class UDPSocket {
private:
  const SocketCalls& _calls;
  const int          _socket;
  const int          _localPort;

  static int openSocket(const SocketCalls& calls, int localPort);

  static int boundPortOf(const SocketCalls& calls, int socket);

public:
  UDPSocket(const SocketCalls& calls, int localPort);

  ~UDPSocket();

  UDPSocket(const UDPSocket&) = delete;

  UDPSocket& operator=(const UDPSocket&) = delete;

  static sockaddr_in endpointOf(const std::string& address, int port);

  static std::string addressOf(const sockaddr_in& endpoint);

  int localPort() const;

  void enableBroadcast() const;

  bool sendTo(const std::vector<unsigned char>& datagram, const sockaddr_in& destination) const;

  ssize_t receiveFrom(std::vector<unsigned char>* datagram, sockaddr_in* source) const;

};


#endif
